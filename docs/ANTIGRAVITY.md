# Implementação do NEO MOVA — passagem para o Antigravity

Preparado em 15/11/2026 como especificação de passagem. **Atualização: o usuário revogou a reserva ao Antigravity e autorizou implementação/compilação nesta sessão.** Firmware e cliente agora existem e o build foi aprovado. O texto abaixo preserva o plano original, não o estado atual. Consulte [API.md](API.md), [HARDWARE.md](HARDWARE.md) e [VALIDACAO.md](../VALIDACAO.md) para contrato e evidências efetivos. Gravação e bancada física aguardam confirmação da montagem.

**Nota de versão:** os trechos seguintes são registro histórico do MOVA/quebra-blocos. Para Pipo gravado em 19/11/2026, o formato anterior Indexed2 de 17.920 bytes foi substituído pelo quadro Indexed4 de 35.840 bytes. A documentação vigente é [API](API.md), [migração Pipo](PORTA-PIPO-ESP32.md) e [evidências da migração](evidencias/2026-11-19-migracao-pipo/MANIFESTO.md).

## Pedido pronto para usar

> Trabalhe em /home/gabrielhenri/projects/NEO-MOVA. Leia README.md, PLANO.md, docs/GUIA-REQUISITOS.md, este arquivo e docs/VALIDACAO-BANCADA.md. Implemente e compile a versão embarcada do quebra-blocos. Preserve a prévia simulada e o MOVA original. Faça o ESP32 ler o HC-SR04, controlar o LED, executar as regras, gerar os pixels e hospedar a página e a API HTTP. O cliente final apenas apresenta quadros/estados e envia comandos. Primeiro comprove consulta de sensor e atuação remota, depois integre jogo e vídeo. Verifique placa, pinagem e ambiente reais, teste e registre resultados sem confundir simulação com bancada. Atualize o guia por requisito com evidências reais e liste tudo que ainda depende da equipe.

## Fontes e preservação

- `simulador.js`: regras puras de referência. `cenario.js`: rasterizador e apresentador.
- `tests/`: 8 testes do motor, 5 da página com substitutos DOM/Canvas e 2 do quadro.
- `pagina.js`: controles da prévia, ainda não cliente HTTP.
- `arquivo/correio-das-aguas/`: versão anterior preservada.
- `../MOVA/`: referência histórica somente; ler as instruções locais caso seja necessário trabalhar lá. Não sobrescrever o firmware antigo para implementar o Neo Mova.
- Manter a prévia identificada como SIMULADOR e criar cliente de produção separado. Não oferecer fallback silencioso para dados simulados quando a placa falhar.

## Sequência de implementação

1. Inspecionar ferramentas, versões, modelo da placa, porta e montagem. Anotar FQBN real; não presumir que toda placa é ESP32 genérica. Conferir pinagem reportada TRIG13, ECHO26, LED2 e polaridade do LED. O esquema definitivo deve refletir a montagem observada, incluindo adequação de tensão do ECHO e GND comum.
2. Criar `firmware/neo_mova/` com `neo_mova.ino`, `jogo.h`, `video.h`, `pagina.h`; separar fonte do cliente em `cliente/`. Documentar geração do cabeçalho da página sem dependências externas em execução.
3. Portar regras para estruturas fixas em C++; reproduzir os casos significativos dos testes JS em teste nativo. Evitar dependência de Arduino no núcleo para permitir testes sem placa.
4. Implementar sensor com validade e idade, LED e servidor HTTP. Iniciar com endpoints de estado e LED. Compilar e verificar antes de incluir vídeo.
5. Implementar rasterizador de 2 bits e transmissão de quadro consistente. Preservar um snapshot durante o envio: não modificar o buffer que está sendo transmitido. Medir se um buffer basta; só usar dois se necessário e couber.
6. Integrar cliente: mesma origem da página servida pelo ESP, comandos confirmados, falha de rede explícita, uma requisição de vídeo em voo, timeout e descarte de quadros incompletos.
7. Rodar testes e compilação, gravar na placa acessível e executar bancada com participação do usuário nas ações físicas. Registrar qualquer limitação de acesso ou teste não executado.
8. Atualizar README, pinagem, contrato, guia e evidências; documentar versões, comandos exatos e limitações restantes.

Comandos de descoberta sugeridos (não executados nesta preparação): `arduino-cli version`, `arduino-cli core list`, `arduino-cli board list`. Depois de confirmar placa e criar o sketch, compilar com `arduino-cli compile --fqbn <FQBN_CONFIRMADO> firmware/neo_mova`. Substituir o marcador antes de executar. Registrar saída completa e consumo de flash/RAM, inclusive falhas. Compilação não comprova funcionamento físico.

## Contrato HTTP proposto, versão 1

Escolha de projeto para implementar e testar, não API existente. HTTP na porta 80, com IP real informado no serial; SoftAP permitido. Página e API na mesma origem. Sem CORS aberto desnecessário. JSON nos comandos e respostas de estado; cache desativado para dados vivos.

| Método e rota | Entrada | Resposta esperada |
| --- | --- | --- |
| GET / | Nenhuma | HTML e recursos locais do cliente final |
| GET /api/status | Nenhuma | 200 JSON com estado real |
| POST /api/sessao | `{"acao":"iniciar"}`, `pausar` ou `retomar` | 200 com estado aplicado; 409 para transição impossível |
| POST /api/led | `{"modo":"ligar"}`, `desligar` ou `automatico` | 200 com estado aplicado e modo |
| GET /api/quadro | Nenhuma | 200 application/octet-stream, exatamente 17.920 bytes |
| GET /api/logs | Nenhuma | 200 JSON com boot_id, sequência inicial/final, descartados e eventos |

Erros propostos: 400 para JSON inválido, campo obrigatório ausente ou valor desconhecido; 413 para corpo acima do limite documentado; 415 para tipo de conteúdo incompatível; 404 para rota inexistente; 405 para método errado com cabeçalho Allow. Validar antes de alterar o estado. Limitar corpo e buffers. GET nunca altera sessão/atuador.

Status mínimo: `versao`, `origem: "ESP32"`, `boot_id`, `uptime_ms`, `sensor: {distancia_cm, valido, idade_ms}`, `jogo: {fase, pontos, vidas, combo}`, `led: {modo, ligado}`, `video: {sequencia, formato}`, `metricas`. Distância inválida deve ser null; idade sem amostra também pode ser null, com semântica documentada. Fixar e documentar limiar de amostra vencida com base na aquisição. Conexão percebida pelo navegador depende de respostas recentes, não apenas de um campo enviado pela placa.

Quadro: formato `indexed2-320x224-v1`, quatro pixels por byte dos bits mais altos aos menores. Cabeçalhos propostos: `X-Quadro-Sequencia`, `X-Quadro-Formato` e `X-Boot-Id`. Paleta RGB: (8,17,13), (48,67,40), (197,237,121), (245,161,95). Cliente rejeita tamanho/formato incorreto e sinaliza imagem antiga em falha. Nova inicialização invalida sequências anteriores.

Log: buffer circular limitado a 100 eventos com sequência, uptime, origem, tipo e mensagem; informar descarte. Gerar eventos de boot, comando aceito/rejeitado, transição de sensor, saída LED e sessão. Não registrar cada consulta ou pixel sem limite. Logs voláteis, sem promessa de persistência.

## Regras a preservar

- Tela 320 × 224; 24 blocos (3 × 8); raquete de 48 pixels; bola raio 3; três vidas.
- Sensor: a prévia aceita 2–400 cm, mas a faixa real deve ser validada; controle 10–60 cm saturado nos extremos. Ausência/expiração da amostra congela física e preserva vidas.
- Passo físico de 10 ms; não confundir com período do HC-SR04. Limitar recuperação de atraso e contabilizar atrasos, evitando laço interminável.
- Saque de um segundo; colisão com a raquete somente descendo pelo topo; ângulo depende do impacto; velocidade limitada a 155 pixels/s na referência.
- Pontos por bloco: 10 × min(combo, 5); rebatida reinicia combo. Destruir 24 conclui; perder três bolas encerra.
- Fases: pronto, jogando, pausado, concluido, perdeu. Iniciar só em pronto/concluido/perdeu; pausar só jogando; retomar só pausado. Início repetido preserva partida.
- LED automático pulsa 120 ms nas colisões. Comando manual pausa partida em andamento; retomar devolve modo automático. Automático sozinho não retoma partida.
- Produção não recebe posição da raquete do mouse: controle real vem do sensor. Preservar mouse/teclado de movimento somente na prévia.
- Não depender de GET de vídeo para avançar física. Se a aba perder foco, o cliente pode solicitar pausa, mas só mostrar pausa confirmada. Desconexão deve exibir estado desconhecido, sem fingir que a placa pausou.

## Critério de conclusão

Motor e vídeo portados/testados; build real aprovado; sensor/LED/HTTP funcionais; cliente sem motor simulado; bancada documentada; guia rastreável para a versão gravada. Se não houver acesso ao hardware, entregar build e documentos, marcando os testes físicos como pendentes. Não fabricar commits de integrantes, aprovação de tema, medições ou resultados de demonstração.

## Revisão posterior da prévia em 15/11/2026

Foram polidos foco, teclado, alvos de toque, estados acessíveis e mensagens. A suíte agora tem 15 casos aprovados. Preservar essas melhorias ao construir o cliente HTTP. Abertura do Chromium falhou por restrição de sockets; realizar inspeção desktop/celular no ambiente com acesso antes de declarar layout validado. Ler também RELATORIO-RASCUNHO.md e DEFESA.md e atualizar os trechos planejados conforme o firmware final.
# Snapshot do desenho legado

Este documento registra o contrato inicial do servidor MOVA/quebra-blocos e antecede a migração do Pipo. O formato 2 bpp, tamanho 17.920 bytes, campos e fluxo abaixo são históricos. Para a versão Pipo gravada em 19/11/2026, usar [API atual](API.md), [migração](PORTA-PIPO-ESP32.md) e [evidências de hardware](evidencias/2026-11-19-migracao-pipo/MANIFESTO.md), que descrevem quadro Indexed4 de 35.840 bytes.

