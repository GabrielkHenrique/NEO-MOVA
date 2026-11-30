#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
python3 scripts/gerar-pagina.py
python3 - <<'PY'
from pathlib import Path
import re
html = Path('pipo-entrega-gelada-final.html').read_text()
Path('/tmp/neo-mova-pipo-inline.js').write_text('\n'.join(re.findall(r'<script>(.*?)</script>', html, re.S)))
PY
node --check /tmp/neo-mova-pipo-inline.js
node --test tests/*.test.cjs
NEO_TEST_DIR=$(mktemp -d)
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -g tests/firmware.test.cpp -o "$NEO_TEST_DIR/firmware-test"
"$NEO_TEST_DIR/firmware-test" "$NEO_TEST_DIR/quadro.bin"
node - "$NEO_TEST_DIR/quadro.bin" <<'JS'
const fs=require('fs'),assert=require('assert/strict');
const {criarSimulador}=require('./simulador.js');const {criarVideo}=require('./cenario.js');
assert.deepEqual(fs.readFileSync(process.argv[2]),Buffer.from(criarVideo().gerarQuadro(criarSimulador().estado)));
console.log('Quadro C++ inicial idêntico byte a byte à referência JavaScript.');
JS
