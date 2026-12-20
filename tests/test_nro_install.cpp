#include "nro_install.h"
#include <cassert>
#include <iostream>
#include <iterator>
using namespace sfm::nro_install;
static void put(std::string& p,int off,uint32_t n) {
    for(int i=0;i<4;++i) p.at(off+i)=char(n>>(i*8));
}
static std::string data(const fs::path& p){
    std::ifstream f(p,std::ios::binary);
    return {std::istreambuf_iterator<char>(f),std::istreambuf_iterator<char>()};
}
struct Context{fs::path root; Phase abort=Phase::Copy; bool sabotage=false; unsigned frames=0; fs::path collide{};};
static bool interrupt(void* ptr,Phase phase,uint64_t done,uint64_t total){
    auto& c=*static_cast<Context*>(ptr); ++c.frames;
    if(c.sabotage && phase==Phase::Copy && done==total){
        // Abort is deliberately omitted to exercise post-write integrity verification.
        return true;
    }
    if(c.sabotage && phase==Phase::Verify && done==0){
        fs::path partial;
        for (const auto& entry:fs::directory_iterator(c.root))
            if(entry.path().filename().string().rfind(".sfm-install-",0)==0) partial=entry.path()/".install.part";
        assert(!partial.empty());
        std::fstream f(partial,std::ios::binary|std::ios::in|std::ios::out);
        assert(f); f.seekp(0x100); f.put('!');
        return true;
    }
    if(!c.collide.empty()) {
        if (phase==Phase::Verify && done==total) {
            assert(fs::create_directory(c.collide));
            std::ofstream(c.collide/"other.txt")<<"do not overwrite";
        }
        return true;
    }
    return c.sabotage || phase!=c.abort || done==0;
}
int main(int argc,char** argv) {
    assert(argc==4);
    const fs::path scratch=argv[1], app=argv[2], helper=argv[3];
    const auto sd=scratch/"switch", src=scratch/"example.nro", pkg=scratch/"wrong.nsp";
    fs::create_directory(sd);
    std::string example(150000,'x');
    put(example,0x10,0x304f524e); put(example,0x14,0);
    put(example,0x18,example.size()); put(example,0x1c,0);
    put(example,0x20,0); put(example,0x24,example.size());
    put(example,0x28,example.size()); put(example,0x2c,0);
    put(example,0x30,example.size()); put(example,0x34,0);
    {std::ofstream f(src,std::ios::binary);f<<example;}
    fs::copy_file(src,pkg);
    assert(installNew(pkg,sd,"Pkg")==Result::Unsupported);
    assert(installNew(src,sd,"../escape")==Result::InvalidName);
    assert(installNew(src,sd,"COM1")==Result::InvalidName);
    assert(installNew(src,sd,"Demo")==Result::Ok);
    assert(data(sd/"Demo"/"Demo.nro")==example);
    assert(installNew(src,sd,"demo")==Result::Exists);
    assert(data(sd/"Demo"/"Demo.nro")==example);
    assert(!fs::exists(sd/"Demo"/".install.part"));
    Context copyAbort{};
    assert(installNew(src,sd,"CancelCopy",interrupt,&copyAbort)==Result::Cancel);
    assert(copyAbort.frames==2 && !fs::exists(sd/"CancelCopy"));
    Context verifyAbort{};verifyAbort.abort=Phase::Verify;
    assert(installNew(src,sd,"CancelVerify",interrupt,&verifyAbort)==Result::Cancel);
    assert(verifyAbort.frames>4 && !fs::exists(sd/"CancelVerify"));
    Context corrupt{sd,Phase::Verify,true,0};
    assert(installNew(src,sd,"Mismatch",interrupt,&corrupt)==Result::Write);
    assert(!fs::exists(sd/"Mismatch"));
    {std::ofstream f(scratch/"short.nro",std::ios::binary); f.write(example.data(),0x75);}
    assert(installNew(scratch/"short.nro",sd,"Short")==Result::Unsupported);
    auto invalid=example; put(invalid,0x24,0xffffffff);
    {std::ofstream f(scratch/"bad.nro",std::ios::binary); f<<invalid;}
    assert(installNew(scratch/"bad.nro",sd,"Bad")==Result::Unsupported);
    fs::create_symlink(src,scratch/"link.nro");
    assert(installNew(scratch/"link.nro",sd,"Link")==Result::Source);
    fs::create_directory_symlink(sd,scratch/"linked-switch");
    assert(installNew(src,scratch/"linked-switch","Target")==Result::Destination);
    assert(installNew(app,sd,"RealApp")==Result::Ok);
    assert(data(app)==data(sd/"RealApp"/"RealApp.nro"));
    assert(installNew(helper,sd,"RealHelper")==Result::Ok);
    assert(data(helper)==data(sd/"RealHelper"/"RealHelper.nro"));
    assert(!fs::exists(sd/"Pkg") && !fs::exists(sd/"Bad") && !fs::exists(sd/"Short"));
    Context race{}; race.collide=sd/"AlreadyExists";
    assert(installNew(src,sd,"AlreadyExists",interrupt,&race)==Result::Exists);
    assert(data(race.collide/"other.txt")=="do not overwrite");
    assert(!fs::exists(race.collide/"AlreadyExists.nro"));
    for (const auto& entry:fs::directory_iterator(sd))
        assert(entry.path().filename().string().rfind(".sfm-install-",0)!=0);
    std::cout<<"Homebrew integration core: passed real NRO, interruption, corruption and concurrent destination checks.\n";
}
