// Switch File Manager — testes de host da fila de downloads da loja
// (ver src/store/download_queue.cpp). Lógica pura: estados, ordem FIFO,
// pausar/retomar e persistência em arquivo. Sem rede, sem Switch.
#include "store/download_queue.h"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <string>

using namespace sfm::store;

int main() {
    // ---- adicionar: id único, ordem FIFO, entrada inválido não entra ----
    DownloadQueue q;
    assert(q.empty());
    const std::string a = q.add("Jogo A", "magnet:?xt=urn:btih:aaa", "/sd/sfm/Jogo A.nsz");
    const std::string b = q.add("Jogo B", "/sd/sfm/Jogo B.torrent", "/sd/sfm/Jogo B");
    assert(!a.empty() && !b.empty() && a != b);
    assert(q.size() == 2);
    assert(q.add("", "magnet:?x", "/sd/x").empty());          // sem nome
    assert(q.add("Sem origem", "", "/sd/x").empty());          // sem origem
    assert(q.size() == 2);
    assert(q.next()->id == a);                                  // FIFO: primeiro pendente
    puts("fila ok");

    // ---- pausar/retomar: estados e ordem ----
    assert(q.pause(a));
    assert(q.find(a)->state == DlState::Paused);
    assert(q.next()->id == b);                                  // pausado sai da frente
    assert(!q.pause(a));                                        // pausado não pausa de novo
    assert(q.resume(a));
    assert(q.find(a)->state == DlState::Pending);
    assert(q.next()->id == a);                                  // voltou para a frente (FIFO)
    assert(!q.resume(a));                                       // pendente não retoma
    assert(q.pause("dl999") == false);                          // id inexistente
    puts("pause/resume ok");

    // ---- marcar estados: rodando, progresso, concluído, falhou ----
    q.markRunning(b);
    assert(q.find(b)->state == DlState::Running);
    q.setProgress(b, 512, 1024);
    assert(q.find(b)->doneBytes == 512 && q.find(b)->totalBytes == 1024);
    q.markDone(b, 1024, 1024);
    assert(q.find(b)->state == DlState::Done);
    assert(q.next()->id == a);                                  // 'a' continua pendente, 'b' saiu da fila de execução
    const std::string c = q.add("Jogo C", "magnet:?xt=urn:btih:ccc", "/sd/sfm/Jogo C.nsz");
    q.markRunning(c);
    q.markFailed(c, 256, 2048, "TOR-04");
    assert(q.find(c)->state == DlState::Failed);
    assert(q.find(c)->note == "TOR-04");
    assert(q.resume(c));                                        // falhou → pendente (tentar de novo)
    assert(q.find(c)->note.empty());
    puts("estados ok");

    // ---- pauseAll/resumeAll ----
    q.add("Jogo D", "magnet:?xt=urn:btih:ddd", "/sd/sfm/Jogo D.nsz");
    assert(q.pauseAll());
    for (const auto& item : q.items())
        if (item.state != DlState::Done) assert(item.state == DlState::Paused);
    assert(q.next() == nullptr);
    assert(q.resumeAll());
    for (const auto& item : q.items())
        if (item.state != DlState::Done) assert(item.state == DlState::Pending);
    puts("pauseAll/resumeAll ok");

    // ---- remover ----
    const std::string d = q.items().front().id;
    assert(q.remove(d));
    assert(!q.remove(d));                                       // remover de novo não existe
    assert(q.find(d) == nullptr);
    puts("remover ok");

    // ---- persistência: salvar e recarregar preserva tudo ----
    // (garante ao menos um item em execução antes de salvar)
    q.markRunning(q.items().back().id);
    const std::string path = "/tmp/sfm-test-dlqueue.txt";
    std::string err;
    assert(q.save(path, err));
    DownloadQueue reloaded;
    assert(reloaded.load(path, err));
    assert(reloaded.size() == q.size());
    for (size_t i = 0; i < q.size(); ++i) {
        const DlItem& want = q.items()[i];
        const DlItem& got = reloaded.items()[i];
        assert(got.id == want.id && got.name == want.name && got.source == want.source);
        assert(got.destination == want.destination && got.doneBytes == want.doneBytes);
        assert(got.totalBytes == want.totalBytes && got.note == want.note);
        // Executando vira pendente ao recarregar (a sessão não sobrevive).
        DlState wantState = want.state == DlState::Running ? DlState::Pending : want.state;
        assert(got.state == wantState);
    }
    // Ids novos depois de recarregar não colidem com os existentes.
    const size_t before = reloaded.size();
    const std::string fresh = reloaded.add("Novo", "magnet:?xt=urn:btih:eee", "/sd/x");
    assert(!fresh.empty() && reloaded.size() == before + 1);
    for (size_t i = 0; i < before; ++i) assert(reloaded.items()[i].id != fresh);
    puts("persistência ok");

    // ---- caracteres difíceis sobrevivem ao ida-e-volta ----
    DownloadQueue tricky;
    tricky.add("Jogo|com barra\nNova", "magnet:?xt=urn:btih:fff|tr=http://x/y|z", "/sd/sfm/Jogo\\nome.nsz");
    assert(tricky.save(path, err));
    DownloadQueue back;
    assert(back.load(path, err));
    assert(back.size() == 1);
    assert(back.items()[0].name == "Jogo|com barra\nNova");
    assert(back.items()[0].source == "magnet:?xt=urn:btih:fff|tr=http://x/y|z");
    assert(back.items()[0].destination == "/sd/sfm/Jogo\\nome.nsz");
    std::remove(path.c_str());
    puts("escape ok");

    // ---- arquivo ausente/inválido não derruba a loja ----
    DownloadQueue fresh2;
    err.clear();
    assert(!fresh2.load("/tmp/sfm-test-dlqueue-nao-existe.txt", err));
    assert(!err.empty() && fresh2.empty());
    {
        std::ofstream f("/tmp/sfm-test-dlqueue-bad.txt");
        f << "SFM-DLQ 2\n"; // cabeçalho sem versão/nextId válidos
    }
    err.clear();
    assert(!fresh2.load("/tmp/sfm-test-dlqueue-bad.txt", err));
    assert(!err.empty() && fresh2.empty());
    {
        std::ofstream f("/tmp/sfm-test-dlqueue-bad2.txt");
        f << "SFM-DLQ 1 7\n" << "dl1|Só|três\ncampos\n";
    }
    err.clear();
    assert(!fresh2.load("/tmp/sfm-test-dlqueue-bad2.txt", err));
    assert(!err.empty() && fresh2.empty());
    std::remove("/tmp/sfm-test-dlqueue-bad.txt");
    std::remove("/tmp/sfm-test-dlqueue-bad2.txt");
    puts("arquivo inválido ok");

    puts("download queue host tests OK");
    return 0;
}