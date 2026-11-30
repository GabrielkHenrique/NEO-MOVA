# Capacidade do ESP32 — servidor NEO MOVA

Alvo identificado nos registros: ESP32-D0WD-V3 rev. 3.1, flash 4 MB, sem PSRAM identificada. O Pipo executa regras e Canvas no navegador; a placa executa SoftAP/HTTP, sensor, GPIO/LED, SPIFFS e JSON.

## Build atual

Arduino-ESP32 3.3.12, FQBN `esp32:esp32:esp32`: 1.070.836 bytes do programa (81% da partição de app de 1.310.720 bytes); 46.280 bytes de globais (14% de 327.680 bytes), deixando 281.400 bytes no relatório estático. O build cabe nessa partição. Esse número não é heap livre e não mede CPU.

O browser-game original não consome RAM de jogo na placa; o firmware não mantém framebuffer nem objetos de partida. O HTML é embarcado e a música vem da partição SPIFFS, transferida por blocos. O HTTP é sequencial; conexões lentas podem atrasar outras respostas. Aquisição do sensor continua no `loop()` independente das consultas.

## Métricas disponíveis

`GET /api/status` reporta heap atual/mínimo/maior bloco, uptime, amostras válidas/inválidas, transições do sensor e latência do filtro. Métricas de pontuação/modos/desafios pertencem ao cliente Pipo e são exportadas pelo navegador. Não misturar FPS visual do navegador com carga da placa.

## Validação de capacidade

Compilação estática concluiu. A execução de firmware web precisa ser validada após gravação, incluindo API, download de áudio, cliente Pipo e comandos do LED. O ensaio de carga recomendado pelo TDE: jogo ativo com sensor válido por 10 minutos, segundo cliente consultando status, desconexão/reconexão e observação de heap/latência/reboots.

O objetivo não é “levar o ESP32 ao limite” sem necessidade; é comprovar o servidor embarcado e documentar limites reais. A CPU não está saturada por lógica de jogo, pois o jogo é cliente web. Para possíveis gargalos, medir tempo de resposta e consumo com download de áudio/cliente lento antes de alterar protocolo.
