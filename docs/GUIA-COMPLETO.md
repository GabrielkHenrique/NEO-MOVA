# NEO MOVA — Pipo, arquitetura e requisitos do TDE

**Guia de apresentação • 19 de novembro de 2026**  
Projeto: **Pipo: Entrega Gelada**, cliente Web servido pelo ESP32.

Este guia segue o regulamento local em [TDE01-regulamento-tde.pdf](TDE01-regulamento-tde.pdf). Ele pede o ESP32 como servidor de rede, sensor, atuador, protocolo e interface cliente que consulta dados, envia comandos e mostra estado. A interface pode ser Web, Mobile ou Terminal; o TDE não exige que o motor do jogo esteja no ESP32.

**Decisão de arquitetura:** manter o jogo Pipo original no navegador preserva suas regras e experiência. O ESP32 cria o Wi-Fi, hospeda a página/API, lê o HC-SR04 e comanda o LED. A versão anterior que duplicava regras e desenho em C++ foi substituída; registro arquivado em `docs/evidencias/2026-11-19-migracao-pipo/experimento-nativo/`.

## 1. O jogo Pipo

Pipo é uma aventura pixel art de entrega no gelo, com um pinguim, três rotas/biomas e eventos especiais. A pessoa joga usando uma perna: levantá-la permite voar/pular e superar desafios; abaixá-la permite descansar e recolher peixes. A página original contém menu, treino, modos Calmo/Normal/Desafio de Força, descanso, desafios longos, chapéus, áudio, tela cheia/CRT e métricas de gameplay.

O controle físico usa o HC-SR04 apontado para a perna. A página recebe distância em milímetros via `/api/sensor` e entrega amostras a `window.pipoSensor(mm)`. O jogo filtra amostras e classifica a perna com histerese; entrada inválida não é interpretada como movimento válido. A prévia aberta localmente usa sensor simulado, então não prova hardware.

As métricas exportadas pelo próprio jogo incluem modo/fase, pontuação, recorde, transições, desafios, combos e dados de interação. São métricas de software, não avaliação clínica, força, ângulo ou calorias.

![Captura ilustrativa de uma partida do Pipo](evidencias/2026-11-19-pipo/pipo-gameplay-local.png)

Esta captura é uma prévia local da mesma página original; o painel identifica que o sensor está simulado. Ela ilustra o jogo, mas não é evidência de uma partida controlada pelo sensor conectado ao ESP32.

## 2. Arquitetura

```text
HC-SR04 ──> ESP32 (leitura + SoftAP + servidor HTTP + estado GPIO)
                                  ↕ HTTP na rede local
                       Navegador cliente: Pipo Web original
                       regras + Canvas + áudio + métricas de jogo
                                  └── POST /api/led ──> LED/GPIO
```

- **Servidor:** ESP32, HTTP porta 80, IP usual `192.168.4.1`.
- **Cliente:** navegador do telefone/computador, normalmente outro IP da faixa `192.168.4.x`.
- **Sensor:** HC-SR04; aquisição ocorre no firmware independentemente de pedidos.
- **Atuador:** LED configurado no GPIO2; o servidor recebe comando e escreve a saída.
- **Aplicação:** HTML/JS do Pipo em `pipo-entrega-gelada-final.html`, embarcado em `pagina.h`.

## 3. Fluxo de inicialização e servidor

1. `setup()` abre Serial, configura GPIO, cria mutex e liga interrupção do ECHO.
2. Monta SPIFFS para o áudio e inicia `WiFi.softAP(AP_NOME, AP_SENHA)`.
3. Inicia `httpd_start()` na porta 80 e registra a rota curinga com `httpd_register_uri_handler()`.
4. O Serial imprime chip, boot ID, SSID e URL do servidor.
5. O navegador conecta ao AP e inicia requisições HTTP; o ESP32 responde.
6. O `loop()` dispara o TRIG, captura o pulso ECHO e atualiza leitura/LED sem depender do navegador.

O AP do ESP32 é `NEO-MOVA`, com senha de demonstração em `firmware/neo_mova/config.h`. O telefone/computador obtém do DHCP um endereço cliente separado. Não precisa haver internet nem servidor local de Python/Node.

## 4. Rotas

| Método/rota | Papel |
|---|---|
| `GET /` | Entrega a página do Pipo embarcada no firmware. |
| `GET /api/sensor` | Validade, distância, perna classificada e idade da amostra. |
| `GET /api/status` | Origem/boot/uptime, estado do sensor/LED e métricas ESP32. |
| `POST /api/led` | `ligar`, `desligar` ou `automatico`. |
| `GET /audio.ogg` | Música Ogg/Opus armazenada na SPIFFS. |

Todas as rotas são locais à rede de demonstração. Não há TLS/autenticação; não expor à internet. `led.ligado` representa o nível de GPIO aplicado, não sensor de luz que comprove LED instalado.

## 5. Relação com os requisitos

| Regulamento | Como demonstrar |
|---|---|
| §4.1 ESP32/Wi-Fi | Placa cria `NEO-MOVA` e imprime o endereço no Serial. |
| §4.2 sensor e atuador | Leitura HC-SR04 em `/api/sensor`; POST LED e inspeção visual. |
| §4.3 ESP32 servidor | Firmware chama `WiFi.softAP`, `httpd_start` e atende clientes externos. |
| §4.4 protocolo | DevTools mostra GET/POST HTTP para `192.168.4.1`. |
| §4.5.1 consultar sensor | Mostrar distância/validade mudando com alvo/perna. |
| §4.5.2 comandar atuador | POST `/api/led`; conferir status e LED físico. |
| §4.5.3 visualizar estado | Painel mostra cliente/servidor, sensor e atuador. |
| Etapa 3 cliente | Pipo Web é cliente real conectado à API do ESP32. |

## 6. Demonstração recomendada

1. Ligar placa e conectar notebook/celular ao AP `NEO-MOVA`.
2. Abrir `http://192.168.4.1/`; mostrar que a página vem do ESP32.
3. Apresentar rapidamente menu e uma partida do Pipo.
4. Abrir DevTools → Network; apontar host, método, rota e resposta.
5. Mover perna/alvo e demonstrar `valido:true` com distância mudando.
6. Enviar ligar/desligar LED; mostrar POST, JSON e LED físico.
7. Exportar métricas de gameplay; comparar com telemetria do ESP32.

O último teste sem alvo teve resposta inválida, que é correta quando não há eco. A equipe relata validação física anterior; para a banca, anexar um novo registro com alvo/perna no campo de visão. Confirmar também o LED montado.

![Captura da página Pipo carregada do ESP32, com painel de conexão e telemetria](evidencias/2026-11-19-tde-web/pipo-web-esp32.png)

Esta captura mostra o menu e o painel de bancada; não é uma partida em andamento. Resultados, arquivos e limites do ensaio estão no [manifesto de evidências](evidencias/2026-11-19-tde-web/MANIFESTO.md).

## 7. Limites do ESP32

Alvo registrado: ESP32-D0WD-V3 rev. 3.1, flash física 4 MB, sem PSRAM identificada. O firmware voltou a ser um servidor leve: não contém renderer, motor Pipo nem framebuffer. Build com Arduino-ESP32 3.3.12/FQBN `esp32:esp32:esp32`: **1.070.836 bytes** (81% da partição de app de 1.310.720 bytes) e **46.280 bytes globais** (14% da RAM estática indicada). Sobram 281.400 bytes no relatório estático; esse valor não é heap operacional.

Uma consulta real de heap durante o ensaio deve ser registrada em `docs/evidencias/2026-11-19-tde-web/`. Os números de flash/RAM não medem percentual de CPU. A Etapa 3 ainda pede stress e tratamento de falhas; executar com cliente ativo, sensor válido, outra consulta concorrente e reconexão.

## 8. Compilar, gravar e verificar

```bash
cd /home/gabrielhenri/projects/NEO-MOVA
bash scripts/testar.sh
bash scripts/compilar.sh --output-dir /tmp/neo-mova-build
arduino-cli upload --fqbn esp32:esp32:esp32 --port /dev/ttyUSB0 \
  --upload-property upload.speed=115200 --input-dir /tmp/neo-mova-build firmware/neo_mova
python3 scripts/verificar-pipo-placa.py
```

`scripts/gerar-pagina.py` gera `firmware/neo_mova/pagina.h` a partir do HTML original. Não editar o cabeçalho manualmente. A gravação pressupõe que porta/placa foram identificadas corretamente.

## 9. Perguntas prováveis

**O TDE manda o jogo ser Web?** Não exclusivamente: seção 2.2 e rubrica permitem Web, Mobile ou Terminal. Escolhemos Web. O requisito é a aplicação cliente conectada ao servidor ESP32.

**Por que as regras do jogo não estão no ESP32?** O regulamento não exige isso. A placa cumpre a parte de servidor, sensor, atuador e API. O Pipo original permanece no cliente para preservar a experiência e evitar manter duas regras diferentes.

**Como provam que o ESP32 é servidor?** Mostrar `WiFi.softAP`, `httpd_start`, SSID/IP do Serial e GET/POST no DevTools. Desligar o servidor local no computador; o navegador continua carregando a página do IP da placa.

**O que ocorre sem sensor válido?** A API reporta inválido/distância `null`; a página não deve transformar falta de eco em movimento válido.

**A métrica FPS representa CPU?** Não. As métricas do jogo são geradas pelo Pipo no navegador; heap/amostras/uptime são medidos pelo firmware. Nenhum deles equivale a percentual exato de CPU.

**O sistema está no limite?** Não há essa evidência; o firmware atual é leve. Apresentar números de build e medições reais sem declarar saturação não medida.

## 10. Divisão sugerida para cinco pessoas

1. Problema, proposta e mecânicas do Pipo.
2. Sensor, montagem, segurança elétrica e leitura.
3. SoftAP, servidor, API, IP cliente/servidor.
4. Cliente web, regras Pipo, Canvas, integração e métricas de jogo.
5. Atuador, telemetria ESP32, testes, requisitos e pendências.

Todos devem conseguir explicar o diagrama e as próprias contribuições reais. Completar nomes/RAs, URL GitHub e papéis com dados verdadeiros.

## Referências do projeto

- [Auditoria dos requisitos](AUDITORIA-TDE.md)
- [Contrato HTTP](API.md)
- [Roteiro de apresentação](PIPO-APRESENTACAO.md)
- [Configuração de hardware](HARDWARE.md)
- [Evidências de bancada](evidencias/2026-11-19-tde-web/MANIFESTO.md)
