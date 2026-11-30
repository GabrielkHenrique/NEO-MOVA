# Migração nativa do Pipo — 19/11/2026

## Firmware gravado

O novo firmware foi gravado por USB na placa `/dev/ttyUSB0`, identificada pelo esptool como ESP32-D0WD-V3 rev. 3.1, sem alterar a partição SPIFFS do áudio. A verificação de escrita terminou com hash do firmware validado e reset da placa. Build: Arduino-ESP32 3.3.12, FQBN `esp32:esp32:esp32`.

## Arquitetura e contrato verificados na placa

- `GET /`: terminal HTML servido pela placa, 10.679 bytes; checagem confirma Canvas e formato Indexed4.
- `GET /api/status`: origem `ESP32`, boot ID `d19ba72fb882d31a`, estado/fase e telemetria.
- `GET /api/quadro`: HTTP 200, 35.840 bytes, `indexed4-320x224-pipo-v1`, cabeçalhos de sequência e boot ID.
- `GET /audio.ogg`: HTTP 200, 1.022.632 bytes, `audio/ogg`, assinatura Ogg válida.
- Chromium real conectado ao AP abriu a página e apresentou o quadro gerado no firmware. Captura: [terminal-esp32.png](terminal-esp32.png).
- Diagnóstico do LED enviou ligar/desligar/automático; respostas HTTP 200. A resposta comprova o estado GPIO reportado, não a confirmação óptica do LED montado.
- O script restaurou a conexão Wi-Fi anterior.

## Observação curta de desempenho

No momento da coleta, sem sinal válido do sensor e com o jogo em menu, firmware reportou heap livre de 155.948 bytes, mínimo desde boot de 118.920 bytes e maior bloco livre de 102.388 bytes. Em 43 quadros gerados/entregues não houve falhas; rasterização média observada de 27.201 µs e máximo de 27.289 µs. Um quadro HTTP respondeu em 78 ms. Não houve passo de jogo descartado. Esses dados são uma verificação curta, não um teste de carga nem prova de fluidez durante uma partida ativa.

`/api/sensor` retornou `valido:false` e distância `null`: o teste foi executado sem alvo presente no feixe. A equipe relata validação física anterior do sensor, mas esta sessão não comprova essa validação nem controle da partida pela perna.

## Reproduzir

```bash
python3 scripts/verificar-pipo-placa.py
```

O roteiro conecta ao AP `NEO-MOVA`, lê página/áudio/sensor/status/quadro, solicita screenshot em Chromium, testa LED diagnóstico e restaura a conexão Wi-Fi anterior. Resultados completos ficam em `verificacao-http.json` e `estado-pos-quadro.json`; o framebuffer bruto está em `quadro-inicial.indexed4`.

## Limites desta evidência

Build e testes nativos aprovados não certificam paridade completa com cada detalhe do HTML original. Ainda faltam replays comparativos, partida ativa com sensor válido, ensaio prolongado e confirmação visual do LED. Capturas anteriores em `docs/evidencias/2026-11-19-pipo/` pertencem ao firmware web antigo.
