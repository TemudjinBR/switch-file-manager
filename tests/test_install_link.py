"""Normalização de links para instalar jogos (0.12.1), independente de libnx."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]

CPP = r"""
#include "games/game_install.h"
#include <cassert>
using sfm::games::normalizeLink;
using sfm::games::isInstallable;
using sfm::games::parseListing;
using sfm::games::linkFileName;
using sfm::games::normalizeServerAddress;
int main() {
    // Google Drive: link de compartilhamento vira download direto.
    assert(normalizeLink("https://drive.google.com/file/d/1AbCdEfGhIjKlMnOp_q-rS/view?usp=sharing") ==
           "https://drive.usercontent.google.com/download?id=1AbCdEfGhIjKlMnOp_q-rS&export=download&confirm=t");
    assert(normalizeLink("drive.google.com/open?id=1AbCdEfGhIjKlMnOp") ==
           "https://drive.usercontent.google.com/download?id=1AbCdEfGhIjKlMnOp&export=download&confirm=t");
    assert(normalizeLink("https://drive.google.com/file/d/x/view").empty());
    // Dropbox: página (dl=0) vira arquivo (dl=1).
    assert(normalizeLink("https://www.dropbox.com/s/abc/jogo.nsp?dl=0") == "https://www.dropbox.com/s/abc/jogo.nsp?dl=1");
    assert(normalizeLink("https://www.dropbox.com/s/abc/jogo.nsp") == "https://www.dropbox.com/s/abc/jogo.nsp?dl=1");
    // Servidor comum, inclusive na rede local, com espaços nas pontas.
    assert(normalizeLink("  http://192.168.0.10:8000/jogo.nsp ") == "http://192.168.0.10:8000/jogo.nsp");
    assert(normalizeLink("exemplo.com/jogo.xci") == "https://exemplo.com/jogo.xci");
    // Recusados: outros protocolos, espaços internos, vazio, sem domínio.
    assert(normalizeLink("ftp://x.com/a").empty());
    assert(normalizeLink("file:///sdmc/a.nsp").empty());
    assert(normalizeLink("https://exa mple.com/a").empty());
    assert(normalizeLink("").empty());
    assert(normalizeLink("https://").empty());
    // Extensões aceitas, sem diferenciar maiúsculas.
    assert(isInstallable("a.nsp") && isInstallable("B.NSZ") && isInstallable("c.Xci") && isInstallable("d.xcz"));
    assert(!isInstallable("e.zip") && !isInstallable("nsp") && !isInstallable("f.nro"));
    // Servidor no celular: sem protocolo vira http (sem cadeado); com protocolo fica como está.
    assert(normalizeServerAddress(" 192.168.0.5:8080 ") == "http://192.168.0.5:8080");
    assert(normalizeServerAddress("https://exemplo.com/jogos/") == "https://exemplo.com/jogos/");
    assert(normalizeServerAddress("ftp://192.168.0.5").empty() && normalizeServerAddress("").empty());
    // Nome do arquivo a partir do link, com %XX e + decodificados.
    assert(linkFileName("http://10.0.0.2:8080/Meu%20Jogo%20%5Bv0%5D.nsp?x=1") == "Meu Jogo [v0].nsp");
    assert(linkFileName("http://10.0.0.2:8080/a+b.xci") == "a b.xci");
    // Página de pasta de um servidor no celular: só jogos, links relativos e absolutos, sem repetir.
    const std::string html =
        "<a href=\"../\">..</a><a href=\"Jogo%201.nsp\">Jogo 1.nsp</a>"
        "<a href='/raiz/b.XCI'>b</a><a href=\"http://outro:1/c.nsz\">c</a>"
        "<a href=\"foto.jpg\">foto</a><a href=\"Jogo%201.nsp\">de novo</a><a href=d.xcz>d</a>";
    const auto links = parseListing(html, "http://192.168.0.5:8080/jogos/");
    assert(links.size() == 4);
    assert(links[0] == "http://192.168.0.5:8080/jogos/Jogo%201.nsp");
    assert(links[1] == "http://192.168.0.5:8080/raiz/b.XCI");
    assert(links[2] == "http://outro:1/c.nsz");
    assert(links[3] == "http://192.168.0.5:8080/jogos/d.xcz");
    // Endereço sem barra no fim: a pasta é a raiz do servidor.
    assert(parseListing("<a href=\"e.nsp\">", "http://10.0.0.2:8000")[0] == "http://10.0.0.2:8000/e.nsp");
}
"""


class InstallLinkTests(unittest.TestCase):
    def test_normalize_link(self):
        compiler = shutil.which("g++")
        self.assertIsNotNone(compiler)
        with tempfile.TemporaryDirectory(prefix="sfm_link_") as directory:
            source = Path(directory) / "link.cpp"
            executable = Path(directory) / "link"
            source.write_text(CPP, encoding="utf-8")
            subprocess.run([compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "include"),
                            str(source), str(ROOT / "src/install/install_link.cpp"), "-o", str(executable)],
                           check=True, capture_output=True, text=True)
            subprocess.run([str(executable)], check=True)


if __name__ == "__main__":
    unittest.main()
