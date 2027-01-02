// Switch File Manager — gestão dos jogos instalados (ns + ncm).
#include "games/title_manage.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <memory>
#include <vector>

#include <switch.h>

#include "install_compat/packed_compat.h"
extern "C" {
#include "nx/ipc/ns_ext.h"
}

namespace sfm::games {
namespace {

std::string code(Result rc) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%04u-%04u", 2000 + R_MODULE(rc), R_DESCRIPTION(rc));
    return buf;
}

struct NsSession {
    bool ok = false, ext = false;
    Result rc = 0;
    NsSession() {
        rc = nsInitialize();
        ok = R_SUCCEEDED(rc);
        if (ok) ext = R_SUCCEEDED(nsextInitialize());
    }
    ~NsSession() {
        if (ext) nsextExit();
        if (ok) nsExit();
    }
};

struct NcmSession {
    bool ok = false;
    NcmSession() { ok = R_SUCCEEDED(ncmInitialize()); }
    ~NcmSession() { if (ok) ncmExit(); }
};

bool listRecords(std::uint64_t appId, std::vector<ContentStorageRecord>& out, std::string& error) {
    s32 count = 0;
    Result rc = nsCountApplicationContentMeta(appId, &count);
    if (R_FAILED(rc) || count <= 0) { error = "O jogo não aparece no registro do console (" + code(rc) + ")."; return false; }
    out.resize(std::size_t(count));
    u32 read = 0;
    rc = nsListApplicationRecordContentMeta(0, appId, out.data(), out.size() * sizeof(ContentStorageRecord), &read);
    if (R_FAILED(rc)) { error = "Não foi possível ler as partes do jogo (" + code(rc) + ")."; return false; }
    out.resize(read);
    return true;
}

std::uint64_t contentSize(const NcmContentInfo& info) {
    return std::uint64_t(info.size_low) | (std::uint64_t(info.size_high) << 32);
}

bool listContents(NcmContentMetaDatabase& db, const NcmContentMetaKey& key, std::vector<NcmContentInfo>& out) {
    out.clear();
    NcmContentInfo infos[32];
    for (s32 start = 0;;) {
        s32 written = 0;
        if (R_FAILED(ncmContentMetaDatabaseListContentInfo(&db, &written, infos, 32, &key, start))) return false;
        out.insert(out.end(), infos, infos + written);
        if (written < 32) return true;
        start += written;
    }
}

bool isSd(u64 storage) { return storage == NcmStorageId_SdCard; }

} // namespace

bool freeSpace(bool sd, std::uint64_t& bytes) {
    NsSession ns;
    s64 value = 0;
    if (!ns.ok || R_FAILED(nsGetFreeSpaceSize(sd ? NcmStorageId_SdCard : NcmStorageId_BuiltInUser, &value))) return false;
    bytes = std::uint64_t(value);
    return true;
}

bool gamePlacement(std::uint64_t appId, GamePlacement& out, std::string& error) {
    out = {};
    NsSession ns;
    NcmSession ncm;
    if (!ns.ok || !ns.ext || !ncm.ok) { error = "Serviços do console indisponíveis."; return false; }
    std::vector<ContentStorageRecord> records;
    if (!listRecords(appId, records, error)) return false;
    for (const auto& rec : records) {
        if (rec.storageId != NcmStorageId_SdCard && rec.storageId != NcmStorageId_BuiltInUser) continue;
        NcmContentMetaDatabase db;
        if (R_FAILED(ncmOpenContentMetaDatabase(&db, NcmStorageId(rec.storageId)))) continue;
        std::vector<NcmContentInfo> infos;
        std::uint64_t total = 0;
        if (listContents(db, rec.metaRecord, infos))
            for (const auto& info : infos) total += contentSize(info);
        ncmContentMetaDatabaseClose(&db);
        if (isSd(rec.storageId)) { out.sizeSd += total; ++out.partsSd; }
        else { out.sizeConsole += total; ++out.partsConsole; }
    }
    return true;
}

bool uninstallGame(std::uint64_t appId, std::string& error) {
    NsSession ns;
    if (!ns.ok) { error = "Serviço de jogos indisponível."; return false; }
    const Result rc = nsDeleteApplicationCompletely(appId);
    if (R_FAILED(rc)) { error = "O console recusou a desinstalação (" + code(rc) + ")."; return false; }
    return true;
}

// Desinstala as partes escolhidas pelo escopo (DLC específica, atualização
// específica ou jogo inteiro), mantendo o resto do jogo instalado. Cada parte
// sai com seus NCAs e o registro de conteúdo dela; o jogo continua no console.
static bool uninstallParts(std::uint64_t appId, UninstallScope scope, std::uint64_t dlcTitleId,
                           std::string& error) {
    NsSession ns;
    NcmSession ncm;
    if (!ns.ok || !ns.ext || !ncm.ok) { error = "Serviços do console indisponíveis."; return false; }
    std::vector<ContentStorageRecord> records;
    if (!listRecords(appId, records, error)) return false;
    // Cada registro vira uma parte: id (titleId), tipo (0 jogo, 1 atualização,
    // 2 DLC) e versão. Campos reais de NcmContentMetaKey: id/version/type,
    // com type em NcmContentMetaType (Application 0x80, Patch 0x81,
    // AddOnContent 0x82) — mesma leitura de installed_titles.cpp.
    std::vector<GamePartInfo> parts(records.size());
    for (size_t i = 0; i < records.size(); ++i) {
        std::uint32_t kind = 0;
        switch (records[i].metaRecord.type) {
            case NcmContentMetaType_Patch: kind = 1; break;
            case NcmContentMetaType_AddOnContent: kind = 2; break;
            default: kind = 0; break; // Application e os demais: o jogo
        }
        parts[i] = {records[i].metaRecord.id, kind, records[i].metaRecord.version};
    }
    const std::vector<GamePartInfo> chosen = partsForScope(parts, scope, dlcTitleId);
    if (chosen.empty()) { error = "A parte pedida não está instalada neste jogo."; return false; }
    bool ok = true;
    std::string firstError;
    for (size_t i = 0; i < records.size(); ++i) {
        const ContentStorageRecord& rec = records[i];
        const GamePartInfo& info = parts[i];
        bool picked = false;
        for (const GamePartInfo& part : chosen)
            if (part.titleId == info.titleId && part.kind == info.kind && part.version == info.version)
                { picked = true; break; }
        if (!picked) continue;
        NcmContentMetaDatabase db;
        NcmContentStorage cs;
        const bool dbOk = R_SUCCEEDED(ncmOpenContentMetaDatabase(&db, NcmStorageId(rec.storageId)));
        const bool csOk = dbOk && R_SUCCEEDED(ncmOpenContentStorage(&cs, NcmStorageId(rec.storageId)));
        if (!dbOk || !csOk) {
            if (dbOk) ncmContentMetaDatabaseClose(&db);
            if (csOk) ncmContentStorageClose(&cs);
            ok = false;
            if (firstError.empty()) firstError = "Não foi possível abrir o armazenamento da parte.";
            continue;
        }
        std::vector<NcmContentInfo> infos;
        listContents(db, rec.metaRecord, infos);
        for (const NcmContentInfo& content : infos) ncmContentStorageDelete(&cs, &content.content_id);
        ncmContentMetaDatabaseRemove(&db, &rec.metaRecord);
        ncmContentMetaDatabaseClose(&db);
        ncmContentStorageClose(&cs);
    }
    if (!ok) { error = firstError; return false; }
    return true;
}

bool uninstallDlc(std::uint64_t appId, std::uint64_t dlcTitleId, std::string& error) {
    return uninstallParts(appId, UninstallScope::SingleDlc, dlcTitleId, error);
}

bool uninstallUpdate(std::uint64_t appId, std::string& error) {
    return uninstallParts(appId, UninstallScope::SingleUpdate, 0, error);
}

bool moveGame(std::uint64_t appId, bool toSd, const std::function<bool(std::uint64_t, std::uint64_t)>& progress,
              std::string& error) {
    NsSession ns;
    NcmSession ncm;
    if (!ns.ok || !ns.ext || !ncm.ok) { error = "Serviços do console indisponíveis."; return false; }
    const NcmStorageId src = toSd ? NcmStorageId_BuiltInUser : NcmStorageId_SdCard;
    const NcmStorageId dst = toSd ? NcmStorageId_SdCard : NcmStorageId_BuiltInUser;
    std::vector<ContentStorageRecord> records;
    if (!listRecords(appId, records, error)) return false;

    struct Part { NcmContentMetaKey key; std::vector<NcmContentInfo> contents; std::vector<std::uint8_t> meta; };
    std::vector<Part> parts;
    NcmContentMetaDatabase srcDb, dstDb;
    NcmContentStorage srcCs, dstCs;
    if (R_FAILED(ncmOpenContentMetaDatabase(&srcDb, src))) { error = "Não foi possível abrir a origem."; return false; }
    struct CloseSrcDb { NcmContentMetaDatabase* d; ~CloseSrcDb() { ncmContentMetaDatabaseClose(d); } } c1{&srcDb};
    if (R_FAILED(ncmOpenContentMetaDatabase(&dstDb, dst))) { error = "Não foi possível abrir o destino."; return false; }
    struct CloseDstDb { NcmContentMetaDatabase* d; ~CloseDstDb() { ncmContentMetaDatabaseClose(d); } } c2{&dstDb};
    if (R_FAILED(ncmOpenContentStorage(&srcCs, src))) { error = "Não foi possível abrir a origem."; return false; }
    struct CloseSrcCs { NcmContentStorage* s; ~CloseSrcCs() { ncmContentStorageClose(s); } } c3{&srcCs};
    if (R_FAILED(ncmOpenContentStorage(&dstCs, dst))) { error = "Não foi possível abrir o destino."; return false; }
    struct CloseDstCs { NcmContentStorage* s; ~CloseDstCs() { ncmContentStorageClose(s); } } c4{&dstCs};

    std::uint64_t total = 0;
    for (const auto& rec : records) {
        if (rec.storageId != std::uint64_t(src)) continue;
        Part part;
        part.key = rec.metaRecord;
        u64 size = 0;
        if (R_FAILED(ncmContentMetaDatabaseGetSize(&srcDb, &size, &part.key)) || size == 0 || size > (1u << 20)) {
            error = "Uma parte do jogo não tem os dados de registro.";
            return false;
        }
        part.meta.resize(size);
        if (R_FAILED(ncmContentMetaDatabaseGet(&srcDb, &part.key, &size, part.meta.data(), part.meta.size())) ||
            !listContents(srcDb, part.key, part.contents)) {
            error = "Não foi possível ler uma parte do jogo.";
            return false;
        }
        for (const auto& c : part.contents) total += contentSize(c);
        parts.push_back(std::move(part));
    }
    if (parts.empty()) { error = toSd ? "O jogo já está todo no cartão." : "O jogo já está todo na memória do console."; return false; }
    s64 free = 0;
    if (R_SUCCEEDED(nsGetFreeSpaceSize(dst, &free)) && std::uint64_t(free) < total + (64ull << 20)) {
        error = "Falta espaço no destino.";
        return false;
    }

    // 1) Copiar e conferir cada NCA para o destino.
    std::vector<NcmContentId> created;
    auto rollback = [&] {
        for (const auto& id : created) ncmContentStorageDelete(&dstCs, &id);
    };
    std::unique_ptr<std::uint8_t[]> buffer(new (std::nothrow) std::uint8_t[4 << 20]);
    if (!buffer) { error = "Memória insuficiente."; return false; }
    std::uint64_t done = 0;
    for (const auto& part : parts) {
        for (const auto& c : part.contents) {
            const std::uint64_t size = contentSize(c);
            bool has = false;
            if (R_SUCCEEDED(ncmContentStorageHas(&dstCs, &has, &c.content_id)) && has) { done += size; continue; }
            NcmPlaceHolderId ph;
            if (R_FAILED(ncmContentStorageGeneratePlaceHolderId(&dstCs, &ph)) ||
                R_FAILED(ncmContentStorageCreatePlaceHolder(&dstCs, &c.content_id, &ph, s64(size)))) {
                rollback();
                error = "Não foi possível reservar espaço no destino.";
                return false;
            }
            Sha256Context hash;
            sha256ContextCreate(&hash);
            bool ok = true;
            for (std::uint64_t pos = 0; pos < size && ok;) {
                const std::size_t n = std::size_t(std::min<std::uint64_t>(4 << 20, size - pos));
                ok = R_SUCCEEDED(ncmContentStorageReadContentIdFile(&srcCs, buffer.get(), n, &c.content_id, s64(pos))) &&
                     R_SUCCEEDED(ncmContentStorageWritePlaceHolder(&dstCs, &ph, pos, buffer.get(), n));
                if (!ok) error = "Erro ao copiar uma parte do jogo.";
                sha256ContextUpdate(&hash, buffer.get(), n);
                pos += n;
                done += n;
                if (ok && progress && !progress(done, total)) { ok = false; error = "Cancelado. O jogo continua onde estava."; }
            }
            u8 digest[32];
            sha256ContextGetHash(&hash, digest);
            if (ok && std::memcmp(digest, c.content_id.c, 16) != 0) { ok = false; error = "A cópia não conferiu. O jogo continua onde estava."; }
            if (ok && R_FAILED(ncmContentStorageRegister(&dstCs, &c.content_id, &ph))) { ok = false; error = "O destino recusou a cópia."; }
            if (!ok) {
                ncmContentStorageDeletePlaceHolder(&dstCs, &ph);
                rollback();
                return false;
            }
            created.push_back(c.content_id);
        }
    }
    // 2) Registrar as partes no destino.
    for (const auto& part : parts) {
        if (R_FAILED(ncmContentMetaDatabaseSet(&dstDb, &part.key, part.meta.data(), part.meta.size()))) {
            for (const auto& p : parts) ncmContentMetaDatabaseRemove(&dstDb, &p.key);
            ncmContentMetaDatabaseCommit(&dstDb);
            rollback();
            error = "O destino recusou o registro do jogo.";
            return false;
        }
    }
    if (R_FAILED(ncmContentMetaDatabaseCommit(&dstDb))) {
        // Sem gravar o registro no destino, o jogo não abriria depois de
        // reiniciar: desfaz tudo e mantém a origem.
        for (const auto& p : parts) ncmContentMetaDatabaseRemove(&dstDb, &p.key);
        ncmContentMetaDatabaseCommit(&dstDb);
        rollback();
        error = "O destino não confirmou o registro do jogo. Nada mudou: o jogo continua onde estava.";
        return false;
    }
    // 3) Trocar o registro do jogo para apontar ao destino.
    const std::vector<ContentStorageRecord> original = records;
    for (auto& rec : records)
        if (rec.storageId == std::uint64_t(src)) rec.storageId = dst;
    nsDeleteApplicationRecord(appId);
    const Result push = nsPushApplicationRecord(appId, 0x3, records.data(), records.size() * sizeof(ContentStorageRecord));
    if (R_FAILED(push)) {
        // Devolve o registro original: o jogo continua abrindo da origem.
        const Result restored = nsPushApplicationRecord(appId, 0x3, const_cast<ContentStorageRecord*>(original.data()),
                                                        original.size() * sizeof(ContentStorageRecord));
        error = "As cópias estão no destino, mas o console recusou trocar o registro (" + code(push) +
                "). A origem não foi apagada.";
        if (R_FAILED(restored))
            error += " O ícone do jogo pode ter sumido do menu: reinstale o jogo pelo arquivo para ele voltar (" +
                     code(restored) + ").";
        return false;
    }
    // 4) Só agora apagar da origem.
    for (const auto& part : parts) {
        for (const auto& c : part.contents) ncmContentStorageDelete(&srcCs, &c.content_id);
        ncmContentMetaDatabaseRemove(&srcDb, &part.key);
    }
    ncmContentMetaDatabaseCommit(&srcDb);
    return true;
}

} // namespace sfm::games
