# Compiles the exact overlay function with a minimal substitute for rendering.
from pathlib import Path
import subprocess
import tempfile
source = (Path(__file__).resolve().parents[1] / "src/app/main.cpp").read_text()
overlay = source.split("static void drawProgressOverlay() {", 1)[1].split("\nstatic void operationTouch()", 1)[0]
duration = source.split("static std::string formatDuration(", 1)[1].split("\nstatic void beginTransferProgress()", 1)[0]
assert "if (down & HidNpadButton_B) g_cancel = true;" in source
assert source.index("if (down & HidNpadButton_B) askStop();", source.index("static void tickProgress")) < source.index("if (!force && now - g_lastUI < pace)")
prelude = r'''
#include "ui/extraction_progress.h"
#include <cassert>
#include <cstdio>
#include <string>
#include <vector>
using u64 = uint64_t;
using namespace sfm::ui;
namespace gd { namespace downloads {
enum class State { Downloading };
const char* label(State) {return "Baixando";}
}}
struct S {u64 networkBytes=0, attempt=1, maxAttempts=1, delayMs=0; gd::downloads::State state=gd::downloads::State::Downloading;} g_dlStatus;
u64 g_pDone=0,g_pTotal=0,g_pStartMs=0,g_pFilesTotal=0,g_pFilesDone=0, now=0;
bool g_extractionProgressVisible=true,g_pCountFiles=false,g_dlActive=false,g_dlPaused=false;
int g_operationPage=0,g_operationControls=0;
std::string g_pName="Teste multi-arquivo.zip",g_pTitle="Extraindo...";
ExtractionProgress g_extractionProgress;
std::string rendered, renderedTitle;
size_t g_phoneItem=0, g_phoneTotal=0;
int pct=-1;
u64 barTotal=0;
bool cancelButton=false;
u64 progressNowMs(){return now;}
std::string fmtSize(u64 n){return std::to_string(n)+" B";}
struct {bool active=false;} g_transfer;
int transferScreens=0;
void drawTransferScreen(){++transferScreens;}
struct OperationPanel {
 int page=0,percentOverride=-1;
 u64 done=0,total=0;
 bool cancellable=false,quick=false,download=false,paused=false;
 std::vector<double> sparkline;
 OperationPanel(const std::string& title,const std::string& text){renderedTitle=title; rendered=text;}
 void turn(int i){page=i;}
 struct Layout {int controls;};
 Layout layout(){return {1};}
 void draw(u64){pct=percentOverride; barTotal=total; cancelButton=cancellable;}
};
'''
checks = r'''
int main() {
 g_extractionProgress.start(1000,0);
 g_pDone=100; now=1000; drawProgressOverlay();
 assert(cancelButton && rendered.find("calculando")!=std::string::npos);
 g_pDone=290; now=2000; drawProgressOverlay();
 assert(pct==29 && barTotal==100 && rendered.find("Extraído: 290 B / 1000 B")==0);
 assert(rendered.find("Tempo restante estimado:")!=std::string::npos && rendered.find(g_pName)!=std::string::npos);
 g_pDone=1000; now=3000; drawProgressOverlay();
 assert(pct==99 && rendered.find("Verificando integridade")!=std::string::npos);
 g_extractionProgress.verified(1000); drawProgressOverlay();
 assert(pct==100 && rendered.find("restante")==std::string::npos);
 g_extractionProgress.start(0,3000); g_pDone=94; drawProgressOverlay();
 assert(pct==-1 && barTotal==0 && rendered.find("Extraído: 94 B")==0);
 g_extractionProgressVisible=false; g_pTotal=1000; drawProgressOverlay();
 assert(barTotal==1000 && pct==-1 && rendered.find("Extraído:")==std::string::npos);
 assert(renderedTitle==g_pTitle);
 g_phoneItem=2; g_phoneTotal=5; g_pTitle="Torrente"; drawProgressOverlay();
 assert(renderedTitle.find("Downloads")==0 && renderedTitle.find("2/5")!=std::string::npos &&
        renderedTitle.find("Torrente")!=std::string::npos);
 // Downloads e instalações usam a tela própria, não este painel.
 g_transfer.active=true; renderedTitle.clear(); drawProgressOverlay();
 assert(transferScreens==1 && renderedTitle.empty());
 puts("9 overlay assertions passed; B capture remains before UI throttling");
}
'''
with tempfile.TemporaryDirectory() as d:
    cpp = Path(d) / "overlay.cpp"
    binary = Path(d) / "overlay"
    cpp.write_text(prelude + "static std::string formatDuration(" + duration + "\nstatic void drawProgressOverlay() {" + overlay + checks)
    subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-fsanitize=undefined", "-I" + str(Path(__file__).resolve().parents[1] / "include"), cpp, "-o", binary], check=True)
    subprocess.run([binary], check=True)
