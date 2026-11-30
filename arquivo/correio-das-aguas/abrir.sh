#!/usr/bin/env bash
# Abre o protótipo direto do disco. Nenhum servidor ou ESP32 é necessário.
set -euo pipefail
PASTA_NEO_MOVA="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
exec xdg-open "$PASTA_NEO_MOVA/index.html"
