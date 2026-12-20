#pragma once
#include "publish_dir.h"
#include <cstdlib>
#include <array>
#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <string>
#include <fcntl.h>
#include <unistd.h>

namespace sfm::nro_install {
namespace fs = std::filesystem;
enum class Result { Ok, Source, Unsupported, InvalidName, Destination, Exists, Read, Write, Cancel };
enum class Phase { Copy, Verify };
using Progress = bool (*)(void*,Phase,uint64_t,uint64_t);
constexpr uintmax_t max_size = 512ULL * 1024 * 1024;
inline uint32_t le32(const unsigned char* p) {
    return uint32_t(p[0]) | uint32_t(p[1])<<8 | uint32_t(p[2])<<16 | uint32_t(p[3])<<24;
}
inline uint64_t le64(const unsigned char* p) {
    return le32(p) | uint64_t(le32(p+4))<<32;
}
inline bool structure(std::ifstream& f,uintmax_t length) {
    std::array<unsigned char,0x80> h{};
    if (length < h.size() || length > max_size || !f.read(reinterpret_cast<char*>(h.data()),h.size()))
        return false;
    const auto size=le32(h.data()+0x18);
    if (le32(h.data()+0x10)!=0x304f524e || le32(h.data()+0x14)!=0 ||
        (le32(h.data()+0x1c)&~1u)!=0 || size < h.size() || size>length) return false;
    uint64_t end=0;
    for (int i=0;i<3;++i) {
        const auto off=le32(h.data()+0x20+i*8), len=le32(h.data()+0x24+i*8);
        if (off<end || off>size || len>size-off || (i==0 && (off!=0 || len<h.size()))) return false;
        end=uint64_t(off)+len;
    }
    if (size<length) {
        std::array<unsigned char,0x38> a{};
        const auto assets=length-size;
        f.seekg(size);
        if (assets<a.size() || !f.read(reinterpret_cast<char*>(a.data()),a.size()) ||
            le32(a.data())!=0x54455341 || le32(a.data()+4)!=0) return false;
        for (int i=0;i<3;++i) {
            const auto off=le64(a.data()+8+i*16), len=le64(a.data()+16+i*16);
            if (len && (off<a.size() || off>assets || len>assets-off)) return false;
        }
    }
    f.seekg(0);
    return bool(f);
}
inline std::string lower(std::string s) {
    for(auto& c:s) if(c>='A'&&c<='Z') c=char(c-'A'+'a');
    return s;
}
inline bool validStem(const std::string& s) {
    if(s.empty() || s.size()>64 || lower(s)=="con" || lower(s)=="prn" ||
       lower(s)=="nul" || lower(s)=="aux") return false;
    const auto l=lower(s);
    if(l.size()==4 && (l.substr(0,3)=="com" || l.substr(0,3)=="lpt") && l[3]>='0' && l[3]<='9') return false;
    return std::all_of(s.begin(),s.end(),[](unsigned char c) {
        return (c>='0'&&c<='9') || (c>='a'&&c<='z') || (c>='A'&&c<='Z') || c=='-' || c=='_';
    });
}
// User-confirmed action. The caller supplies the trusted app-owned /switch path.
// Only new folders are accepted; an interrupted .part is never a launchable app.
inline Result installNew(const fs::path& source,const fs::path& switchDir,const std::string& name,Progress progress=nullptr,void* ctx=nullptr) {
    if(!validStem(name)) return Result::InvalidName;
    if(lower(source.extension().string())!=".nro") return Result::Unsupported;
    std::error_code ec;
    if(!fs::is_regular_file(fs::symlink_status(source,ec)) || ec) return Result::Source;
    auto total=fs::file_size(source,ec);
    if(ec) return Result::Source;
    std::ifstream in(source,std::ios::binary);
    if(!in) return Result::Source;
    if(!structure(in,total)) return Result::Unsupported;
    if(!fs::is_directory(fs::symlink_status(switchDir,ec)) || ec) return Result::Destination;
    fs::directory_iterator it(switchDir,ec), end;
    const auto folded=lower(name);
    for(;!ec && it!=end;it.increment(ec)) {
        const auto entry=lower(it->path().filename().string());
        if(entry==folded || entry==folded+".nro") return Result::Exists;
    }
    if(ec) return Result::Destination;
    const auto space=fs::space(switchDir,ec);
    if(!ec && space.available<total) return Result::Destination;
    ec.clear();
    const auto dir=switchDir/name;
    auto pattern=(switchDir/".sfm-install-XXXXXX").string();
    const auto stage=mkdtemp(pattern.data());
    if(!stage) return Result::Destination;
    const fs::path temp(stage);
    const auto part=temp/".install.part", ready=temp/(name+".nro");
    struct Clean {
        fs::path part, ready, temp; bool done=false;
        ~Clean(){
            if(done) return;
            std::error_code ec;
            fs::remove(part,ec);
            fs::remove(ready,ec);
            fs::remove(temp,ec);
        }
    } clean{part,ready,temp};
    const auto update=[&](Phase phase,uint64_t n) {return !progress || progress(ctx,phase,n,total);};
    if(!update(Phase::Copy,0)) return Result::Cancel;
    std::ofstream out(part,std::ios::binary|std::ios::out|std::ios::trunc);
    if(!out) return Result::Write;
    // Keep large buffers off the Switch stack; memory remains bounded per operation.
    std::string a(64*1024,'\0'),b(a.size(),'\0');
    uint64_t done=0;
    while(done<total) {
        const auto n=static_cast<std::streamsize>(std::min<uint64_t>(a.size(),total-done));
        if(!in.read(a.data(),n)) return Result::Read;
        if(!out.write(a.data(),n)) return Result::Write;
        done+=static_cast<uint64_t>(n);
        if(!update(Phase::Copy,done)) return Result::Cancel;
    }
    if(in.peek()!=std::char_traits<char>::eof() || in.bad()) return Result::Read;
    out.flush();
    out.close();
    if(!out) return Result::Write;
    // Sincronizar com o cartão antes de verificar/publicar (mesma regra do
    // fechamento para cópia e extração): sem isso, queda de energia pode
    // deixar um .nro truncado com nome definitivo.
    {
        const int fd=::open(part.c_str(),O_RDWR);
        if(fd<0) return Result::Write;
        const bool synced=::fsync(fd)==0;
        const bool closed=::close(fd)==0;
        if(!synced || !closed) return Result::Write;
    }
    in.clear();
    in.seekg(0);
    std::ifstream verify(part,std::ios::binary);
    if(!verify || !in) return Result::Read;
    if(!update(Phase::Verify,0)) return Result::Cancel;
    done=0;
    while(done<total) {
        const auto n=static_cast<std::streamsize>(std::min<uint64_t>(a.size(),total-done));
        if(!in.read(a.data(),n) || !verify.read(b.data(),n)) return Result::Read;
        if(!std::equal(a.data(),a.data()+n,b.data())) return Result::Write;
        done+=static_cast<uint64_t>(n);
        if(!update(Phase::Verify,done)) return Result::Cancel;
    }
    if(verify.peek()!=std::char_traits<char>::eof() || verify.bad() ||
       in.peek()!=std::char_traits<char>::eof() || in.bad()) return Result::Read;
    verify.close();
    // The .nro is named only within our stage before publishing the whole directory.
    // Do not pass a file managed by another app to rename/remove.
    fs::rename(part,ready,ec);
    if(ec) return Result::Destination;
    using sfm::restore::PublishedDir;
    switch(sfm::restore::publishDir(temp.c_str(),dir.c_str())) {
        case PublishedDir::Exists: return Result::Exists;
        case PublishedDir::Blocked: return Result::Destination;
        case PublishedDir::Ok: break;
    }
    clean.done=true;
    return Result::Ok;
}
} // namespace sfm::nro_install
