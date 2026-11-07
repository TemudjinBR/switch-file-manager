#include "app_input.h"
#define main sfm_application_main
#include "../../src/app/main.cpp"
#undef main
#include <cassert>
#include <fstream>
namespace sfm::ui { bool initialize() { return initializePreview("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"); } }
static void seed() {
    g_session={};g_hint.clear();active=0;
    panes[0]={};panes[1]={};
    panes[0].path="sdmc:/fixtures";panes[0].reload();
    host_input::reset();tp={};
}
int main(int argc,char** argv) {
    assert(argc==2 && initialize());
    std::string mode=argv[1]; seed();
    if(mode=="hierarchy") {
        host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A); // Organização
        host_input::tap(HidNpadButton_A); // Ordenar e buscar
        host_input::tap(HidNpadButton_B); // volta Organização
        host_input::tap(HidNpadButton_B); // volta raiz
        host_input::tap(HidNpadButton_B); // fecha raiz
        globalMenu();
        assert(host_input::position>=host_input::frames.size()-1);
        assert(!g_quit);
    } else if(mode=="layout-long") {
        std::string longText;
        for(int i=0;i<120;++i)longText+="erro UTF-8: ação não concluída; caminho técnico preservado\n";
        std::vector<std::string> options(30,std::string(240,'x'));
        Dialog dialog("Teste integral",longText,options,0,[](const std::string& t){return textWidth(fM,t);});
        assert(dialog.pages.size()>10);
        for(const auto& page:dialog.pages) {
            assert(page.size()<=13);
            for(const auto& row:page)assert(textWidth(fM,row.text)<=Dialog::width-80);
        }
        assert(Dialog::contentY+13*Dialog::lineHeight<574);
        assert(Dialog::y+Dialog::height<646);
        dialog.draw();
    } else if(mode=="selection-combination") {
        host_input::frames={HidNpadButton_ZL,HidNpadButton_ZL|HidNpadButton_Y,0,HidNpadButton_A,0, HidNpadButton_B,0};
        padUpdate(&pad);padUpdate(&pad);handleInput();
        assert(panes[0].marks.size()==panes[0].items.size());
        assert(panes[0].marks.size()>=3);
    } else if(mode=="sort-size") {
        host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);host_input::tap(HidNpadButton_B);
        sortMenu();
        assert(panes[0].sortMode==1 && panes[0].sortDesc);
        u64 previous=UINT64_MAX;
        for(const auto& e:panes[0].items) if(!e.dir) { assert(e.size<=previous);previous=e.size; }
    } else if(mode=="filter-clear") {
        host_input::text="zebra";
        for(int i=0;i<5;++i)host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);host_input::tap(HidNpadButton_B);
        sortMenu();assert(panes[0].items.size()==1 && panes[0].items[0].name=="zebra.txt");
        host_input::reset();
        for(int i=0;i<6;++i)host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);host_input::tap(HidNpadButton_B);
        sortMenu();assert(panes[0].items.size()>=3);
    } else return 2;
    shutdown();
}
