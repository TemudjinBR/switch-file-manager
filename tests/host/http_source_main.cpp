// Teste de host de src/install/http_source.cpp contra um servidor local.
#include "games/game_install.h"
#include "network/socket_runtime.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <string>

namespace sfm::net {
bool acquire(Client, std::string&) { return true; }
void release(Client) {}
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string base = argv[1];
    // 1. Servidor com intervalos: tamanho e leituras parciais.
    auto source = sfm::games::httpSource(base + "/range/jogo.nsp");
    assert(source.name == "jogo.nsp");
    std::uint64_t size = 0; std::string error;
    assert(source.size(size, error) && size == 300000);
    std::string got;
    auto collect = [&](const std::uint8_t* d, std::size_t n) { got.append(reinterpret_cast<const char*>(d), n); return true; };
    assert(source.read(1000, 1009, collect, error));
    assert(got.size() == 10);
    for (int i = 0; i < 10; ++i) assert((unsigned char)got[i] == (1000 + i) % 251);
    got.clear();
    assert(source.read(0, size - 1, collect, error) && got.size() == size);
    // 2. Interromper pelo sink.
    assert(!source.read(0, size - 1, [](const std::uint8_t*, std::size_t) { return false; }, error));
    // 3. Servidor sem intervalos é recusado com mensagem clara.
    auto plain = sfm::games::httpSource(base + "/plain/a.nsp");
    assert(!plain.size(size, error) && error.find("partes") != std::string::npos);
    // 4. Página HTML no lugar do arquivo.
    auto page = sfm::games::httpSource(base + "/html/a.nsp");
    assert(!page.size(size, error) && error.find("página") != std::string::npos);
    // 5. Redirecionamento é seguido; 404 tem mensagem.
    auto moved = sfm::games::httpSource(base + "/redirect");
    assert(moved.size(size, error) && size == 300000);
    auto missing = sfm::games::httpSource(base + "/missing");
    assert(!missing.size(size, error) && error.find("não encontrado") != std::string::npos);
    // 6. Aviso de arquivo grande do Google Drive: segue o botão de confirmação.
    auto warned = sfm::games::httpSource(base + "/drivewarn?id=1AbCdEfGhIjK");
    assert(warned.size(size, error) && size == 300000);
    got.clear();
    assert(warned.read(0, 99, collect, error) && got.size() == 100);
    // 7. Limite de downloads do Drive tem mensagem própria.
    auto quota = sfm::games::httpSource(base + "/quota");
    assert(!quota.size(size, error) && error.find("limite de downloads") != std::string::npos);
    // 8. Queda de rede no meio: falha marcada para nova tentativa e retomada
    //    do mesmo byte completa o arquivo sem repetir dados.
    auto flaky = sfm::games::httpSource(base + "/flaky/jogo.nsp");
    assert(flaky.size(size, error) && size == 300000);
    got.clear();
    assert(!flaky.read(0, size - 1, collect, error));
    assert(flaky.retryable() && got.size() > 0 && got.size() < size);
    assert(flaky.read(got.size(), size - 1, collect, error) && got.size() == size);
    for (size_t i = 0; i < got.size(); i += 4999) assert((unsigned char)got[i] == i % 251);
    // 9. Nome do arquivo vem do servidor quando informado.
    assert(flaky.fileName().empty());
    auto named = sfm::games::httpSource(base + "/named?id=1");
    assert(named.size(size, error) && named.fileName() == "Jogo Teste [v0].nsp");
    // 10. Montagem do endereço de confirmação.
    assert(sfm::games::confirmationLink("<p>nada</p>", "https://x.com/a").empty());
    assert(sfm::games::confirmationLink(
        "<form id=\"download-form\" action=\"https://drive.usercontent.google.com/download\">"
        "<input type=\"hidden\" name=\"id\" value=\"A1\"><input type=\"hidden\" name=\"at\" value=\"x&amp;y\"></form>",
        "https://drive.usercontent.google.com/download?id=A1") ==
        "https://drive.usercontent.google.com/download?id=A1&at=x%26y");
    // 11. Pasta de um servidor na rede local: lista só os jogos.
    std::vector<std::string> links;
    assert(sfm::games::fetchListing(base + "/lista/", links, error) && links.size() == 2);
    assert(links[0] == base + "/lista/Jogo%20A.nsp" && links[1] == base + "/range/b.xci");
    assert(!sfm::games::fetchListing(base + "/vazia/", links, error) && error.find("Nenhum jogo") != std::string::npos);
    assert(!sfm::games::fetchListing(base + "/missing", links, error) && error.find("404") != std::string::npos);
    puts("ok");
}
