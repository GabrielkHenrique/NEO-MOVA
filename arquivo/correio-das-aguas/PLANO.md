# Plano — NEO MOVA: Correio das Águas

13/11/2026 · Primeira entrega: protótipo simulado local.

## 1. Objetivo

Criar uma atividade bonita e pequena, que a equipe consiga explicar e que mostre claramente os requisitos de Conectividade em Sistemas Ciberfísicos. A autonomia do ESP32 será o centro da versão final. A página atual existe para avaliar aparência e mecânica antes de gravar a placa.

Nome adotado: **NEO MOVA**. Jogo: **Correio das Águas**. Cenário: **Vila do Sol**.

O nome novo identifica uma implementação separada. Não renomear nem sobrescrever a pasta do MOVA antigo, que contém trabalho e evidências de outras etapas.

## 2. O que reaproveitar

| Origem | Decisão |
| --- | --- |
| Conceito de correio do MOVA | Preservar barco, percurso e entregas como inspiração; refazer a atividade pequena |
| ESP32 + HC-SR04 + LED | Reaproveitar; pinagem documentada TRIG13, ECHO26, LED2, sujeita a confirmação física |
| Regras de leitura válida e ausência | Reaproveitar o princípio: dado inválido nunca vira distância zero ou movimento |
| Firmware HTTP existente | Consultar leitura, servidor e GPIO como referência; transportar apenas o necessário |
| Cenários e engines antigos | Não copiar nesta versão: desenho novo em formas geométricas sem recursos externos |
| Python, SQLite, câmera, APK e ponte WebSocket | Fora deste projeto simplificado |
| Evidências antigas | Manter como histórico; não declarar que validam o NEO MOVA |

A montagem reportada usa proteção de nível no ECHO e alimentação auxiliar. Antes da versão física, confirmar modelo do HC-SR04, GND comum, divisor/conversor e alimentação de 5 V adequada sem depender de um segundo microcontrolador.

## 3. Experiência do jogo

- Uma fase com cinco casas, canal, árvores, sol, montanhas e barco.
- Distância válida entre 10 e 60 cm ativa navegação. Fora da faixa, para.
- Cada casa tem uma posição fixa. Ao cruzá-la, a regra entrega uma carta uma única vez.
- A página anima o voo da carta; a regra já decidiu a entrega.
- Sem vidas, tempo limite ou necessidade de identificar lados do corpo.
- Cinco entregas e chegada completam a viagem. É possível jogar novamente.
- O sensor mede somente distância; não anunciar diagnóstico, eficácia terapêutica, repetições corretas ou identificação de membro.

A faixa e velocidade são escolhas iniciais para testar a experiência. O filtro e a histerese físicos serão definidos após observar o sensor real. Não atribuir estabilidade física ao controle deslizante.

## 4. Arquitetura atual e futura

Hoje:

```text
Controle/teclado → simulador.js → estado → cenário e painel
                         └─────→ logs simulados
```

Na placa:

```text
HC-SR04 → ESP32: leitura, validade, posição, entregas, sessão e logs
            ↕ HTTP na porta 80               → LED físico
Navegador: recebe página do ESP, apresenta estado e envia comandos
```

Os arquivos da página ficarão na flash do ESP32. JavaScript de desenho continuará executando no navegador, cliente permitido pelo regulamento. Posição, contagem de entregas e estado de sessão devem ser calculados na placa. Não apresentar isso como renderização de pixels pelo ESP32.

Se a orientação verbal exigir também renderização em tela conectada diretamente ao microcontrolador, este desenho de arquitetura precisa ser revisto. Essa exigência não aparece no PDF local consultado.

## 5. Código simples e comentado

A prévia usa cinco arquivos de aplicação, sem build, pacotes ou bibliotecas externas. O arquivo mais importante para a defesa é `simulador.js`; os outros separam aparência e interação das regras.

Para a versão física:

```text
firmware/neo_mova/
  neo_mova.ino     # sensor, regras, LED, rotas e logs
  pagina.h        # recursos da interface incorporados à flash
```

Usar `WiFi.h`, `WebServer.h` e, somente ao implementar último resumo persistente, `Preferences.h`. Evitar classes e tarefas próprias na primeira versão. Funções pequenas com nomes em português: `lerSensor`, `atualizarJogo`, `aplicarLed`, `registrarEvento`, `responderStatus`.

Comentar o motivo das decisões: timeout de eco, unidade, validade, limites de buffer, transições e origem dos dados. Não criar um comentário para cada atribuição óbvia. Preservar um fluxo que todos consigam acompanhar: ler → validar → atualizar → atuar → responder.

## 6. Contrato HTTP proposto (ainda não implementado)

| Rota | Conteúdo |
| --- | --- |
| GET `/` | Página e recursos embarcados |
| GET `/api/status` | Origem ESP32, versão, uptime, validade/idade/distância, fase, posição, entregas, modo e estado do LED |
| POST `/api/sessao` | `acao=iniciar`, `pausar` ou `retomar`; transições validadas |
| POST `/api/led` | `modo=ligar`, `desligar` ou `automatico` |
| GET `/api/logs` | Eventos com identificador do boot, sequência e tempo desde o boot |
| GET `/api/resumo` | Último resumo concluído, se persistência implementada |

GET somente consulta. POST altera estado e retorna confirmação aplicada, não apenas recebimento. Início repetido não reinicia a partida. Entradas inválidas retornam erro, sem alterar estado.

Começar com consultas sequenciais a cada 200–500 ms, com timeout e sem requisições sobrepostas. Medir responsividade antes de escolher frequência final. O navegador pode suavizar desenho entre estados, mas não confirmar entregas por conta própria. Se não chegar estado atual, indicar comunicação perdida e suspender a animação de progresso.

## 7. Logs e atuação

Na prévia todos os registros estão marcados SIMULADOR, inclusive o arquivo baixado. Nenhum botão dispara requisição HTTP nesta etapa.

Na versão final, logar no ESP e exibir também na Serial: boot, rede/IP/porta, comandos recebidos e rejeitados, alteração do LED, sensor inválido/recuperado, entregas e término. Não produzir um log para cada consulta de logs. Limitar a memória a 100 registros e expor substituição dos antigos.

RAM perde registros ao reiniciar. Preferências em NVS podem guardar apenas o último resumo ao concluir; não escrever leituras continuamente na flash. A persistência não está implementada na prévia.

LED automático acompanha navegação válida. Teste manual pausa a atividade; Retomar volta ao automático. O estado mostrado é o comando aplicado ao GPIO, não uma medição elétrica do LED. A prova física exige observá-lo acender e apagar.

## 8. Matriz de requisitos

| Requisito do regulamento | Na prévia | Prova necessária no ESP32 |
| --- | --- | --- |
| ESP32 real, seção 4.1 | Não demonstrado | Identificação da placa e firmware gravado |
| Sensor e atuador, 4.2 | Ambos simulados e identificados | Distância física e LED visível |
| ESP32 servidor, 4.3 | Não implementado | Celular conectado diretamente à rede da placa e IP acessível |
| HTTP/TCP/UDP, 4.4 | API planejada; nenhuma rede usada | HTTP na porta 80, GET e POST reais |
| Consulta, 4.5.1 | Controle deslizante | Consulta atualizada do sensor real |
| Comando, 4.5.2 | Botões de LED simulado | POST e LED físico reagindo |
| Estados, 4.5.3 | Painel e falha simulada | Conexão, validade do sensor e saída separados |
| Etapa 3: falhas e carga | Testes de lógica | Wi-Fi, ausência de eco, recuperação e dois clientes |
| GitHub, seção 6 | Pasta e documentação locais | Repositório organizado, nomes/RA, histórico verdadeiro e acesso do professor |
| Relatório, seção 7 | Plano técnico | Texto conforme guia específico do professor |
| Defesa, seção 8 | Código comentado | Cada integrante explica leitura, protocolo, rotas e limites |
| Logs pedidos verbalmente | Registros simulados | Logs originados na placa durante a demonstração |

Aprovar aparência no computador não significa cumprir os requisitos físicos. Os itens permanecem pendentes até a evidência correspondente.

## 9. Etapas e critérios de saída

1. **Prévia local (esta entrega):** jogo completo, controles, pausa, LED, falha, exportação e testes das regras. Avaliar aparência e facilidade de usar o sensor simulado.
2. **Firmware mínimo:** novo sketch, leitura e LED, SoftAP e HTTP. Compilar antes de gravar. Validar GET/POST com cURL e hardware antes de incorporar o jogo.
3. **Regras na placa:** portar estado e transições do simulador para C++. Remover simulador da página de produção. A fonte de estado passa a ser `/api/status`.
4. **Página embarcada:** incorporar CSS/JS/HTML, medir tamanho final, RAM livre, frequência de atualização e latência. Não prometer desempenho pela contagem do código-fonte.
5. **Evidências:** testes em dois clientes, comandos repetidos/inválidos, sensor sem eco, perda/reconexão de rede, reinício, logs cheios. Registrar resultados, firmware e vídeo.
6. **Entrega acadêmica:** consolidar README, integrantes, pinagem, API, relatório e roteiro individual.

Não aumentar complexidade para ocupar recursos do ESP32. Usar margem de memória e processamento para estabilidade do servidor e da leitura. A estética é obtida com desenho procedural leve no cliente.

## 10. Testes da prévia

Automatizados: ausência/presença, falha, pausa/retomada, início duplicado, cinco entregas, conclusão, reinício, LED manual e buffer limitado. Executar `node --test tests/simulador.test.cjs`.

Manuais no navegador: iniciar; segurar para andar; soltar e parar (slider fora da faixa); mudar distância; falha/recuperação; LED manual; retomar; concluir; repetir; baixar log; verificar tela estreita e navegação por teclado. Testar que sair da janela libera o controle pressionado.

O tempo da prévia usa passos limitados e pode desacelerar em abas suspensas. Na placa a simulação do jogo será um loop embarcado independente da aba.

## Referências

- Regulamento original local: `/home/gabrielhenri/Downloads/TDE01-regulamento-tde.pdf`, especialmente seções 4–9 e FAQ 14.
- Pesquisa anterior: `/home/gabrielhenri/projects/MOVA/docs/REIMAGINACAO_ESP32_2026-11-13.md`.
- Espressif, Wi-Fi: https://docs.espressif.com/projects/arduino-esp32/en/latest/api/wifi.html
- Espressif, WebServer: https://github.com/espressif/arduino-esp32/tree/master/libraries/WebServer
- Espressif, Preferences: https://docs.espressif.com/projects/arduino-esp32/en/latest/tutorials/preferences.html

Essas fontes sustentam a arquitetura planejada, não comprovam execução desta versão no ESP32.
