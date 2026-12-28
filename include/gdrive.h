// Módulo de rede + Google Drive (HTTPS pelo serviço SSL nativo do Switch)
#pragma once
#include <stdint.h>
#include <string>
#include <vector>
#include <functional>
#include "cloud/download_manager.h"

namespace gd {

struct Item {
    std::string id, name, mime;
    uint64_t size = 0;
    bool dir = false;
    bool gdoc = false;  // arquivo nativo do Google (Docs, Planilhas...) - não baixável
    int64_t modified = 0; // RFC3339 convertido para UTC; 0 quando indisponível
};

// Recebe os bytes enviados/recebidos. Retorne false para cancelar.
struct Progress {
    virtual bool tick(uint64_t bytes) = 0;
    virtual downloads::Action action() { return downloads::Action::Continue; }
    virtual void transfer(const downloads::Status&) {}
    virtual ~Progress() {}
    virtual bool restart(const std::string&) { return true; }
};

bool netInit();
void netExit();
// Executado na thread chamadora entre operacoes de E/S; nao chamar outra API Drive no callback.
void setNetworkPump(std::function<bool()> pump);
std::string networkDiagnostics();
std::string lastError();
enum class ErrorSource { None, Storage, Google, Network, Protocol, Other };
ErrorSource lastErrorSource();
enum class ConnectionState { Connected, Disconnected, AuthorizationRequired, InvalidAuthorization, NetworkError, StorageError };
ConnectionState connectionState();
std::string connectionLabel();
std::string accountName();
struct SessionStatus {
    bool connected = false, saved = false, automatic = false;
    ConnectionState state = ConnectionState::AuthorizationRequired;
    bool readable = false;
};
// Estado compartilhado por todos os acessos da UI; não renova nem inicia OAuth.
SessionStatus sessionStatus();

// ---- login
bool isLoggedIn();
bool hasCredentials();
bool validateSavedSession(); // revalidação serializada, sem novo OAuth
bool loadSavedLogin();   // tenta usar o login salvo (renova o token)
bool reconnectSavedLogin();
bool keepConnected();
bool setKeepConnected(bool keep);
bool autoLoginAvailable();
bool forgetAccount(); // somente após confirmação explícita na UI; não revoga no Google
bool logout();           // bloqueia login automático, preservando token/credencial

// ---- acesso simplificado (drive.file, credencial do projeto embutida, código de dispositivo)
// true quando a build traz a credencial embutida do projeto.
bool simpleModeAvailable();
// Sempre "simple": o acesso completo foi removido.
std::string accountMode();
// true se uma sessão antiga do acesso completo foi invalidada na abertura
// (pedir novo login simplificado; nenhum arquivo foi apagado).
bool legacyFullSessionInvalidated();
struct DeviceLoginInfo {
    std::string userCode;        // código curto para digitar no celular
    std::string verificationUrl; // endereço para abrir no celular
    int expiresIn = 0;           // segundos até o código expirar
    int interval = 5;            // segundos mínimos entre consultas
};
// Inicia o login simples; false com lastError() acionável (ex.: credencial embutida vazia).
bool deviceLoginStart(DeviceLoginInfo& info);
// 0 = aguardando confirmação, 1 = login concluído, -1 = erro final (lastError()).
// Respeita internamente o intervalo pedido pelo Google; pode ser chamado a cada frame.
int deviceLoginPoll();
void deviceLoginStop();
// Referência da raiz do painel: pasta do app (vazia até ensureAppFolder).
std::string driveRootReference();
// Garante (localiza ou cria) a pasta "Switch File Manager" e devolve seu id.
bool ensureAppFolder(std::string& folderId);

// ---- Google Picker (acesso simplificado): conceder arquivos pré-existentes
// true quando a build traz a credencial Desktop do projeto para o Picker.
bool pickerAvailable();
// Arquivos concedidos pelo Picker, restaurados do cartão (só metadados).
std::vector<Item> pickedItems();
// Remove um arquivo só da lista local; não apaga nem revoga no Drive.
bool removePickedItem(const std::string& id);
struct PickerResult {
    int added = 0;    // arquivos novos concedidos nesta rodada
    int skipped = 0;  // ids inválidos/inacessíveis ignorados
};
// Servidor local do Picker (mesma porta do login): a página abre a tela
// oficial do Google para escolher arquivos; o retorno colado traz
// picked_file_ids + code + state. Sem JSON e sem criar projeto.
bool pickerServerStart(std::string& urlForUser);
// 0 = aguardando, 1 = arquivos concedidos, -1 = erro (servidor continua),
// -2 = cancelado na tela do Google (sessão preservada).
int pickerServerPoll(PickerResult& result);
void pickerServerStop();

// ---- Drive
bool resolveFolderIdentity(const std::string& reference, Item& out);
bool listFolder(const std::string& folderId, std::vector<Item>& out);
bool downloadFile(const Item& it, const std::string& dstPath, Progress* pr);
// Lê o intervalo [first, last] de um arquivo (instalação de jogos direto do
// Drive). total = tamanho do arquivo. O sink devolve false para interromper.
bool readMediaRange(const Item& it, uint64_t total, uint64_t first, uint64_t last,
                    const std::function<bool(const uint8_t*, size_t)>& sink);
bool pendingDownloads(std::vector<downloads::Job> &jobs, unsigned &invalid,
                      std::vector<downloads::Issue> *issues = nullptr);
bool resumeDownload(const downloads::Job& job, Progress* progress);
bool cancelDownload(const downloads::Job& job);
bool uploadFile(const std::string& srcPath, const std::string& parentId, const std::string& name, Progress* pr);
bool createFolder(const std::string& parentId, const std::string& name, std::string& newId);
bool renameItem(const std::string& id, const std::string& newName);
bool trashItem(const std::string& id);

#ifdef HOST_TEST
extern int testPort;           // porta do servidor de teste
extern std::string testDir;    // pasta que substitui sdmc:/switch/switch-manager
extern int testLoginPort;
extern std::string testEmbeddedId, testEmbeddedSecret; // credencial embutida fictícia
extern std::string testPickerId, testPickerSecret;     // credencial Picker fictícia
#endif

}  // namespace gd
