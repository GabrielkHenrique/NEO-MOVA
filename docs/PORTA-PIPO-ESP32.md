# Arquitetura do Pipo conforme o TDE

## Decisão baseada no regulamento

O [regulamento oficial usado](TDE01-regulamento-tde.pdf) exige ESP32 como servidor ativo, pelo menos um sensor e atuador, protocolo de rede e cliente funcional que consulte dados, envie comando e mostre estado. A seção 2.2 chama as opções de cliente de “Web, Mobile ou Terminal”; a seção 6.2 aceita HTML/JS, Python etc. O TDE **não exige que o motor do jogo rode no ESP32**, nem determina interface Web exclusivamente.

Por isso, o Pipo original deve continuar no navegador. Esta é a forma mais direta de preservar a experiência do jogo e demonstrar o componente cliente pedido pelo trabalho. A versão anterior que transferiu o motor e o desenho para C++ no ESP32 foi um experimento desnecessário para a rubrica e foi substituída. Seu código e capturas foram preservados em `docs/evidencias/2026-11-19-migracao-pipo/experimento-nativo/`.

## Arquitetura da entrega

```text
HC-SR04 ──> ESP32: leitura, validade, filtro de perna
                     ├── SoftAP + servidor HTTP
                     ├── GET /api/sensor e /api/status
                     └── POST /api/led ──> LED/GPIO
                               ↕ HTTP na rede local
                    Navegador: Pipo original
                    regras + Canvas + áudio + métricas do jogo
```

O ESP32 serve o HTML original em `/`, lê o sensor independentemente das consultas, expõe telemetria de hardware e recebe os comandos do LED. O cliente consulta `/api/sensor` para alimentar `window.pipoSensor(mm)` dentro do Pipo. As regras, os modos, o ritmo, as cenas, desafios, coleta, placar e métricas do jogo não foram reimplementados ou alterados nesta refação.

## Arquivos principais

- `pipo-entrega-gelada-final.html`: fonte canônica do Pipo Web, incluindo jogo, interface, métricas e integração HTTP.
- `firmware/neo_mova/neo_mova.ino`: leitura HC-SR04, SoftAP, HTTP/JSON, LED e telemetria.
- `firmware/neo_mova/pagina.h`: cópia gerada do HTML; não editar diretamente.
- `scripts/gerar-pagina.py`: gera o cabeçalho embarcado a partir do HTML canônico.
- `scripts/verificar-pipo-placa.py`: testa rotas reais, faz screenshot e restaura Wi-Fi.

## Provas e pendências

A revisão verificou texto do regulamento, compilação e rota `/` idêntica ao HTML fonte. Na placa, validar a página web pelo AP, estado/sensor, comandos do LED e screenshot. A equipe relata que os sensores foram validados anteriormente; a rodada registrada sem alvo pode retornar inválido e não substitui o teste físico com a perna.

Permanecem pendentes confirmar LED montado/visível, executar partida com sinal válido, estresse e falhas/reconexão conforme a etapa 3 do TDE, e preencher dados reais do grupo/repositório. Essas pendências são explicitadas em [AUDITORIA-TDE.md](AUDITORIA-TDE.md).
