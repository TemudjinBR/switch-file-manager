# Teste do RAR em várias partes

`fixtures/m5.part01.rar` a `m5.part08.rar`: RAR5 dividido em 8 partes, cópia
de `test_read_format_rar5_multiarchive.part0N.rar.uu` do conjunto de testes do
libarchive (licença BSD de 2 cláusulas, © libarchive authors), decodificado do
formato uuencode e renomeado. Usado só nos testes, não entra no aplicativo.

`rar_multipart_check.py` compila `multipart_main.cpp` com `src/archives/` e a
UnRAR oficial (`SFM_UNRAR_HOST_DIR` aponta para o código da UnRAR já compilado
com `make lib`). Confere: leitura do índice pela primeira parte, extração
completa, recusa ao abrir pela terceira parte e aviso de parte faltando (a
pasta temporária fica sem a quinta parte).
