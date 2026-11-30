# NEO MOVA — roteiro de validação de bancada

Revisado em 19/11/2026 conforme o [regulamento oficial](TDE01-regulamento-tde.pdf). Os casos são para Pipo Web + servidor ESP32. A rodada nativa anterior está arquivada e não conta como validação desta arquitetura. Atualizar a coluna de resultados após executar o novo firmware.

## Antes de testar

Registrar data, operador, modelo da placa, FQBN, core/toolchain, versão ou hash das fontes, porta, pinagem confirmada, alimentação, foto/esquema, comando de compilação/gravação e endereço real da placa. Compilar a versão identificada e salvar a saída; iniciar log serial antes do boot. Confirmar montagem e adaptação elétrica antes de energizar.

Criar uma pasta de evidências por execução em `docs/evidencias/AAAA-MM-DD/`, com manifesto ligando arquivos à versão do firmware e aos IDs abaixo. Não substituir evidências de uma versão por outra sem registrar a mudança.

## Casos de aceitação

| Caso | Procedimento | Resultado esperado | Evidência / requisito |
| --- | --- | --- | --- |
| B01 | Ligar placa e abrir IP informado no boot em outro dispositivo | Página vem do ESP32, sem servidor no computador ou internet | Foto, boot, resposta HTTP / R01, R04, R05 |
| B02 | Com jogo parado, consultar sensor e mover objeto em três posições medidas | Leituras mudam coerentemente; documentar valores e erro observado, sem inventar tolerância | JSON e vídeo / R02, R06 |
| B03 | Ligar e desligar LED no painel e via POST | Saída física e estado confirmado acompanham cada comando | Vídeo e respostas / R03, R07 |
| B04 | Com sensor válido, iniciar Pipo e alternar perna levantada/abaixada | Jogo original reage; a página consulta dados do ESP32 e atualiza a partida no cliente web | Vídeo e Network/JSON / integração |
| B05 | Pausar/retomar, menu e reiniciar um modo | Regras e placar do Pipo seguem o comportamento original | Captura/vídeo / cliente |
| B06 | Retirar alvo até ausência de eco; aguardar vencimento; restaurar alvo | Sensor inválido explícito; física congelada e vidas preservadas; recuperação sem salto de tempo | JSON, log e vídeo / R08, R10 |
| B07 | Durante partida, enviar comandos LED e voltar a automático | GPIO segue o comando e jogo do navegador mantém suas regras; confirmar LED físico | Vídeo e resposta HTTP / R07 |
| B08 | Desconectar navegador/placa e reconectar | Cliente indica falha de comunicação; API retorna estado atual quando conexão volta | Capturas, JSON e boot_id / R08, R10 |
| B09 | Enviar JSON inválido, modo desconhecido, método errado e corpo acima do limite | Respostas de erro documentadas; nenhuma atuação indevida; servidor continua acessível | Requisições e respostas / R05, R10 |
| B10 | Um cliente jogando e outro consultando sensor/status por 10 minutos | Sem reboot/travamento; latência e heap dentro da faixa definida pela equipe | Métricas e duração real / Etapa 3 |
| B11 | Baixar áudio devagar/interromper requisição e consultar sensor/status | API continua atendendo ou registra a falha; cliente web recupera após reconectar | Medições e respostas / Etapa 3 |
| B12 | Abrir cliente em desktop e telefone; testar tela cheia/controles | Interface responsiva e comandos funcionais | Capturas / cliente |
| B13 | Conferir HTML embarcado e original | Página raiz entregue pelo ESP32 corresponde ao HTML canônico | Hash/comparação e resposta HTTP |
| B14 | Jogar Pipo com sensor físico, pausar/retomar e concluir; testar reinício | Regras originais mantidas e integração ponta a ponta estável | Vídeo e JSON / integração |

Em B10/B11, registrar heap livre/mínimo/maior bloco, contagem/validade do sensor, latência de API e de comando, reboots e duração. Definir critério de aceitabilidade antes do ensaio; não tratar ausência de crash como prova de responsividade.

## Consultas manuais após a implementação

Substituir o endereço pelo IP mostrado no boot. Estes comandos seguem o contrato implementado em [API.md](API.md) e não funcionam na prévia simulada. Há também `scripts/testar-http.py`, sem atuação por padrão; `--atuar` envia comandos reais e registra respostas. Os POSTs abaixo atuam no LED real quando conectados.

```bash
NEO_MOVA_URL='http://IP_REAL_DA_PLACA'
curl --max-time 5 -i "$NEO_MOVA_URL/api/status"
curl --max-time 5 -i -H 'Content-Type: application/json' -d '{"modo":"ligar"}' "$NEO_MOVA_URL/api/led"
curl --max-time 5 -i -H 'Content-Type: application/json' -d '{"modo":"desligar"}' "$NEO_MOVA_URL/api/led"
curl --max-time 5 -i -H 'Content-Type: application/json' -d '{"modo":"invalido"}' "$NEO_MOVA_URL/api/led"
curl --max-time 5 "$NEO_MOVA_URL/api/sensor"
```

## Ficha para cada resultado

Copiar para o manifesto e preencher depois de executar:

```text
Caso: B__
Data / operador:
Versão das fontes / firmware:
Placa / FQBN / versões:
Condições e procedimento executado:
Esperado:
Observado:
Resultado: NÃO EXECUTADO | PASSOU | FALHOU
Arquivos de evidência:
Limitações / correção / repetição necessária:
```

Só marcar um requisito como comprovado após vincular uma evidência válida à versão testada. Se o firmware mudar em sensor, rede, regras ou memória, repetir os casos afetados. Falhas e testes não executados devem permanecer visíveis no guia final.
