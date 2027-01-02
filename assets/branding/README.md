# Identidade visual oficial

A marca oficial é `assets/icon.jpg`, JPEG de 256×256 pixels, fornecido pelo proprietário. O README usa esse mesmo arquivo, sem reedição, com largura e altura iguais de 192 pixels. Não há uma segunda marca, banner substituto ou ícone gerado.

SHA-256 preservado:

```text
858ebcb92444859e77ba2485a9532bedda25254ddc00d3fca72517eb5ff38cca
```

A inspeção visual confirmou moldura luminosa vermelha/azul, fundo escuro, console com controles azul e vermelho, pasta amarela, símbolo associado ao Switch, nome completo e ícones inferiores. As cores e a composição interna não foram alteradas.

O Makefile continua incorporando `assets/icon.jpg` ao NRO. Nenhum recurso gráfico do executável deve ser trocado por material promocional. Usar proporções quadradas e texto alternativo na apresentação; o logotipo não é captura de tela nem comprovação das funcionalidades representadas por seus símbolos.

Não foram criados logotipo, banner ou capturas do aplicativo. Foram guardadas duas prévias reais da documentação renderizada em `docs/validacao/missao2/`, claramente separadas da galeria do aplicativo. A apresentação usa o próprio logotipo e elementos Markdown/HTML compatíveis com o GitHub. Capturas reais ficam em `docs/screenshots/`, com sua origem documentada.

## Ícones dos menus

`assets/icons/*.png` (256x256, fundo transparente) são os ícones da interface, gerados por IA (modelo de imagem do Gemini) especialmente para o aplicativo, em dois lotes com o mesmo estilo. Não contêm marcas nem texto e não substituem o logotipo oficial acima. Depois de trocar uma arte, rodar `python3 scripts/generate_menu_icons.py`.
