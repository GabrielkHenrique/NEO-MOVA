# Manifesto — 15/11/2026

Execução local em America/Sao_Paulo. Trabalho assistido por Codex; não atribui contribuições a integrantes. Diretório sem Git; `hashes.json` identifica fontes e artefatos em SHA-256. `antes.json` registra os arquivos existentes antes das alterações. Nenhuma escrita foi realizada no projeto MOVA original.

## Software testado

- Versão de aplicação `neo-mova-1`, fontes em `firmware/neo_mova/` e `cliente/`.
- Arduino CLI 1.5.1; core esp32:esp32 3.3.12; perfil esp32:esp32:esp32.
- GCC nativo 16.2.1, Node v26.12.0, Python 3.14.8, Chromium 155.0.8059.84; Playwright instalado temporariamente fora do projeto.
- `bash scripts/testar.sh`: 20 testes JS; 11 grupos C++ com sanitizadores; quadro inicial comparado byte a byte.
- `bash scripts/compilar.sh --output-dir /tmp/neo-mova-build`: build aprovado, 957.544 bytes de programa e 76.920 bytes globais. Saída final em `compilacao.log`.
- `NEO_PLAYWRIGHT=/tmp/neo-mova-browser/node_modules/playwright node tests/navegador.cjs`: aprovado, inclusive página embarcada autocontida. Saída em `navegador.log`.

`build/neo_mova.ino.bin` é a imagem da aplicação; bootloader e partições também foram guardados. Não é backup da placa nem prova de upload. O tamanho físico do `.bin` (957.696 bytes) inclui estrutura/alinhamento, portanto difere do uso de programa reportado pelo compilador. Não usar endereços de gravação adivinhados: recompilar e usar configuração de upload da placa confirmada.

## Evidências visuais

- `previa-desktop.png`: prévia local no Chromium, 1280 × 1000, captura da página completa.
- `previa-mobile.png`: mesma prévia em viewport 390 × 844; não telefone físico.
- `cliente-desktop-fixture.png`, `cliente-mobile-fixture.png`: cliente recebendo respostas fictícias; faixa visível identifica o teste.
- `cliente-desconectado-fixture.png`: falha HTTP fictícia; estado desconhecido e quadro antigo sinalizados.

As cinco capturas foram produzidas por navegador real. Os dados de jogo não foram recebidos de hardware. Teste de interface não certifica acessibilidade ou desempenho da placa.

## Descoberta física, sem gravação

- `ambiente.log`: versões, board list e dispositivos USB.
- `chip-id.log`: ESP32-D0WD-V3 rev. 3.1 em ttyUSB0; primeiro alerta de cristal preservado.
- `flash-id.log`: segunda consulta sem stub, 40 MHz, flash de 4 MB e alimentação de flash 3,3 V reportada.
- Nenhum `write-flash`, `erase-flash` ou `arduino-cli upload` foi executado. Identificação pode reiniciar placa via RTS; não valida a aplicação.
- Modelo comercial e montagem precisam de confirmação do usuário: TRIG13, ECHO26 adaptado a 3,3 V, GND comum, LED2 e polaridade. Pergunta enviada durante o trabalho; nenhuma confirmação recebida até fechar este manifesto.

## Limites e próximos casos

B01–B14: **NÃO EXECUTADOS NA PLACA**. Há testes de software complementares a B05/B09/B12/B13/B14, mas não substituir seus resultados físicos por esses testes. Wi-Fi, leitura real, LED, cliente lento, vários clientes, estabilidade, latência e métricas aguardam bancada. O HTTP é sequencial na própria tarefa; medir atraso de comandos durante envio lento.

`compilacao-tentativa-1.log` registra falha corrigida de tipo em HTTP_ANY. Os testes iniciais de navegador também exigiram correções no servidor de teste (404 antes de enviar cabeçalhos) e no seletor do botão da prévia (nome com símbolo/maiúsculas); o log final corresponde ao teste aprovado. A inspeção móvel levou à inclusão de um espaço após `<br>` na prévia. Arquivos JS/CSS e testes antigos e todo o arquivo do barco mantiveram hashes originais.

Não há evidência de sensor, LED ou HTTP do NEO MOVA funcionando fisicamente, nem aprovação de tema, commits da equipe ou nota presumida.
