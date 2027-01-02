#pragma once
#include <string>
#include <utility>
#include <vector>
namespace sfm::ui::help {
// Confirmação destrutiva: duas opções com Cancelar primeiro (foco forçado em
// Cancelar). Diálogos de escolha com 3+ opções e Cancelar primeiro (extrair
// ZIP/RAR, compactar) respeitam o foco pedido pelo chamador.
inline bool confirmation(const std::vector<std::string> &options) {
    if (options.empty())
        return false;
    if (options.front() == "Continuar no aplicativo" ||
        options.front() == "Preservar e voltar" || options.front() == "Manter atual")
        return true;
    return options.size() == 2 && options.front() == "Cancelar";
}
// Texto padrão quando não há descrição própria. As janelas (0.17) não mostram
// a caixa para ele: fica menor e mais limpa, sem um aviso que não ajuda.
inline const std::string &genericDescription() {
    static const std::string text = "Mostra as opções desta função. Leia a próxima tela; ações que alteram ou excluem "
                                    "dados continuam exigindo os avisos previstos.";
    return text;
}
inline std::string description(const std::string &title, const std::string &option) {
    {
        const std::string plain = !option.empty() && option[0] == '\x01' ? option.substr(1) : option;
        if (plain.rfind("Colar aqui:", 0) == 0 || plain.rfind("Paste here:", 0) == 0 || plain.rfind("Pegar aquí:", 0) == 0)
            return "Copia ou move para esta pasta o que foi guardado com X > Copiar ou X > Mover. Nada é sobrescrito.";
    }
    if (title == "Tarefas pendentes")
        return "Confira origem, destino e estado desta tarefa local. Voltar não executa a fila.";
    if (title == "Instalar homebrew para o Sphaira" || option == "Instalar para o Sphaira")
        return "Instala este homebrew (.nro) para aparecer no Sphaira. Não instala jogos.";
    if (title == "Índice do microSD" && option == "Pausar")
        return "Pausa a indexação de tamanhos do microSD. Retome quando quiser pelo mesmo menu.";
    if (option == "Voltar este painel ao cartão SD" || option == "Voltar ao cartão SD")
        return "Sai do Google Drive e volta para a pasta do cartão SD. Nada é apagado.";
    if (option == "Ver o que ocupa espaço")
        return "Mostra os maiores itens desta pasta do microSD, sem excluir nada.";
    if (option == "Estado do índice: pausar / retomar")
        return "Mostra o andamento da indexação de tamanhos e permite pausar, retomar ou reconferir.";
    if (option == "Reconferir todo o microSD")
        return "Recomeça a conferência de tamanhos de todo o cartão. Não altera arquivos.";
    if (option == "Limpar a busca")
        return "Remove somente o filtro e volta a mostrar a lista completa.";
    if (option == "Limpar todas as marcações")
        return "Retira todas as marcas do painel ativo. Não altera arquivos.";
    if (title == "Maiores itens")
        return "Toque para ir até este item. A porcentagem é a parte dele no total da pasta.";
    if (title == "Download do Google Drive" && option == "Cancelar tarefa")
        return "Cancela somente esta tarefa do Drive. O parcial e seus arquivos pessoais são preservados; "
               "não cancela outras transferências.";
    using Pair = std::pair<const char *, const char *>;
    static const std::vector<Pair> entries = {
        {"Atualizar lista e tamanhos", "Descarta os tamanhos guardados e recalcula; use após mudanças por outro app. Não exclui arquivos."},
        {"Propriedades da pasta atual", "Conta bytes, arquivos e subpastas com o mesmo índice da ordenação."},
        {"Ordenar e buscar", "Abre diretamente os critérios e a busca; tamanhos locais são recursivos."},
        {"Verificar erro de armazenamento",
         "Mostra a falha de leitura da conta no SD. Preserva a autorização e não inicia um novo login."},
        {"Confirmar", "Confirma a ação descrita nesta tela. Confira o aviso antes de prosseguir; Cancelar "
                      "mantém o estado atual."},
        {"Abrir o Google Drive",
         "Abre a nuvem na lista. Pode pedir conexão. Volte ao cartão pelo mesmo menu ou com R3."},
        {"Abrir",
         "Abre o item ou programa indicado. Leia o aviso sobre encerrar o aplicativo antes de confirmar."},
        {"Adicionar movimentação",
         "Prepara movimento local entre os painéis. A origem só será retirada ao executar a tarefa."},
        {"Atualizar as listas", "Relê as pastas dos painéis e limpa marcações. Não exclui arquivos."},
        {"Autorizar outra conta",
         "Inicia a autorização de outra conta após confirmação. Uma falha preserva a autorização anterior."},
        {"Buscar por nome", "Filtra os itens pelo nome escolhido. Não apaga o que fica oculto pelo filtro."},
        {"Caminho do painel", "Mostra o caminho completo do painel ativo, sem alterar a pasta."},
        {"Conferir cópias no SD",
         "Busca NROs conhecidos por leitura. Não exclui automaticamente as cópias encontradas."},
        {"Detalhes de tamanhos",
         "Mostra a fonte e os valores de tamanho somente por leitura, sem alterar arquivos."},
        {"Conectar",
         "Só pasta do app + arquivos liberados. Autorize pelo celular com o código "
         "exibido no Switch; o resto do Drive "
         "não aparece aqui."},
        {"Liberar novos arquivos",
         "No celular, escolha na tela oficial do Google os arquivos que quer liberar. "
         "Só os escolhidos aparecem no Switch para baixar; nada é criado nem apagado."},
        {"Remover da lista de liberados",
         "Tira o arquivo só da lista deste aplicativo. Ele continua no seu Drive, "
         "sem apagar e sem revogar nada no Google."},
        {"Entrar com Google",
         "Autorize pelo celular com o código exibido e libere arquivos "
         "na tela oficial do Google. Senha só no Google."},
        {"Espaço total", "Mostra capacidade e espaço disponível informados pelo microSD, sem alterar dados."},
        {"Inverter a ordem", "Alterna crescente e decrescente. Não muda nomes nem conteúdo dos arquivos."},
        {"Inverter marcação", "Inverte a seleção visível sem alterar os arquivos."},
        {"Marcar somente arquivos",
         "Seleciona os arquivos visíveis e deixa as pastas desmarcadas. Nenhuma operação é executada."},
        {"Marcar somente pastas",
         "Seleciona as pastas visíveis e deixa os arquivos desmarcados. Nenhuma operação é executada."},
        {"Marcar todos", "Seleciona todos os itens visíveis, sem copiá-los ou apagá-los."},
        {"Na pasta do outro painel",
         "Usa a pasta local do painel ao lado como destino. Confira esse caminho antes de extrair."},
        {"Na pasta do painel ativo",
         "Usa a pasta local do painel ativo como destino. Confira os avisos de arquivos existentes."},
        {"Nova pasta",
         "Cria uma pasta no painel ativo com o nome escolhido. Não substitui um item existente."},
        {"Ordenar por data", "Organiza a lista pelas datas disponíveis; não modifica os arquivos."},
        {"Ordenar por nome", "Organiza a lista pelo nome, sem renomear arquivos."},
        {"Ordenar por tamanho", "Organiza os tamanhos conhecidos sem alterar arquivos. Itens sem tamanho "
                                "confiável permanecem identificados como desconhecidos."},
        {"Ordenar por tipo", "Agrupa itens pela extensão, sem converter seu formato."},
        {"Rápida", "Cria ZIP com compressão rápida. Os arquivos originais são preservados."},
        {"Sem compressão",
         "Reúne os arquivos em ZIP sem reduzir seu conteúdo. Pode ocupar mais espaço no destino."},
        {"Cancelar", "Volta sem confirmar esta ação. Seus arquivos e configurações permanecem como estavam."},
        {"Seguir mesmo assim",
         "Continua a operação com o arquivo maior que 4 GiB. Seguro em exFAT; em FAT32 pode falhar ou corromper."},
        {"[ ] Não mostrar este aviso novamente",
         "Marca para não mostrar o aviso de arquivo maior que 4 GiB nas próximas vezes. Para ver o aviso de novo: + Menu › Configurações › Sistema."},
        {"[x] Não mostrar este aviso novamente",
         "Desmarca: o aviso de arquivo maior que 4 GiB volta a aparecer nas próximas vezes."},
        {"Aviso de arquivo maior que 4 GiB: ativado",
         "Toque para desativar o aviso. O registro no log continua sempre."},
        {"Aviso de arquivo maior que 4 GiB: desativado",
         "Toque para reativar o aviso de arquivo maior que 4 GiB."},
        {"Continuar no aplicativo",
         "Mantém o aplicativo aberto. Nenhuma operação é cancelada por esta escolha."},
        {"Fila de cópias e movimentos", "Veja, execute ou limpe as cópias e movimentos guardados na fila (montada com as duas listas ligadas)."},
        {"Downloads do Google Drive", "Acompanhe, retome ou cancele os downloads do Google Drive."},
        {"Favoritos e histórico", "Abra pastas favoritas e as últimas pastas visitadas."},
        {"Configurações", "Tema, idioma, tela de abertura, tour e as opções do sistema."},
        {"Sobre", "Mostra autoria, versão, canal, repositório e apoio voluntário. Não altera configurações."},
        {"Sair", "Pede confirmação antes de encerrar serviços. A fila local não é salva; downloads "
                 "recuperáveis são preservados."},
        {"Google Drive",
         "Acesse arquivos na nuvem e gerencie sua conta. Exige internet; a integração é experimental."},
        {"Servidor FTP", "Compartilha arquivos do microSD na rede Wi-Fi. Confira o endereço e use somente "
                         "uma rede confiável."},
        {"Downloads do Google Drive", "Veja somente downloads recuperáveis do Drive: continuar, cancelar ou "
                                      "examinar registros. Não reúne FTP ou uploads."},
        {"Fila local", "Prepara cópias e movimentos entre os painéis do microSD. É separada do Drive e não "
                       "persiste ao sair."},
        {"Verificar atualizações",
         "Consulta o canal escolhido pela internet. Apenas verifica: não instala nem muda de canal."},
        {"Canal de atualização",
         "Escolha ESTÁVEL ou EXPERIMENTAL. A escolha é salva; não instala nenhuma versão."},
        {"Histórico e novidades",
         "Leia as notas da versão encontrada na última consulta. Não altera arquivos."},
        {"Verificação automática",
         "Ativa ou desativa a consulta ao abrir. Nenhuma atualização será instalada automaticamente."},
        {"Gerenciar download", "Baixe um pacote verificado e escolha quando instalar ou recuperar. Toda "
                               "instalação pede confirmação."},
        {"Informações técnicas",
         "Mostra rede, conexão e detalhes para diagnóstico. Nenhuma configuração é alterada."},
        {"Detalhes técnicos", "Mostra os códigos e caminhos completos desta operação para diagnóstico."},
        {"Verificar migração", "Confere a organização dos dados e tenta concluir uma migração pendente. "
                               "Originais e backups são preservados."},
        {"Migração e logs",
         "Consulte a sessão e a organização dos dados. Erros técnicos ficam disponíveis nos detalhes."},
        {"Baixar", "Baixa os arquivos da versão escolhida e confere integridade. O aplicativo instalado "
                   "ainda não é substituído."},
        {"Instalar download verificado", "Pede confirmação para encerrar o aplicativo e atualizar principal e "
                     "auxiliar com backup verificável."},
        {"Instalar jogo", "Instala o jogo no Switch. Ele pergunta antes de começar."},
        {"Instalar agora", "Instala agora. O aplicativo pergunta antes de começar."},
        {"Recuperar",
         "Pede confirmação para restaurar o par de executáveis anterior usando uma transação verificada."},
        {"Cancelar tarefa",
         "Solicita cancelamento da tarefa do atualizador. A versão instalada é preservada."},
        {"ESTÁVEL", "Busca versões homologadas. É o canal padrão; esta escolha não instala atualizações."},
        {"EXPERIMENTAL",
         "Busca versões de teste, que podem conter falhas. Só é ativado por sua escolha explícita."},
        {"Manter atual", "Mantém o canal configurado e volta sem mudar a preferência."},
        {"Limpar favoritos",
         "Apaga somente a lista de referências, após confirmação. Nunca exclui arquivos ou pastas reais."},
        {"Limpar fila", "Descarta apenas as tarefas pendentes, após confirmação. Não apaga os arquivos de "
                        "origem ou destino."},
        {"Limpar",
         "Confirme somente se deseja limpar a lista indicada. Os arquivos reais não serão apagados."},
        {"Ver favoritos", "Escolha uma pasta favorita para visitar ou remover da lista. Não move a pasta."},
        {"Adicionar esta pasta",
         "Salva uma referência à pasta local atual nos favoritos. Não copia nem move arquivos."},
        {"Remover dos favoritos",
         "Remove somente a referência escolhida da lista. A pasta e seu conteúdo são preservados."},
        {"Pastas recentes", "Abra uma pasta visitada nesta instalação ou limpe as referências do histórico."},
        {"Ir para a pasta", "Abre esta pasta no painel ativo. Os arquivos não são alterados."},
        {"Copiar", "Guarda a seleção para copiar. Abra a pasta de destino e escolha X > Colar aqui. Com duas "
                   "listas, copia direto para o outro lado. A origem é preservada."},
        {"Mover", "Guarda a seleção para mover. Abra a pasta de destino e escolha X > Colar aqui. Com duas "
                  "listas, move direto para o outro lado. A origem sai depois da cópia."},
        {"Desistir de copiar ou mover", "Esquece o que estava guardado para colar. Nenhum arquivo é alterado."},
        {"Excluir", "Apaga a seleção somente após confirmação. No microSD pode ser irreversível; no Drive "
                    "usa a lixeira."},
        {"Apagar", "Apaga os itens indicados após sua confirmação. Leia o aviso: arquivos no microSD podem "
                   "não ser recuperáveis."},
        {"Renomear",
         "Muda somente o nome do item selecionado. Um nome já existente não é substituído automaticamente."},
        {"Compactar", "Reúne os arquivos selecionados em um ZIP local. Os originais são preservados."},
        {"Extrair",
         "Abre o ZIP e grava seu conteúdo na pasta escolhida. Confira destino e eventuais conflitos."},
        {"Informações", "Mostra detalhes do item ou da operação, sem modificar seus dados."},
        {"Propriedades",
         "Mostra tamanho e dados da seleção. O cálculo de pastas pode demorar e pode ser cancelado."},
        {"Espaço ocupado",
         "Analisa arquivos e pastas locais para mostrar os maiores itens. Não exclui nada."},
        {"Selecionar tudo",
         "Marca todos os itens visíveis do painel ativo. Ainda não copia, move nem apaga nada."},
        {"Desmarcar tudo", "Retira as marcas da seleção. Não altera arquivos."},
        {"Opções de seleção",
         "Escolha grupos ou padrões de nomes. A seleção prepara ações, mas não altera arquivos por si só."},
        {"Ordenar e buscar",
         "Escolha ordem e busca por nome para o painel ativo. Não altera o conteúdo dos arquivos."},
        {"Meus arquivos: uma tela", "Troca para duas listas lado a lado (L/R muda de lado). Copiar e mover passam a ir direto para o outro lado."},
        {"Meus arquivos: duas listas lado a lado", "Troca para uma pasta por vez, com X > Copiar e X > Colar aqui."},
        {"Favoritos e histórico",
         "Gerencie referências de pastas favoritas e recentes. Não são cópias dos arquivos."},

        {"Reconectar", "Tenta usar a autorização já salva. Erros transitórios não apagam sua conta."},
        {"Manter conectado",
         "Altera a preferência de reconexão do Drive ao abrir. A autorização existente é preservada."},
        {"Desconectar", "Encerra a sessão do Drive e bloqueia reconexão automática. Arquivos e autorização "
                        "local são preservados."},
        {"Trocar de conta",
         "Pede confirmação para autorizar outra conta. Cancelar ou falhar mantém a anterior."},
        {"Esquecer", "Remove a autorização ativa identificada após confirmação. Não apaga arquivos no Drive; "
                     "originais da migração permanecem inativos."},
        {"Iniciar servidor", "Pede autorização para abrir o FTP na porta 2121. Outros aparelhos da rede "
                             "poderão acessar arquivos permitidos."},
        {"Iniciar FTP", "Abre FTP sem senha na rede local após sua confirmação. Dados privados e instalação "
                        "ativa são protegidos."},
        {"Parar servidor", "Encerra o FTP; clientes ativos podem perder a conexão. Confirme antes de "
                           "interromper transferências."},
        {"Parar FTP",
         "Encerra o FTP e suas conexões. Downloads do Drive usam outro serviço e não são apagados."},
        {"Diagnóstico", "Mostra o estado técnico do serviço e códigos de erro. Não altera arquivos."},
        {"Continuar",
         "Prossegue com a operação indicada. Leia origem, destino e consequências antes de confirmar."},
        {"Pausar",
         "Pausa um download do Drive quando o gerenciador oferece esse controle. O parcial é preservado."},
        {"Reiniciar",
         "Recomeça o download com segurança, preservando o parcial anterior e arquivos existentes."},
        {"Preservar e voltar",
         "Não reinicia a transferência. Guarda o parcial existente e volta à tela anterior."},
        {"Executar",
         "Inicia as tarefas locais na ordem mostrada. Confira origem e destino antes de executar."},
        {"Ver tarefas",
         "Mostra origem, destino, direção e tipo das tarefas locais. A fila permanece separada da rede."},
        {"Adicionar cópia", "Prepara uma cópia local para executar depois. Não altera os arquivos agora."},
        {"Voltar", "Retorna apenas ao nível anterior, mantendo o aplicativo aberto."},
        {"Caminho do NRO em execução", "Mostra o caminho real informado pelo carregador para este NRO."},
        {"Versão e diagnósticos", "Veja a versão incorporada, o caminho do NRO e os diagnósticos desta sessão."},
        {"Atualizações",
         "Verifique versões disponíveis e configure consultas. Instalação sempre depende de confirmação."},
        {"Atualizações e DLCs", "Procura atualizações e DLCs dos seus jogos nesta pasta do cartão."},
        {"Tema: ", "Escolha as cores do aplicativo. A prévia aparece na hora; A salva e confirma."},
        {"Idioma: ", "Português, inglês ou espanhol. Automático segue o idioma do console."},
        {"Começar pela tela Início", "Abre o aplicativo na tela Início, com os botões grandes, em vez de Meus arquivos."},
        {"Luz do botão Home nas telas de espera", "Com a opção ligada, o anel do botão Home pulsa em toda tela de espera. "
                                                  "Desligada, pulsa só ao sair pelo botão Sair da tela Início."},
        {"Ver de novo o tour", "Mostra outra vez os quatro cartões de boas-vindas."},
        {"Sistema, atualizações e diagnósticos", "Atualizações, versão, migração, logs e avisos de instalação."},
    };
    const Pair *best = nullptr;
    for (const auto &entry : entries)
        if (option.rfind(entry.first, 0) == 0 &&
            (!best || std::string(entry.first).size() > std::string(best->first).size()))
            best = &entry;
    if (best)
        return best->second;
    if (title == "Favoritos" || title == "Pastas recentes")
        return "Escolha esta referência para abrir a pasta ou ver as ações disponíveis. Os arquivos são "
               "preservados.";
    if (title == "Downloads do Drive" || title == "Downloads do Google Drive")
        return "Abra os detalhes deste download do Drive. O progresso salvo será conferido antes de "
               "continuar.";
    if (title == "Cópias do aplicativo")
        return "Examina esta cópia por leitura e mostra versão, build e hash. Nenhum NRO é excluído.";
    if (title == "Ajuda e atalhos")
        return "Leia este capítulo do guia. B retorna à lista de assuntos; não modifica seus arquivos.";
    return genericDescription();
}
inline std::vector<std::pair<std::string, std::string>> chapters() {
    return {
        {"Primeiros passos: Início e Meus arquivos",
         "Aperte − a qualquer momento para ir à tela Início, com os botões grandes: Meus arquivos, Adicionar "
         "arquivos, Instalar jogos, Jogos instalados, Google Drive, Computador (FTP), Liberar espaço e "
         "Configurações.\nPara trazer arquivos, toque em Adicionar: do celular (aponte a câmera para o código "
         "da tela, no mesmo Wi-Fi), do Google Drive, por link ou pelo computador.\n"
         "Meus arquivos mostra uma pasta por vez, como no celular. A abre um item e B sobe uma pasta. Para "
         "copiar, escolha X > Copiar, abra a pasta de destino e escolha X > Colar aqui. Quem prefere duas "
         "listas lado a lado (L/R troca de lado) liga em Configurações.\nUse os "
         "direcionais ou qualquer analógico para percorrer a lista. O toque também abre pastas e opções.\n+ abre o menu principal. X abre ações da pasta e do item "
         "escolhido ou dos itens marcados. − abre a tela Início. Nenhuma dessas telas apaga arquivos sozinha."},
        {"Selecionar e organizar",
         "Y marca ou desmarca o item atual. Marque vários e use X para agir sobre o conjunto. ZL+Y abre "
         "Opções de seleção; ZL+X mostra propriedades.\nOrganização oferece busca por nome, ordem, "
         "atualização dos painéis e favoritos. Um filtro apenas esconde itens da lista; não os apaga. "
         "Atualizar painéis limpa as marcas.\nFavoritos e histórico guardam referências a pastas. Limpar "
         "essas listas nunca exclui as pastas reais."},
        {"Copiar, mover e excluir",
         "1. Marque os itens com Y (ou fique sobre um). 2. Escolha X > Copiar ou Mover. 3. Abra a pasta de "
         "destino e escolha X > Colar aqui. Com duas listas, abra o destino no outro lado antes do passo 2.\nCopiar preserva a origem. Mover retira a origem após a transferência "
         "local; movimento envolvendo Drive permanece bloqueado. Confira os caminhos mostrados.\nExcluir "
         "pede confirmação com Cancelar selecionado. No microSD a exclusão pode ser irreversível; no Drive "
         "os itens vão à lixeira. B solicita cancelamento somente nas operações que oferecem esse controle."},
        {"ZIP e RAR: compactar e extrair",
         "Para compactar, selecione arquivos locais e escolha X > Compactar em ZIP. Os originais são "
         "preservados. ZIP não opera diretamente em arquivos do Drive.\nPara extrair, abra um ZIP com A ou "
         "use Extrair ZIP no menu X. Escolha a pasta local de destino. Confira os avisos de nomes "
         "existentes. O progresso mostra bytes, porcentagem e tempo restante.\nRAR abre com A e aceita "
         "senha (ASCII) quando o arquivo pede. ZIP com senha é detectado e os itens protegidos são "
         "ignorados com aviso; 7z não é suportado.\nUm homebrew (.nro) aberto com A pode ser aberto na "
         "hora ou instalado para aparecer no Sphaira."},
        {"FTP pelo Wi-Fi",
         "Aperte − e toque em Computador (FTP). Após autorizar, copie o endereço "
         "exibido para o cliente FTP do Android ou computador. Porta: 2121.\nO cliente FTP escolhe a pasta "
         "remota; ela não acompanha o painel do aplicativo. Confira origem, destino e arquivos no "
         "cliente.\nUse uma rede confiável: o servidor não tem senha. Configurações privadas e os NROs "
         "ativos são protegidos. Para instalar um pacote pelo leitor de SD, feche o app e desligue o console "
         "antes de retirar o cartão. Parar FTP pode interromper clientes."},
        {"Google Drive e downloads",
         "Aperte − e toque em Google Drive para conectar ou reconectar sua conta. Para trazer arquivos do Drive, use Adicionar › Do meu Google Drive. Manter conectado "
         "controla a reconexão ao abrir. Desconectar preserva a autorização; trocar de conta pede "
         "confirmação.\nSD para Drive é upload; Drive para SD é download. Use Copiar com uma pasta de cada "
         "origem nos dois painéis. Documentos nativos do Google não são baixados por este fluxo.\nDownloads "
         "do Google Drive mostra somente tarefas desse serviço. Durante download: X pausa/continua e B "
         "cancela. Parciais recuperáveis são preservados. FTP e uploads não fazem parte dessa lista. Não há "
         "promessa de retomada de upload."},
        {"Fila local",
         "A fila prepara somente cópias e movimentos entre pastas do microSD. Adicionar uma tarefa não "
         "altera arquivos; Executar inicia a transferência.\nConfira origem, destino e tipo em Tarefas "
         "pendentes. Limpar fila descarta tarefas sem apagar arquivos. A fila fica apenas na memória e não é "
         "salva ao sair.\nFTP funciona como servidor e os downloads do Drive têm recuperação própria. Essas "
         "três estruturas não são uma fila unificada."},
        {"Botões e toque",
         "A: abrir/confirmar. B: voltar um nível; na lista de arquivos, subir uma pasta. Y: marcar. X: ações da pasta, mesmo vazia; ações "
         "contextuais. L/R: alternar lista, quando as duas listas estão ligadas em Configurações.\n+: menu principal. −: tela Início (Sair no rodapé). ZL+Y: "
         "opções de seleção. ZL+X: propriedades. ZL/ZR: páginas de lista.\nNos menus, direcionais ou qualquer "
         "analógico escolhem opções; esquerda/direita ou ZL/ZR mudam páginas quando houver. O rodapé oferece "
         "toque. Durante operações, siga somente os controles indicados na tela; sair sempre pede "
         "confirmação."},
        {"Atualizações, logs e migração",
         "+ Menu › Configurações › Sistema › Atualizações abre as ações de consulta, canal, novidades e configuração automática. "
         "ESTÁVEL é o padrão; EXPERIMENTAL exige sua escolha. Nada é instalado automaticamente.\nUm "
         "resultado anterior guardado não significa que uma nova consulta deu certo. Offline ou falha são "
         "informados separadamente. Instalar exige confirmação e valida os dois NROs com backup.\n+ Menu › "
         "Configurações › Sistema › Migração e logs mostra a sessão, versão, build e horários. Migração guarda "
         "originais e backups. As fases sem total conhecido usam indicador indeterminado, sem porcentagem "
         "inventada."}};
}
} // namespace sfm::ui::help
