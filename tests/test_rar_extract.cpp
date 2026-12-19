#include "rar_extract.h"
using namespace sfm::restore;
#include <cassert>
#include <fstream>
#include <iterator>

static int count=0;
#define CHECK(c) do { assert(c); ++count; } while(0)
static uint64_t now() { static uint64_t t=0; return ++t*500; }
struct Screen { bool cancel=false; int percent=-1; uint64_t bytes=0; };
static bool panel(sfm::ui::ExtractionStatus s, void* c) {
    auto& x=*static_cast<Screen*>(c);
    x.percent=s.percent; x.bytes=s.bytes;
    return !(x.cancel && s.bytes>0);
}
static size_t entries(const fs::path& p) {
    return size_t(std::distance(fs::directory_iterator(p),fs::directory_iterator{}));
}
int main(int argc, char** argv) {
    CHECK(argc==5);
    fs::path root=argv[1];
    auto enc=argv[2], plain=argv[3];
    Screen o;
    CHECK(restoreRar(enc,root,"Demo","incorrect",36,now,panel,&o)==Result::Password);
    CHECK(restoreRar(enc,root,"Demo",nullptr,36,now,panel,&o)==Result::Password);
    CHECK(entries(root)==0 && o.percent<100);
    CHECK(restoreRar(argv[4],root,"Demo",nullptr,1200,now,panel,&o)==Result::Format);
    CHECK(entries(root)==0 && o.percent<100);
    o.cancel=true;
    CHECK(restoreRar(enc,root,"Demo","password",36,now,panel,&o)==Result::Cancelled);
    CHECK(entries(root)==0 && o.percent<100 && o.bytes>0);
    o.cancel=false;
    CHECK(restoreRar(enc,root,"Demo","password",37,now,panel,&o)==Result::Format);
    CHECK(entries(root)==0 && o.percent<100);
    CHECK(restoreRar(enc,root,"Demo","password",36,now,panel,&o)==Result::Ok);
    CHECK(entries(root)==1 && o.percent==100 && o.bytes==36);
    CHECK(entries(root/"Demo")==2);
    CHECK(fs::file_size(root/"Demo/a.txt")+fs::file_size(root/"Demo/b.txt")==36);
    CHECK(restoreRar(plain,root,"demo",nullptr,1200,now,panel,&o)==Result::Busy);
    CHECK(entries(root)==1 && o.percent<100 && entries(root/"Demo")==2);
    CHECK(restoreRar(plain,root,"plain",nullptr,1200,now,panel,&o)==Result::Ok);
    CHECK(entries(root)==2 && o.percent==100 && fs::file_size(root/"plain/test.bin")==1200);
    {
        Stage s(root,0,now,nullptr,nullptr);
        CHECK(s.ready());
        for(auto bad:{"../escape","abc/../../escape","/root","C:/path","foo//bar","NUL.txt","a.txt ","a/","a:b"})
            CHECK(!s.begin(bad,1,false));
        CHECK(s.begin("Sub/test",1,false)); CHECK(s.write("A",1) && s.end());
        CHECK(!s.begin("sub/another",1,false));
        CHECK(!s.begin("Sub/test",1,false));
        CHECK(s.commit("bad/name")==Result::Io);
    }
    CHECK(entries(root)==2);
    std::printf("%d verificações aprovadas: RAR5 aberto/protegido gravados, validação, cancelamento, repetição, caminhos e publicação sem sobrescrever.\n",count);
}
