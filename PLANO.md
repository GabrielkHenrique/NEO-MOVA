# NEO MOVA — plano retrô com processamento concentrado no ESP32

Plano histórico de 13/11/2026. **Atualização de 15/11:** firmware e cliente implementados/compilados; gravação e validação física pendentes. Os itens abaixo registram o planejamento original. Estado efetivo em README.md, docs/API.md e VALIDACAO.md. A implementação usa uma tarefa HTTP do ESP-IDF separada do loop para preservar aquisição e física durante envio; não adiciona ocupação artificial.

## Decisão

Substituir o passeio do barco por um quebra-blocos de quatro cores: uma evolução simples do Pong. Concentrar no ESP32 tanto as decisões quanto a rasterização do jogo. O navegador não será o motor do jogo: receberá quadros prontos e será o terminal de entrada e apresentação.

O pedido é fazer a placa realizar o máximo de trabalho útil, mantendo código compreensível. Não adicionar ocupação artificial de CPU. A interface precisa continuar respondendo a comandos e leituras mesmo durante a geração e transmissão dos quadros.

A versão do barco fica preservada em `arquivo/correio-das-aguas/`. O MOVA original permanece em outra pasta.

## O que está pronto na simulação

- 24 blocos, três vidas, pontuação e combo limitado a 5×.
- Distância de 10 a 60 cm mapeada à posição da raquete. Sensor inválido congela o jogo; valores válidos fora dessa faixa saturam a posição no extremo.
- Movimento em passos fixos de 10 ms, reflexões nas paredes, colisões com blocos e raquete.
- Ângulo de saída conforme ponto de impacto, velocidade progressiva limitada, saque de um segundo após perder uma bola.
- Pausa, retomada, vitória, derrota e reinício; início duplicado não apaga partida.
- LED simulado automático pulsando nas colisões e comandos manuais separados.
- Buffer de 100 eventos marcados SIMULADOR e exportação.
- Rasterização por software de 320 × 224 pixels em quatro cores.

Nesta etapa tudo executa no computador. Nada disso comprova integração com sensor, rede, CPU ou memória físicos.

## Divisão final de responsabilidades

| Função | ESP32 final | Navegador final |
| --- | --- | --- |
| Capturar eco e converter em distância | Sim | Não |
| Validar/filtrar e mapear distância à raquete | Sim | Não |
| Avançar tempo e física | Sim | Não |
| Detectar colisões e decidir pontos/vidas | Sim | Não |
| Controlar saque, pausa e fim de jogo | Sim | Envia comandos e mostra resposta |
| Desenhar bordas, blocos, bola e raquete | Sim, em framebuffer | Não conhece essas formas |
| Mostrar quadro | Entrega bytes | Expande paleta e amplia pixels |
| Guardar eventos e produzir resumo | Sim | Consulta e baixa |
| Alterar LED | Sim, GPIO | Envia comando remoto |
| Hospedar HTML/CSS/JS e API | Sim | Carrega a interface da placa |
| Medir tempo de processamento e memória | Sim | Mostra valores recebidos |

O cliente ainda precisa processar a apresentação, como qualquer navegador: converter os índices de cor em RGBA e usar Canvas. Isso não inclui regras, física ou construção da cena. Não afirmar que o navegador executa literalmente zero processamento.

## Formato gráfico e orçamento inicial

320 × 224 = 71.680 pixels. Quatro cores exigem 2 bits/pixel. Cada byte armazena quatro pixels, primeiro nos bits 7–6, depois 5–4, 3–2 e 1–0. O produtor reutiliza um buffer de **17.920 bytes**.

A proposta inicial é manter um buffer, uma bola, um vetor fixo de 24 blocos e logs limitados. O quadro final pode ser enviado como `application/octet-stream`, sem base64, imagens PNG/JPEG ou compressão elaborada. A paleta fixa fica compartilhada com o cliente.

| Meta gráfica | Dados brutos por segundo, sem cabeçalhos |
| --- | --- |
| 10 quadros/s | 179.200 bytes/s |
| 15 quadros/s | 268.800 bytes/s |
| 20 quadros/s | 358.400 bytes/s |

Esses números são contas do formato, não resultados medidos. Um buffer duplo consumiria 35.840 bytes; usar somente se medições e a forma de envio justificarem. Confirmar placa, flash e partições reais antes de prometer capacidade.

A prévia desenha até 20 quadros/s e usa física a 100 passos/s de tempo simulado. Essas frequências não são a frequência de aquisição do HC-SR04 nem garantias de tempo real. A latência do sensor e da rede pode exigir bola mais lenta ou raquete maior no teste físico.

## Firmware simples proposto

```text
firmware/neo_mova/
  neo_mova.ino   # setup/loop, sensor, Wi-Fi, HTTP, LED e registros
  jogo.h        # estado, passo da física, colisões e transições
  video.h       # pixels de 2 bits e retângulos no framebuffer
  pagina.h      # recursos estáticos da página embarcados
```

Quatro arquivos curtos por responsabilidade, sem engines, classes próprias ou tarefas adicionais na primeira tentativa. Nomes e comentários em português. Bibliotecas de rede do core ESP32; adicionar persistência apenas depois do núcleo funcionar.

O núcleo atual facilita a tradução para C++: estruturas fixas, limites explícitos e funções de estado. Não levar o JavaScript do simulador para executar na placa. Traduzir suas regras; remover esse simulador da página de produção.

## Loop e limites de tempo

1. Capturar e validar nova amostra quando disponível.
2. Atualizar a posição da raquete apenas com dado válido e recente.
3. Executar passo de física de 10 ms quando vencer o intervalo.
4. Atualizar pulso do LED, sem `delay()`.
5. Gerar quadro na frequência gráfica configurada.
6. Atender comandos, estado e quadro pela rede.
7. Registrar eventos e métricas agregadas, sem imprimir a cada pixel.

Medir bloqueios reais do servidor e da aquisição. Uma leitura com `pulseIn` bloqueante ou um envio HTTP longo pode comprometer o passo de 10 ms. Não declarar atendimento em tempo real só porque o código usa `millis()`.

Se necessário, capturar as bordas do ECHO por interrupção curta (apenas tempos e flag) e consumir o resultado no loop. Não colocar rede, desenho ou logs na interrupção. Começar o envio de quadros em frequência baixa; limitar clientes de vídeo e requisições pendentes. Caso a implementação síncrona não mantenha a resposta necessária, adaptar o envio sem mudar as regras do jogo.

Prioridade: sensor e comandos responsivos. Reduzir a taxa de quadros antes de aceitar comandos atrasados. Não acumular quadros velhos em fila; servir o quadro disponível mais recente. A física não deve parar quando uma aba deixar de pedir imagens.

## API final proposta

| Método/rota | Função no ESP32 |
| --- | --- |
| GET `/` | Página local embarcada |
| GET `/api/quadro` | 17.920 bytes, versão do formato e sequência em cabeçalhos; sem cache |
| GET `/api/status` | Distância, validade/idade, fase, pontuação, vidas, LED, versão e métricas |
| POST `/api/sessao` | Iniciar, pausar e retomar com validação de transição |
| POST `/api/led` | Ligar, desligar, automático; confirmação do GPIO aplicado |
| GET `/api/logs` | Eventos originados no ESP, sequência e identificador do boot |

Somente uma requisição de quadro por cliente em voo, com timeout. Se falhar, marcar quadro antigo e parar de apresentá-lo como atual. Não inventar movimento entre quadros. Comandos devem ser confirmados pelo servidor. GET não altera sessão nem atuador. Inicialmente demonstrar um cliente de vídeo; outro pode consultar estado e comandar o LED para testar concorrência.

A versão simulada não implementa essas rotas. Não exibir códigos HTTP falsos ou IP fictício como conexão real.

## Medir em vez de dizer “no talo”

No ESP, coletar com temporizador:

- Tempo de leitura/tratamento, passo de física e desenho por quadro (µs).
- Duração do atendimento/transmissão e tempo entre passos de física.
- Número de passos atrasados, quadros gerados/entregues e falhas de envio.
- RAM livre e mínimo observado; tamanho final da flash usada.
- Resposta a comandos durante jogo e durante leitura inválida.

Agregar média/máximo por janela e exibir no painel. Separar tempo medido de trecho do programa de utilização total da CPU: não chamar uma soma de tempos do loop de porcentagem exata de CPU, porque rede/RTOS também executam trabalho.

Escolher 10, 15 ou 20 quadros/s com base nesses testes. O objetivo é provar a placa lendo, calculando, desenhando, atuando e servindo rede simultaneamente, com margem para falhas.

## Reaproveitamento e hardware

Reaproveitar ESP32, HC-SR04, LED e conceitos do firmware HTTP anterior. Pinagem reportada: TRIG13, ECHO26, LED2. Confirmar modelo do sensor, divisor/conversor de nível, GND comum e alimentação antes de energizar; ECHO de 5 V não vai diretamente ao GPIO.

Não usar câmera, Python, banco, ponte WebSocket nem jogos antigos no fluxo final. O controle de movimento do HC-SR04 será somente unidimensional; não atribuir lateralidade, força ou resultado clínico.

## Requisitos e evidências

| Exigência | Demonstração final |
| --- | --- |
| ESP32 + sensor + atuador | Placa identificada, distância real e LED físico visível |
| Servidor ESP32 e HTTP | Cliente conectado diretamente ao IP da placa, GET e POST |
| Consulta de sensor | Distância atual, validade e idade, sem depender do jogo |
| Atuação remota | Ligar/Desligar por POST e observar LED físico e log |
| Estados claros | Rede, sensor e LED separados |
| Logs solicitados | Boot, falha/recuperação, comandos, GPIO e partida originados no ESP |
| Processamento na placa | Estado e quadros produzidos no ESP, métricas medidas |
| Tratamento de falhas/carga | Sem eco, queda Wi-Fi, cliente lento, comandos inválidos, buffer cheio |
| Documentação e defesa | README, pinagem, API, nomes/RA, commits reais, relatório e domínio individual |

Logs detalhados em RAM são voláteis. Se guardar recorde ou último resumo em NVS, escrever no término da partida; não salvar cada quadro. Medição de CPU e persistência ainda não implementadas.

## Ordem de execução

1. Validar a nova prévia no computador: movimento, colisões, dificuldade e estética.
2. Portar motor e rasterizador para C++ e compilar. Testar regras equivalentes antes do hardware.
3. Implementar sensor, LED, SoftAP e API de estado/comando. Testar diretamente.
4. Incorporar página e rota de quadro; retirar simulador do cliente final.
5. Medir carga e latência, ajustar aquisição, velocidade da bola e taxa de vídeo.
6. Registrar vídeo e logs de bancada; concluir documentação e defesa.

Referência normativa: `/home/gabrielhenri/Downloads/TDE01-regulamento-tde.pdf`. Este plano não substitui os critérios de documentação, relatório, participação e demonstração física do regulamento.
