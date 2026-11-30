# Pipo servido pelo ESP32 — 19/11/2026

Firmware `neo_mova` atualizado e gravado em `/dev/ttyUSB0`, ESP32-D0WD-V3 rev. 3.1, FQBN `esp32:esp32:esp32`, core 3.3.12. O root HTTP agora serve `pipo-entrega-gelada-final.html`; `/api/sensor` responde com a leitura atual válida/inválida, `/api/status` entrega telemetria do ESP32 e `/audio.ogg` transmite a música de SPIFFS em blocos. O navegador desenha e executa a partida; o ESP32 hospeda o HTML/áudio, mede o HC-SR04 e serve as rotas.

O arquivo AAC original tinha 3.011.994 bytes, duração 186 s e estéreo 128 kbps. Reconvertido para Ogg Opus mono 32 kbps: `data/audio.ogg`, 1.022.632 bytes. Imagem SPIFFS criada para a partição padrão de 1.441.792 bytes. Áudio transmitido integralmente por HTTP e reconhecido pelo cabeçalho `OggS`.

Build gravado mais recente: 1.075.320 bytes (82% da partição de app de 1.310.720 bytes); globais: 76.944 bytes (23% da RAM estática reportada). O programa ocupa 82% da partição **da aplicação**, não 82% dos 4 MB de flash física. No ensaio HTTP final, heap mínimo desde boot: 145.360 bytes (~142 KiB); heap corrente: 172.556 bytes. Estes dados não mostram saturação da CPU. O desenho do jogo ocorre no navegador.

Verificação real pelo AP:

- `GET /`: HTTP 200, 92.758 bytes; contém Pipo e o painel de bancada.
- `GET /audio.ogg`: HTTP 200, 1.022.632 bytes, `audio/ogg`, assinatura Ogg válida; 1.708 ms.
- `GET /api/sensor`: HTTP 200, resposta válida/inválida e distância; 28 ms.
- `GET /api/status`: HTTP 200; boot_id permaneceu disponível e informou heap, sensor e métricas.
- Chromium headless abriu a página servida pelo ESP32; captura `pipo-navegador.png`; código final do navegador passou `node --check`.
- Rede Wi-Fi anterior restaurada após a bancada.

**Limitação observada:** o sensor reportou `valido: false`, `distancia_cm: null`. A página serve a leitura do hardware, mas ainda não foi demonstrado um movimento de perna válido. Confirmar posição do HC-SR04, campo de visão, alimentação e alvo antes de avaliar o controle físico. O teste confirma serviço, arquivo e rotas, não uma partida controlada pela perna.

Comandos para reproduzir os artefatos:

```bash
ffmpeg -i videoplayback -vn -ac 1 -c:a libopus -b:a 32k -vbr on -application audio data/audio.ogg
~/.arduino15/packages/esp32/tools/mkspiffs/0.2.3/mkspiffs -c data -b 4096 -p 256 -s 0x160000 /tmp/pipo-spiffs.bin
bash scripts/compilar.sh --output-dir /tmp/pipo-esp32-build
arduino-cli upload --fqbn esp32:esp32:esp32 --port /dev/ttyUSB0 --upload-property upload.speed=115200 --input-dir /tmp/pipo-esp32-build firmware/neo_mova
~/.arduino15/packages/esp32/tools/esptool_py/5.3.1/esptool --port /dev/ttyUSB0 --baud 115200 write-flash 0x290000 /tmp/pipo-spiffs.bin
python3 scripts/verificar-pipo-placa.py
```

Logs de upload e resposta HTTP, HTML servido e áudio devolvido estão nesta pasta; verificação HTTP automatizada em `scripts/verificar-pipo-placa.py`. Nenhuma regra da partida foi alterada.

## Painel de demonstração do fluxo cliente-servidor

Revisão posterior em 19/11/2026: o painel “Bancada do projeto” foi adicionado à página e gravado no ESP32. A placa serve o painel e a mesma versão de HTML consultada no screenshot. Ele informa origem do cliente, IP/origem do servidor, estado e idade do sensor, modo/saída GPIO do LED e resposta HTTP. Em origem local, avisa que é simulação e não permite comandos.

Execução final de `scripts/verificar-pipo-placa.py`: `GET /` HTTP 200 (92.758 bytes, painel presente), `/audio.ogg` HTTP 200 (1.022.632 bytes), `/api/sensor` e `/api/status` HTTP 200. Os POSTs para `/api/led` de `ligar`, `desligar` e `automatico` retornaram HTTP 200 e estados `true`, `false` e `false`; a sessão terminou em automático. A latência observada dos POSTs foi 19–28 ms nesta execução. Isso comprova comando e resposta do firmware, não inspeção visual de um LED físico.

O sensor retornou `valido:false`, `distancia_cm:null`; a captura do Chromium mostra o alerta e o painel inteiro com os papéis/IPs identificados. Heap mínimo no ensaio: 145.360 bytes; heap corrente: 172.556 bytes. O build recompilado usa 1.075.320 bytes (82% da partição de aplicação) e 76.944 bytes globais (23% da RAM estática). Não há evidência de saturação da CPU nem teste de carga de longa duração.

## Complemento: validação física do sensor e capturas do jogo

A equipe informou em 19/11 que validou fisicamente os sensores e que funcionam bem. A leitura inválida registrada acima foi feita pelo roteiro automático, sem colocar um alvo diante do HC-SR04; portanto, registra apenas essa condição sem alvo e não contradiz o ensaio físico relatado. Falta anexar um vídeo/JSON com alvo ou perna no feixe, distância válida mudando e o painel em tempo real.

Foram adicionadas capturas do menu, gameplay e pausa para explicar a experiência do jogo. `pipo-menu-local.png`, `pipo-gameplay-local.png` e `pipo-pausa-local.png` foram capturadas com entrada simulada local e são **ilustrativas**, não evidência de sensor físico. `pipo-navegador.png` mostra a página realmente servida pelo ESP32, também sem alvo diante do sensor.
