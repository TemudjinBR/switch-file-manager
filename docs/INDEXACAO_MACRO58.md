# Índice local e menu X — Macro58

O tamanho recursivo é a soma em uint64_t dos arquivos descendentes, incluindo
subpastas. O mesmo scanner atende ordenação, propriedades e análise de espaço.
Pastas primeiro; dentro de cada grupo, bytes conhecidos em ordem crescente ou
decrescente, desconhecidos ao fim, empates determinísticos por nome/chave.

Cache exclusivamente RAM: até 128 caminhos (máximo 1024 bytes por caminho),
expiração de cinco segundos ao consultar. Não persiste credenciais ou índice no SD.
Sem scan no boot ou varredura remota Drive. Resultados são snapshots, não observação
contínua: DBI exige X > Atualizar lista e tamanhos. Não há detecção externa perfeita.
A navegação e operações locais invalidam conservadoramente o cache inteiro,
incluindo ancestrais. FTP ativo/download em andamento impede reutilização do cache
nas consultas. Identidade POSIX quando disponível e existência são reconferidas;
libnx pode não fornecer identidade útil. Remontagem sem identidade requer recálculo.

Scanner cooperativo: cede à interface a cada lote de até 32 entradas, cancelável
por B. Limites: 64 diretórios abertos/profundidade, 100000 itens e caminhos 1024.
Estados calculando/válido/incompleto/erro/cancelado; erro de stat/readdir/closedir,
symlink, limite e overflow não produzem total válido. Totais parciais nunca são
usados como tamanho conhecido. Uma chamada síncrona do driver pode atrasar um lote;
FPS/latência no Lite ainda dependem de homologação. Não é snapshot transacional de
um filesystem alterado em paralelo; totais são leituras de metadados, sem ler dados.

X abre mesmo sem foco ou em pasta vazia. Primeiro nível: Nova pasta (na pasta
atual), Ordenar e buscar, Propriedades da pasta atual, Analisar espaço desta pasta,
Atualizar lista e tamanhos, Selecionar tudo se houver itens. Com seleção explícita,
propriedades dos itens e comandos anteriores permanecem, com confirmações e guarda
de identidade/seleção antes de destruição. B retorna sem executar. Lista longa usa
a paginação existente. Drive informa limites e reutiliza criação autorizada de pastas;
abrir X não faz varredura remota nem solicita OAuth.

O teste6 segue reprovado no build Macro57 até nova homologação; teste19/FTP aprovado
pelo proprietário preservado. Novo kit só após autorização. README, ícone, updater,
OAuth e workflows preservados. Sem merge, Release, tags ou distribuição nesta missão.
