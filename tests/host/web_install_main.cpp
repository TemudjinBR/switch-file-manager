// Teste de host do envio pelo navegador: rede simulada (127.0.0.1), servidor
// real. Imprime o endereço; para quando o arquivo "parar" aparece na pasta.
#include "network/web_install.h"
#include "network/socket_runtime.h"

#include <arpa/inet.h>
#include <cstdio>
#include <string>
#include <sys/stat.h>

namespace sfm::net {
bool acquire(Client, std::string&) { return true; }
void release(Client) {}
bool localAddress(unsigned& address, std::string&) { address = inet_addr("127.0.0.1"); return true; }
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--queue") {
        std::vector<std::string> queue;
        const std::string magnet = "magnet:?xt=urn:btih:" + std::string(40, 'a');
        const std::string url = "https://example.org/file";
        if (!sfm::web::enqueueLinks(magnet + "\r\n" + url, queue) ||
            queue != std::vector<std::string>{magnet, url}) return 1;
        if (sfm::web::enqueueLinks(url + "\nmagnet:?bad", queue) || queue.size() != 2) return 2;
        queue.clear();
        if (sfm::web::enqueueLinks(magnet, queue, true) || !sfm::web::enqueueLinks(url, queue, true)) return 3;
        return 0;
    }
    if (argc < 2) {
        // Modo de nomes: lê linhas da entrada e imprime o nome aceito.
        char line[1024];
        while (std::fgets(line, sizeof line, stdin)) {
            std::string s(line);
            while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
            std::printf("[%s]\n", sfm::web::safeUploadName(sfm::web::percentDecode(s)).c_str());
        }
        return 0;
    }
    const std::string folder = argv[1];
    const bool anyFile = argc > 2 && std::string(argv[2]) == "arquivos"; // modo Adicionar arquivos
    bool printed = false;
    std::vector<std::string> received, links;
    std::string error;
    const bool ok = sfm::web::receiveGames(folder, [&](const sfm::web::ReceiveStatus& st) {
        if (!printed) { std::printf("ADDR %s\n", st.address.c_str()); std::fflush(stdout); printed = true; }
        struct stat s {};
        return stat((folder + "/parar").c_str(), &s) != 0;
    }, received, error, !anyFile, &links);
    std::printf("OK %d %s\n", ok, error.c_str());
    for (const auto& r : received) std::printf("GOT %s\n", r.c_str());
    for (const auto& l : links) std::printf("LINK %s\n", l.c_str());
    return 0;
}
