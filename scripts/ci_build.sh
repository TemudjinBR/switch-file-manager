#!/usr/bin/env bash
# Executado no contêiner devkitPro pelos workflows de validação.
set -euo pipefail
export DEVKITPRO=/opt/devkitpro DEVKITA64=/opt/devkitpro/devkitA64
export PATH="$PATH:$DEVKITA64/bin:$DEVKITPRO/tools/bin"
# Build oficial (homologacao/release): SFM_REQUIRE_FEATURES=1 faz faltar
# recurso anunciado (RAR, modo simples/Picker) falhar o build, em vez de
# publicar binario capado em silencio. Build local sem secrets segue livre.
if [ "${SFM_REQUIRE_FEATURES:-}" = "1" ]; then
  for var in SFM_DRIVE_CLIENT_ID SFM_DRIVE_CLIENT_SECRET SFM_DRIVE_PICKER_CLIENT_ID SFM_DRIVE_PICKER_CLIENT_SECRET; do
    if [ -z "${!var:-}" ]; then
      echo "ERRO: $var ausente; build oficial exige a credencial do modo simples/Picker" >&2
      exit 1
    fi
  done
fi
# RAR nativo: UnRAR 7.3.3 oficial (SHA-256 conferido pelo script de build).
# Sem rede ou sem a biblioteca, o build segue sem RAR (SFM_WITH_RAR desligado).
if curl -fsSL --retry 3 -o /tmp/unrarsrc-7.3.3.tar.gz https://www.rarlab.com/rar/unrarsrc-7.3.3.tar.gz; then
  if SFM_UNRAR_DIR="$(bash scripts/build_switch_unrar.sh /tmp/unrarsrc-7.3.3.tar.gz /tmp/sfm-unrar | sed -n 's/^SFM_UNRAR_DIR=//p')" && [ -n "$SFM_UNRAR_DIR" ]; then
    export SFM_UNRAR_DIR
    # A identidade do build inclui o resumo da libunrar; propagar o caminho
    # para os passos seguintes (pré-voo) recalcularem o mesmo esperado.
    if [ -n "${GITHUB_ENV:-}" ]; then
      echo "SFM_UNRAR_DIR=$SFM_UNRAR_DIR" >> "$GITHUB_ENV"
    fi
    echo "RAR nativo habilitado: $SFM_UNRAR_DIR"
  else
    if [ "${SFM_REQUIRE_FEATURES:-}" = "1" ]; then
      echo "ERRO: build da UnRAR falhou; build oficial exige RAR nativo" >&2
      exit 1
    fi
    echo "AVISO: build da UnRAR falhou; compilando sem RAR" >&2
  fi
else
  if [ "${SFM_REQUIRE_FEATURES:-}" = "1" ]; then
    echo "ERRO: download da UnRAR falhou; build oficial exige RAR nativo" >&2
    exit 1
  fi
  echo "AVISO: download da UnRAR falhou; compilando sem RAR" >&2
fi
make clean
make -j2
python3 scripts/validate_nro.py SwitchFileManager.nro
python3 scripts/validate_nro.py SfmUpdateHelper.nro --title 'Atualizador do Switch File Manager'
mkdir -p build/qa
python3 tests/run.py --nro SwitchFileManager.nro 2>&1 | tee build/qa/tests.log
# Artefato de homologacao e sempre regenerado do zero nesta execucao:
# nunca reaproveitar dist/kit de uma execucao anterior (workspace reusado
# ou reexecucao apos a retencao curta expirar), para nao entregar binario
# velho nem falhar por residuo. O kit recusa destino preexistente, entao
# a limpeza aqui e o que garante a regeneracao.
rm -rf dist build/qa/homologacao-privada
SFM_SOURCE_COMMIT="$(git rev-parse HEAD)" python3 scripts/package.py --channel "${SFM_CHANNEL:-experimental}"
cat dist/SwitchFileManager.nro.sha256 dist/SfmUpdateHelper.nro.sha256 dist/SwitchFileManager-v*.zip.sha256
python3 scripts/ci_report.py --log build/qa/tests.log --output build/qa/RELATORIO_SFM.txt
git diff --exit-code

# Preparação offline apenas; sem upload ou autorização de distribuição.
# O kit privado é só para homologação experimental; o pacote estável vai
# direto para a Release, autorizada pelo dono a cada versão.
if [ "${SFM_CHANNEL:-experimental}" = "experimental" ]; then
  python3 tools/qa/private_homologation.py prepare --dist dist --output build/qa/homologacao-privada
fi
git diff --exit-code
