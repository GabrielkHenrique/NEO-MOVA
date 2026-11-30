# NEO MOVA — Pipo: Entrega Gelada

Jogo web original do Pipo controlado por uma perna e servido pelo ESP32. A placa funciona como servidor HTTP, lê o HC-SR04, publica estado e aceita comandos para o LED. Regras, arte, áudio e métricas do jogo continuam no cliente web. Essa arquitetura atende ao regulamento: o ESP32 é servidor ativo, e o cliente pode ser Web, Mobile ou Terminal ([regulamento usado](docs/TDE01-regulamento-tde.pdf), §§2.2, 4 e 6.2).

[Conferência de cada requisito do TDE e roteiro da demonstração de 28/11](docs/CONFORMIDADE-2026-11-28.md)

[Manual completo de estudo e defesa (PDF, 23 páginas)](docs/Manual-completo-NEO-MOVA-rede-e-defesa.pdf) · [versão HTML](docs/Manual-completo-NEO-MOVA-rede-e-defesa.html)

[Dossiê de evidências para a banca](docs/evidencias/README.md) · [inventário dos arquivos publicados](docs/evidencias/INVENTARIO.md)

[Apresentação completa para a defesa (PDF, 22 slides)](docs/Apresentacao-completa-NEO-MOVA.pdf) · [slides em HTML](docs/Apresentacao-completa-NEO-MOVA.html)

[Apresentação de venda (PDF, 7 slides)](docs/Apresentacao-venda-NEO-MOVA.pdf) · [slides em HTML](docs/Apresentacao-venda-NEO-MOVA.html)

## Revisão de 24/11/2026

A versão revisada inclui marca MOVA/Pipo visível, acesso direto ao painel de bancada e tratamento de timeout/reconexão do sensor. O modo servido pela placa aguarda leitura real antes de aceitar movimentos. Consulte a [auditoria atual](docs/AUDITORIA-2026-11-24.md) e o [relatório explicativo em PDF](docs/PROJETO-TDE-2026-11-24.pdf).

A verificação inicial de hoje confirmou página, áudio, API e os três comandos do LED na placa real. Nesse ensaio o sensor retornou **zero amostras válidas**; isso não identifica sozinho a causa. A resposta do GPIO não substitui observar o LED. Identificação da equipe, histórico de contribuições, aprovação do tema e modelo oficial do relatório ainda precisam ser completados com dados reais.

## Arquitetura

### Jogar no computador sem perder a internet

Com o firmware que inclui a ponte USB, mantenha o ESP32 conectado por cabo e execute:

```bash
python3 scripts/preview-interface.py --usb /dev/ttyUSB0
```

Abra `http://127.0.0.1:8766/`. O computador mantém seu Wi-Fi normal; o servidor
local encaminha sensor/status e comandos do LED pela serial a 115200 baud.
O painel identifica “ESP32 via USB”. Sem resposta da placa, o jogo perde o sinal;
esse modo não substitui silenciosamente o sensor por simulação.

O modo `--simulate` é uma prévia explicitamente simulada. Sem argumentos, o
servidor local usa HTTP para alcançar a placa em `192.168.4.1`, exigindo conexão
à rede NEO-MOVA. Para demonstrar o requisito de rede do TDE, use o servidor
HTTP do ESP32 pela rede NEO-MOVA; o USB é um transporte adicional para uso local.

Testes da ponte: `python3 -m unittest discover -s tests -p test_usb_bridge.py -v`.

Validação de 27/11/2026: firmware gravado com hash verificado, navegador exibindo
“Conectado · ESP32 via USB”, comandos ligar/desligar confirmados pela placa e
modo anterior restaurado. O computador permaneceu na HUAWEI-5G. As dez leituras
iniciais retornaram `valido:false`; comunicação real não comprova eco válido nem
emissão luminosa do LED. Registros em `docs/evidencias/2026-11-27-usb/`.

```text
HC-SR04 → ESP32 (AP + HTTP + sensor + LED) ←→ navegador com jogo Pipo original
                    GET /api/sensor, /api/status
                    POST /api/led
```

O ESP32 hospeda o AP `NEO-MOVA` e a página em `http://192.168.4.1/`. O navegador é cliente HTTP. O jogo preserva a lógica original do [Pipo](pipo-entrega-gelada-final.html); o firmware não reimplementa a partida.

## Arquivos principais

| Arquivo | Papel |
|---|---|
| `pipo-entrega-gelada-final.html` | Jogo Pipo: regras, Canvas, áudio, controles e métricas de jogo |
| `firmware/neo_mova/neo_mova.ino` | SoftAP/HTTP, leitura HC-SR04, `/api/status`, `/api/sensor` e LED |
| `firmware/neo_mova/pagina.h` | HTML embarcado gerado; não editar manualmente |
| `firmware/neo_mova/config.h` | SSID/senha e pinagem reportada |
| `data/audio.ogg` | Trilha servida pelo ESP32 via SPIFFS |
| `scripts/gerar-pagina.py` | Embarca o HTML do Pipo no sketch |
| `scripts/verificar-pipo-placa.py` | Testa servidor, sensor, LED, áudio e screenshot na placa |
| `docs/API.md` | Contrato de comunicação |
| `docs/AUDITORIA-TDE.md` | Matriz de requisitos do TDE e pendências |

`jogo.h`, `video.h` e `cliente/` são componentes legados do protótipo MOVA/quebra-blocos; não fazem parte do Pipo Web em execução. A tentativa nativa anterior do Pipo foi arquivada em `docs/evidencias/2026-11-19-migracao-pipo/experimento-nativo/`.

## Compilar e validar

Requer Python 3, Node.js, g++, Arduino CLI e core ESP32 3.3.12.

```bash
bash scripts/testar.sh
bash scripts/compilar.sh --output-dir /tmp/neo-mova-build
```

O script de compilação gera `pagina.h` a partir do HTML canônico. Para gravar o build após conferir porta e placa:

```bash
arduino-cli upload --fqbn esp32:esp32:esp32 --port /dev/ttyUSB0 \
  --upload-property upload.speed=115200 --input-dir /tmp/neo-mova-build firmware/neo_mova
```

Para conectar e restaurar automaticamente a rede anterior, use `python3 scripts/verificar-pipo-placa.py --conectar-wifi`. Sem essa opção, o script usa a rede atual e salva uma pasta nova datada.

Após a gravação, ligar ao AP `NEO-MOVA`, abrir `http://192.168.4.1/` e executar `python3 scripts/verificar-pipo-placa.py` para salvar respostas e captura. A página do Pipo controla a parte de jogo; abrir o HTML localmente usa entrada simulada.

## Hardware e limites

Pinagem configurada/reportada: TRIG GPIO13, ECHO GPIO26, LED GPIO2 ativo alto. Conferir esquema, GND e adaptação do ECHO para 3,3 V antes de energizar. Alvo identificado nos registros: ESP32-D0WD-V3 rev. 3.1, 4 MB flash, sem PSRAM identificada. Os resultados de build e bancada estão em [ANALISE-ESP32.md](docs/ANALISE-ESP32.md) e [manifesto](docs/evidencias/2026-11-19-tde-web/MANIFESTO.md).

## Documentação

[Guia completo em PDF](docs/NEO-MOVA-Guia-Completo.pdf) · [fonte editável](docs/GUIA-COMPLETO.md) · [apresentação do jogo](docs/PIPO-APRESENTACAO.md) · [API](docs/API.md) · [hardware](docs/HARDWARE.md) · [auditoria de requisitos](docs/AUDITORIA-TDE.md).

Preencher integrantes/RAs, professor/turma, esquema/foto da montagem e template oficial do relatório com dados reais. Não declarar leitura física/LED ativo sem demonstração na montagem.
