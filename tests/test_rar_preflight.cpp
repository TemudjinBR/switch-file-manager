#include "rar_preflight.h"
#include <cassert>
#include <iostream>
using namespace sfm::rar;
int main(int argc,char** argv) {
    assert(argc == 2);
    std::string base=argv[1];
    const auto open=inspect(base+"/RAR5-sem-senha.rar");
    assert(open.status==Status::Ok && !open.encrypted && open.bytes==1200 && open.files==1);
    const auto guarded=inspect(base+"/RAR5-conteudo-com-senha.rar");
    assert(guarded.status==Status::Ok && guarded.encrypted && guarded.bytes==36 && guarded.files==2);
    for (const char* name:{"truncated.rar","fake.rar","absent.rar"}) {
        auto bad=inspect(base+"/"+name);
        assert(bad.status==Status::Invalid && !bad.encrypted && bad.bytes==0 && bad.files==0);
    }
    auto cancelled=inspect(base+"/RAR5-sem-senha.rar", +[](void*){return false;});
    assert(cancelled.status==Status::Cancelled && !cancelled.bytes);
    int calls=0;
    auto during=inspect(base+"/RAR5-conteudo-com-senha.rar",+[](void* p){return ++*static_cast<int*>(p)<3;},&calls);
    assert(during.status==Status::Cancelled && calls==3 && !during.files);
    std::cout << "7 preflight cases passed; real RAR5 fixtures classified without extracting or requesting passwords.\n";
}
