# Aviso de senha antes do download — estado

Existe uma prova isolada de bancada (dez/2026) que detecta proteção por
senha em RAR5 a partir de um prefixo de até 8 KiB obtido com HTTP Range
(206 verificável), sem baixar o arquivo inteiro. Ela **não está integrada**
ao aplicativo: faltam confirmar coerência de versão/ETag entre metadados e
prefixo, cobrir ZIP (diretório central completo), testar cancelamento e
status de autorização e conectar à tela de confirmação de download.

Enquanto isso, a proteção é detectada ao abrir o arquivo já no microSD
(ZIP: itens protegidos ignorados com aviso; RAR: pede a senha). Sem
indicação verificável, o estado correto a exibir é "proteção não
verificada", nunca "sem senha".
