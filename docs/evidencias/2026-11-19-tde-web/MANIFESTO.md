# Evidências da versão Pipo Web + ESP32

Ensaio realizado em 19/11/2026 na placa conectada ao computador. O firmware `neo-mova-web-1` já estava gravado no ESP32-D0WD-V3 rev. 3.1. A placa criou o AP `NEO-MOVA`; o notebook conectou ao endereço `192.168.4.1`, sem servidor de desenvolvimento no computador. O Wi-Fi anterior foi restaurado ao final.

## Resultados observados

- `GET /`: HTTP 200, 92.758 bytes; conteúdo igual byte a byte a `pipo-entrega-gelada-final.html`.
- `GET /audio.ogg`: HTTP 200, 1.022.632 bytes, cabeçalho Ogg válido e tipo `audio/ogg`.
- `GET /api/status`: HTTP 200; JSON identifica `origem: ESP32`, `boot_id`, uptime, heap, amostras e estado de LED.
- `GET /api/sensor`: HTTP 200. Nesta rodada retornou `valido:false` e `distancia_cm:null`; nenhum alvo/eco válido foi observado durante a coleta. Isso não demonstra funcionamento físico do sensor nesta rodada.
- `POST /api/led`: `ligar`, `desligar` e `automatico` retornaram HTTP 200 e estados correspondentes. A resposta confirma o GPIO aplicado, não uma medição óptica do LED físico.
- Captura Chromium headless em 1280×1500, acessando a URL servida pela placa. Ela mostra o menu do Pipo e o painel real de conexão/telemetria. O jogo não foi iniciado durante a captura.
- A conexão Wi-Fi usada antes do ensaio foi restaurada.

## Arquivos

- `pipo-web-esp32.png`: página carregada pelo ESP32 (menu + painel de bancada).
- `pipo-servido.html`: cópia da resposta `GET /`, comparável ao HTML original.
- `audio-servido.ogg`: resposta `GET /audio.ogg`.
- `verificacao-http.json`: respostas, códigos HTTP, latências e resultado da restauração Wi-Fi.

## Limites desta evidência

Este ensaio prova que a placa serviu a página original, o arquivo de áudio e a API, e recebeu os comandos do LED. Não prova leitura válida do HC-SR04, atuação óptica do LED, partida completa jogada pelo sensor, estabilidade prolongada, carga concorrente ou limite de CPU. Esses pontos precisam de demonstração/ensaio separado com alvo no campo do HC-SR04 e inspeção do LED montado.

O regulamento TDE01 permite cliente Web, Mobile ou Terminal e exige o ESP32 como servidor ativo. A arquitetura preserva o Pipo Web e executa no ESP32 o servidor, a aquisição de sensor, a API e o comando do atuador.
