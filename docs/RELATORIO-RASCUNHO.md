# NEO MOVA — relatório técnico preliminar

**Versão revisada: 19/11/2026.** Transferir para o template oficial do professor e completar apenas com dados reais.

## Identificação

- Disciplina: Conectividade em Sistemas Ciberfísicos — Engenharia de Software, PUCPR.
- Integrantes/RAs, turma, professor e URL do GitHub: **preencher**.
- Hardware identificado nos registros: ESP32-D0WD-V3 rev. 3.1, 4 MB flash; confirmar placa comercial/montagem.

## Resumo

NEO MOVA integra HC-SR04, ESP32 e um cliente web. O ESP32 cria o AP local, atende HTTP, publica leitura/estado do sensor e comanda LED/GPIO. O cliente é o jogo original Pipo: Entrega Gelada em HTML/JavaScript, que recebe a leitura pela API e mantém as regras e a apresentação do jogo. Essa divisão atende ao regulamento, que exige ESP32 servidor ativo e aceita aplicação cliente Web, Mobile ou Terminal.

## Objetivo

Demonstrar aquisição de dado físico, comunicação cliente-servidor e acionamento remoto de atuador numa experiência interativa. O Pipo usa a elevação da perna como entrada. O sistema não diagnostica condições clínicas nem mede força ou ângulo articular.

## Arquitetura

```text
HC-SR04 → ESP32 (SoftAP + HTTP + leitura + GPIO/LED) ↔ navegador Pipo Web
```

`setup()` configura GPIO/interrupção, inicia SoftAP/HTTP e SPIFFS. `loop()` adquire o HC-SR04 e atualiza estado do sensor/LED. O navegador inicia as chamadas HTTP e executa o Pipo.

| Rota | Uso |
|---|---|
| `GET /` | Serve o HTML original embarcado no firmware. |
| `GET /api/sensor` | Publica validade, distância, estado de perna e idade da leitura. |
| `GET /api/status` | Publica boot/uptime, sensor, GPIO/LED e métricas do ESP32. |
| `POST /api/led` | Recebe `ligar`, `desligar` ou `automatico`. |
| `GET /audio.ogg` | Serve música Ogg/Opus armazenada na SPIFFS. |

## Hardware e segurança

Pinagem configurada/reportada: TRIG GPIO13, ECHO GPIO26 e LED GPIO2 ativo alto. Confirmar fios, alimentação, GND comum e adaptação do ECHO a 3,3 V; anexar fotografia/esquema real. A equipe relata validação física anterior dos sensores; salvar registro verificável com alvo/perna e leituras válidas. Confirmar visualmente o LED montado.

## Implementação e capacidade

Build da refação: 1.070.836 bytes de app (81% da partição de 1.310.720 bytes) e 46.280 bytes de globais (14% da RAM estática informada), Arduino-ESP32 3.3.12/FQBN `esp32:esp32:esp32`. Esses números não medem heap operacional nem utilização de CPU. Acrescentar ao relatório os resultados do ensaio de hardware em `docs/evidencias/2026-11-19-tde-web/` depois de gravar/verificar esta versão.

## Conformidade e pendências

O regulamento e a matriz estão em [AUDITORIA-TDE.md](AUDITORIA-TDE.md). O software implementa AP/HTTP, sensor, LED, interface cliente e status. Para encerrar a entrega acadêmica, executar partida física com sensor válido, teste de desconexão/reconexão e stress/falhas da Etapa 3; confirmar LED, esquema/pinagem, integrantes/RAs, aprovação do tema, histórico GitHub e template do relatório.

## Autoria e IA

Houve auxílio de ferramentas de IA para análise, código e documentação. A equipe deve revisar e compreender o projeto, registrar contribuições verdadeiras e não atribuir medições ou commits inexistentes.
