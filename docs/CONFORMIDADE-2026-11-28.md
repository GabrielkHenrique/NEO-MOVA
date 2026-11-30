# NEO MOVA e o regulamento do TDE

Base: [Manual de Conectividade em Sistemas Ciberfísicos](TDE01-regulamento-tde.pdf). Revisão de 28/11/2026. Os pesos são da rubrica do professor, não uma previsão de nota.

| Manual | Exigência | Como o NEO MOVA atende e o que falta comprovar |
|---|---|---|
| §2 | Grupo de 3 a 5, participação de todos em firmware, protocolo e documentação | Nomes completos, RAs e contribuições ainda precisam ser preenchidos. Dupla ou individual requer autorização prévia e expressa, solicitada na primeira semana. Dividir papéis é recomendação. |
| §3 | Problema prático, sensor contínuo, atuador em tempo real e escopo realizável | O jogador usa a perna para comandar Pipo, e o LED dá retorno físico e aceita controle remoto. Falta localizar aprovação do tema final. Mudança de tema requer validação até o fim da etapa 1. |
| §4.1 | ESP32 físico com Wi-Fi | ESP32 identificado e gravado na bancada. Cria a rede local NEO-MOVA. O manual permite Access Point e dispensa internet externa. |
| §4.2 | Ao menos um sensor e um atuador físicos funcionais | HC-SR04 mede distância em TRIG 13/ECHO 26. LED em GPIO 2 aceita ligar, desligar e automático. Antes da atualização a placa contou 386 amostras válidas e cinco transições. Mostrar leitura variando com alvo e observar o LED reagindo ao comando da interface. |
| §§4.3–4.4 | Servidor escutando no ESP32, cliente externo e pelo menos um protocolo aceito | Servidor HTTP na porta 80. O navegador pede a página à própria placa. A bancada de 24/11 registrou respostas reais. HTTP é suficiente entre os protocolos aceitos (HTTP, TCP ou UDP). |
| §4.5 | Consultar dados atualizados, enviar comandos e exibir conexão, sensor e atuador | GET /api/sensor fornece distância, validade e idade. GET /api/status inclui modo e saída do LED. POST /api/led envia comandos. O painel mostra esses estados. A saída comandada é confirmada pelo firmware. A luz emitida se observa na bancada. |
| Etapa 1 | Prova local de sensor e atuador, proposta aprovada, GitHub inicial, diagrama de blocos e materiais | Arquitetura e pinagem estão no README e no guia de hardware. Conferir lista e esquema contra a montagem, aprovação e histórico inicial. |
| Etapa 2 | Wi-Fi, servidor, API definida e validação das rotas | Há contrato da API, registros de GET e POST reais e scripts de bancada. Na defesa usar navegador ou curl na rede da placa. |
| Etapa 3 | Cliente integrado, teste de estresse, falhas, documentação final e defesa presencial | Página web contém jogo, painel, calibração e histórico. Há simulação de falha e recuperação e verificação funcional do jogo. Ensaio prolongado com clientes de rede no firmware final e apresentação ainda precisam de registro. |
| §§6.1–6.3 | GitHub organizado, código documentado, commits frequentes e descritivos de todos | Firmware, cliente, scripts, testes e documentação estão separados. A estrutura de diretórios do manual é recomendada. Conferir publicação da versão final, autoria real e, se privado, acesso do professor antes do prazo. |
| §6.2 | README com título, problema, equipe e RAs, arquitetura, hardware/pinagem, API, instalação, execução e evidência visual | README descreve o projeto, arquitetura, comandos e execução. Há capturas do jogo. Faltam identificações reais e conferir esquema e imagens da montagem final. |
| §7 | Relatório técnico final conforme guia separado do professor | Há PDF explicativo e rascunho. Falta confirmar modelo oficial e completar identificação e resultados finais. |
| §8 | Demonstração ao vivo e defesa individual | Mostrar protótipo físico, distância variando e LED acionado pelo cliente. Cada integrante deve explicar código, protocolo e portas, ruído, falhas, limites do hardware e sua contribuição. |
| §9 | Equipe responsável pelo código e documentação, inclusive com IA | IA pode apoiar estudo, depuração e documentação. Todos devem compreender e explicar o código entregue. Avaliação individual. |

## Demonstração da arquitetura

Alimentar o ESP32 por USB. O firmware inicia o ponto de acesso e o servidor HTTP no boot. Conectar um celular à rede NEO-MOVA e abrir http://192.168.4.1/. A placa hospeda página, API e trilha. O navegador executa jogo e filtro CRT. O PC pode continuar na internet. A URL http://127.0.0.1:8766/ é outra forma de jogar no PC, usando uma ponte local pelo cabo USB.

No painel, mostrar a conexão, aproximar e afastar a perna e consultar o histórico. Conferir a distância em centímetros. Ligar e desligar o LED na interface e mostrar a luz física. Restaurar automático. Apresentar a documentação, os registros de falhas e o histórico de contribuições da equipe.

## Rubrica

Hardware e firmware 25% (componentes funcionais, código organizado e estável). Servidor e protocolos 25% (consultas e atuação pela rede). Cliente 15% (consulta, comando e estado). GitHub 15% (README, organização, autoria e documentação). Apresentação e defesa 20% (protótipo ao vivo e respostas individuais).

[Ensaio HTTP de 24/11](evidencias/2026-11-24/baseline/verificacao-http.json) · [Bancada USB de 27/11](evidencias/2026-11-27-usb/verificacao-real.json) · [Evidências de 28/11](evidencias/2026-11-28/)

## Gravação e reinício de 28/11

A primeira gravação foi interrompida na porta serial. A segunda terminou com hash verificado. Após o reset, a placa respondeu com versão neo-mova-2026-11-28 e http_pronto=true. O computador detectou a rede NEO-MOVA e permaneceu conectado à sua rede habitual. A ponte USB confirmou ligar/desligar e restaurou automático. Na coleta imediata houve 0 leituras válidas em 10 consultas. O acesso HTTP por cliente externo foi demonstrado na versão anterior e ainda precisa ser repetido na versão final.
