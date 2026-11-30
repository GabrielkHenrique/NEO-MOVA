# Dossiê de evidências — NEO MOVA

Este é o ponto de entrada para as evidências do projeto. Os arquivos originais continuam nas pastas datadas; assim, os links dos relatórios e os registros brutos permanecem verificáveis. Veja também o [inventário completo dos arquivos publicados](INVENTARIO.md), o [regulamento](../TDE01-regulamento-tde.pdf) e a [matriz de conformidade](../CONFORMIDADE-2026-11-28.md).

## Como ler as provas

Uma resposta do ESP32 **pela rede Wi-Fi** demonstra o servidor HTTP. Uma resposta **pela ponte USB** demonstra comunicação com a placa, mas não substitui uma requisição de rede feita por um cliente externo. Uma captura **local ou simulada** demonstra a interface e suas regras, não o funcionamento físico do sensor. O campo `led.ligado` confirma o estado comandado pelo firmware; observar a luz na montagem confirma o atuador físico. Cada conclusão abaixo respeita essas diferenças.

## As cinco peças para abrir primeiro na apresentação

| O que mostrar | Arquivo | O que permite afirmar |
|---|---|---|
| Página e API servidas pela placa por Wi-Fi, na versão de 24/11 | [verificacao-http.json](2026-11-24/baseline/verificacao-http.json) e [captura da página](2026-11-24/baseline/pipo-web-esp32.png) | `GET /`, `/api/sensor`, `/api/status`, `/audio.ogg` e três `POST /api/led` responderam pelo IP `192.168.4.1`. O sensor ficou inválido nesse ensaio. |
| Gravação da versão de 28/11 | [upload.log](2026-11-28/upload.log) e [hash](2026-11-28/firmware.sha256) | A gravação foi concluída com verificação de hash após uma primeira tentativa interrompida. |
| Resposta da versão de 28/11 por USB | [verificacao-real.json](2026-11-28/verificacao-real.json) | A placa informou versão `neo-mova-2026-11-28` e `http_pronto:true`; comandos `ligar` e `desligar` foram respondidos pela ponte USB. Dez leituras coletadas foram inválidas. |
| Histórico de leituras válidas na versão anterior | [antes.json](2026-11-28/antes.json) | O contador da placa registrou 386 amostras válidas e cinco transições desde o boot anterior. A leitura naquele instante era inválida; o arquivo não traz a sequência das distâncias válidas. |
| Interface e falhas ensaiadas em navegador | [resultado de 27/11](2026-11-27-interface/resultado.json) e [captura](2026-11-27-interface/previa-interface.png) | A prévia simulada passou nos casos de tela pequena, timeout, erro HTTP e recuperação. É teste de software, sem prova física. |

## Matriz rápida por requisito do TDE

| Requisito | Evidência principal | Situação que se pode defender |
|---|---|---|
| ESP32 com Wi-Fi | [manifesto de 19/11](2026-11-19-tde-web/MANIFESTO.md), [HTTP de 24/11](2026-11-24/baseline/verificacao-http.json), [rede detectada em 28/11](2026-11-28/rede.txt) | A placa já criou o AP `NEO-MOVA` e respondeu HTTP em bancada. O arquivo `rede.txt` isolado só registra o nome da rede detectada. |
| ESP32 como servidor ativo | [respostas HTTP reais](2026-11-24/baseline/verificacao-http.json), [código do servidor](../../firmware/neo_mova/neo_mova.ino) | Houve cliente externo acessando o ESP32 em versão anterior; no código atual, `setup()` chama `iniciarServidorHttp()` e `httpd_start()`. Repetir o acesso direto na versão final. |
| Consulta de sensor pela rede | [GET de 24/11](2026-11-24/baseline/verificacao-http.json), [contadores anteriores](2026-11-28/antes.json) | A rota respondeu, porém a amostra do ensaio HTTP era inválida. Há contagem histórica de leituras válidas, sem série de distâncias anexada. Falta registro final com alvo no feixe via Wi-Fi. |
| Comando de atuador pela rede | [POSTs de 24/11](2026-11-24/baseline/verificacao-http.json), [painel da placa](2026-11-19-tde-web/pipo-web-esp32.png) | Os três modos tiveram resposta HTTP 200 e o estado comandado mudou. Falta foto ou vídeo que mostre o LED físico acendendo durante o comando. |
| Cliente web e estado | [captura servida pela placa](2026-11-24/baseline/pipo-web-esp32.png), [ensaio de interface](2026-11-27-interface/resultado.json) | A placa entregou a página e o navegador exibiu o painel. A interação de jogo com leitura real precisa de registro específico. |
| Compilação e gravação | [build de 28/11](2026-11-28/build.log), [upload de 28/11](2026-11-28/upload.log) | Firmware final compilado e gravado; a resposta USB confirma que a versão de 28/11 iniciou. |
| Testes de falha e estabilidade | [teste de interface](2026-11-27-interface/resultado.json), [ensaio HTTP curto de 18/11](2026-11-18/MANIFESTO.md) | Há recuperação simulada de falha e um ensaio curto real de rede em firmware antigo. Não há ensaio prolongado da versão final com sensor e vários clientes. |

## Linha do tempo dos pacotes

| Data e pasta | Natureza | Conteúdo principal |
|---|---|---|
| [15/11](2026-11-15/) | Software local e identificação da placa | Testes, compilação, capturas de prévia e chip/flash ID. [Manifesto](2026-11-15/MANIFESTO.md). Nenhum upload ocorreu nesse dia. |
| [18/11](2026-11-18/) | Placa real, firmware antigo | Upload, boot, HTTP e ensaio curto de 100 quadros. [Manifesto](2026-11-18/MANIFESTO.md). O jogo ainda seguia arquitetura anterior. |
| [19/11 — migração nativa](2026-11-19-migracao-pipo/) | Experimento antigo, depois superado | Jogo rasterizado no ESP32. [Manifesto](2026-11-19-migracao-pipo/MANIFESTO.md) e [aviso](2026-11-19-migracao-pipo/SUPERADO.md). Não representa a arquitetura final Pipo Web. |
| [19/11 — Pipo](2026-11-19-pipo/) | Placa real e capturas locais | Pipo servido por HTTP, áudio e API; capturas de gameplay local são ilustrativas. [Manifesto](2026-11-19-pipo/MANIFESTO.md). |
| [19/11 — TDE Web](2026-11-19-tde-web/) | Placa real por Wi-Fi | Página original, áudio, sensor sem eco, status e três comandos de LED. [Manifesto](2026-11-19-tde-web/MANIFESTO.md). |
| [24/11 — navegador](2026-11-24-browser/) | Simulação de interface | Telas e teste de erro/recuperação. [Resultado](2026-11-24-browser/resultado.json). |
| [24/11 — bancada](2026-11-24/) | Placa real por Wi-Fi | Cópia de segurança local, resposta HTTP e captura da página servida. [Resultado](2026-11-24/baseline/verificacao-http.json). |
| [27/11 — interface](2026-11-27-interface/) | Simulação de interface | Responsividade, timeout e recuperação. [Resultado](2026-11-27-interface/resultado.json). |
| [27/11 — USB](2026-11-27-usb/) | Placa real via cabo | Upload, status, comandos e captura do navegador pela ponte. [Resultado](2026-11-27-usb/verificacao-real.json). |
| [28/11](2026-11-28/) | Firmware final na placa via USB | Build, upload verificado, status e comandos por USB. [Resultado](2026-11-28/verificacao-real.json). |

## O que falta registrar para fechar a demonstração da versão final

1. Conectar um **celular** ao AP `NEO-MOVA` e salvar respostas de `http://192.168.4.1/api/status` e da página inicial, com a versão `neo-mova-2026-11-28`.
2. Colocar a perna ou um alvo diante do HC-SR04, registrar uma sequência de distâncias **válidas** em `/api/sensor` e filmar o Pipo reagindo. Anotar a distância e o limite de calibração usado.
3. Enviar `POST /api/led` pelo cliente Wi-Fi e filmar a luz física ligando e desligando, mostrando também a resposta do painel.
4. Registrar a montagem, pinos e adaptação do ECHO para 3,3 V em foto/esquema; completar nomes, RAs, contribuições e relatório no modelo oficial.

Esses pontos são tarefas de bancada. Os arquivos atuais não devem ser apresentados como se já comprovassem a sequência final completa.

## Publicação

O GitHub contém fontes, capturas, JSONs e logs de estudo. Saídas de compilação, cópias integrais de flash e outros binários brutos foram mantidos apenas na máquina local por tamanho e por poderem conter estado antigo da placa. Por isso, alguns manifestos históricos mencionam arquivos que não aparecem na versão publicada. Consulte o [inventário](INVENTARIO.md) para saber exatamente o que está no repositório.
