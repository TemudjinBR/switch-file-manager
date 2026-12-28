# Índice persistente local — Macro59

`PersistentIndex` mantém metadados em `cache/index/metadata-v1.idx`, sob a árvore
privada organizada do aplicativo. Esquema 1, CRC32, limites de 50 mil registros,
16 MiB de arquivo, caminhos 1024 bytes e profundidade 64. Só metadados são lidos.
A pasta do próprio índice é excluída. Nenhuma credencial/conteúdo entra na base.

O boot carrega principal ou backup, valida formato/CRC/caminhos e marca todos os
registros pendentes. Reconcilia entradas por `lstat` e arquivos por `fstat` em
lotes de oito operações no loop UI. Após 250 ms de preparação, a navegação abre
e o trabalho continua no loop. Uma chamada síncrona do driver pode exceder esse
orçamento; não há garantia de tempo máximo de I/O. B pausa a preparação; o menu
X oferece estado, pausa, continuação e nova reconciliação. Não usa workers.

Datas positivas fornecidas pelo filesystem são datas próprias; zero/ausentes
ficam indisponíveis. A maior data dos descendentes é um campo separado e rotulado
como calculado. A conversão UTC do fsdev/libnx e apresentação local existentes
são preservadas. Conferência no código fsdev confirma timestamps de arquivos por
fstat quando `is_valid`; diretórios podem não fornecer data. Hardware pendente.

Navegação conserva o índice. Mutações invalidam subárvores dos painéis envolvidos
e ancestrais; subárvores são reconferidas, irmãos preservados e ancestrais
reagregados. Quando o caminho é a raiz ou FTP informa mudanças sem caminho,
a reconciliação é global. FTP ativo e callbacks de operações impedem o trabalho
de fundo. A thread FTP não acessa o índice. No retorno após 60 s, reconcilia de novo.

Persistência só após terminar os lotes, com debounce de três segundos, inclusive
entre tentativas falhas. Temporário, loop de escrita parcial, fsync/close, backup
validado antes da rotação e restauração em falha. Principal corrompido nunca
substitui backup válido. `.tmp` interrompido não é aceito como base verificada.
Não há checkpoint parcial em disco: pausa retoma na mesma execução; após reinício,
reconcilia desde a raiz usando a última base íntegra como histórico não verificado.

A base é um snapshot de metadados, não uma transação global do SD. Não há detecção
instantânea de alterações externas, nem prova por mtime de diretório. Todo boot
percorre metadados acessíveis; recalcular agregados sem ler conteúdos é conservador.
CRC não é autenticação. FAT32/exFAT, latência, energia e memória no Lite exigem teste.
Um erro/limite impede confirmação da varredura parcial e permite uso local seguro.
ETA não é exibida na descoberta por não haver denominador ou estimativa confiável.
