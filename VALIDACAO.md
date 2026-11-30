# Validação — implementação de 15/11/2026

**Software implementado e compilado. Sem gravação ou teste físico do NEO MOVA.** A reserva anterior ao Antigravity foi revogada pelo usuário. A prévia foi preservada; o projeto MOVA e a versão arquivada do barco não foram editados.

## Resultados executados

| Verificação | Resultado e limite |
| --- | --- |
| Prévia JS | 15 testes originais aprovados |
| Cliente HTTP JS | 5 testes aprovados: status, quadro, erro HTTP, cache e timeout durante corpo |
| Núcleo C++ | 11 grupos aprovados com AddressSanitizer/UBSan, avisos tratados como erros |
| Paridade gráfica | Quadro inicial de 17.920 bytes idêntico em C++ e JS |
| Compilação ESP32 | Aprovada com core 3.3.12, FQBN `esp32:esp32:esp32`, `--warnings all` |
| Chromium | Prévia e cliente em 1280 × 1000 e 390 × 844; capturas inspecionadas; sem overflow horizontal no viewport móvel |
| Cliente contra HTTP fictício | Início, LED manual/pausa, retomada, sensor inválido, quadro incompleto, comando rejeitado, desconexão, novo boot e pausa por blur aprovados; máximo de um vídeo em voo; sem erros JavaScript |
| Descoberta serial | Funcionou; inicialmente só ttyS4, depois ttyUSB0/CP2102 |
| Chip/flash | ESP32-D0WD-V3 rev. 3.1, flash de 4 MB; consultas esptool, sem escrita de flash |

A interface fictícia não testa o servidor ESP-IDF em execução nem GPIO. Os testes nativos verificam regras e parser, mas não temporização elétrica. Viewport móvel no Chromium desktop não é um telefone real nem certificação de acessibilidade. Leitor de tela, toque real, latência de rede e carga de múltiplos clientes permanecem pendentes.

## Compilação

Comando: `bash scripts/compilar.sh --output-dir /tmp/neo-mova-build`.

- Programa: **957.544 bytes**, 73% de uma partição de 1.310.720 bytes.
- Globais: **76.920 bytes**, 23% de 327.680; saldo estático informado: 250.760 bytes.
- Nenhum aviso na saída final. A primeira tentativa falhou na conversão de `HTTP_ANY` para enum; corrigido com conversão explícita. Saída da falha preservada.
- Estes números não são heap disponível durante Wi-Fi nem desempenho. Instrumentação existe, mas ainda não há métricas de execução na placa.
- Binários do build ficam em `docs/evidencias/2026-11-15/build/`; perfil e fontes identificados no manifesto. Não gravar sem conferir montagem e placa.

## Hardware e bloqueio físico

`esptool chip-id` comunicou com o chip; usou auxiliar em RAM e reset via RTS, sem gravar flash. A primeira leitura alertou sobre cristal (15,55 MHz medidos / normalização 26 MHz). Segunda consulta `--no-stub flash-id` reportou 40 MHz sem alerta, flash 4 MB e tensão de flash 3,3 V. Guardadas ambas as saídas. O modelo comercial da placa, TRIG13/ECHO26, divisor de tensão, GND e LED2/polaridade aguardam confirmação física solicitada ao usuário. Não foi feita gravação, pois essa conferência é condição explícita do pedido.

B01–B14 continuam pendentes na placa. Sensor, LED, HTTP real, Wi-Fi, CPU, heap, taxa de quadros e latência não foram declarados funcionais. O script `scripts/testar-http.py` está preparado para coleta após gravação, mas não foi executado contra a placa.

## Evidências e reprodução

[Pasta e manifesto](docs/evidencias/2026-11-15/MANIFESTO.md), com hashes das fontes e dos artefatos:

- `compilacao.log` e `compilacao-tentativa-1.log`.
- `testes.log` e `navegador.log`.
- `chip-id.log`, `flash-id.log` e `ambiente.log`.
- `previa-desktop.png` e `previa-mobile.png`: capturas reais da simulação no Chromium.
- `cliente-*-fixture.png`: cliente em navegador real recebendo HTTP fictício, identificado na própria imagem.

```bash
bash scripts/testar.sh
bash scripts/compilar.sh
NEO_PLAYWRIGHT=/tmp/neo-mova-browser/node_modules/playwright node tests/navegador.cjs
```

Playwright usado apenas em teste, instalado com `npm install --prefix /tmp/neo-mova-browser playwright`; execução final do cliente/ESP32 não depende dele. Testes de navegador regravam suas capturas; criar nova pasta de evidências para nova revisão que deva preservar esta execução.

## Revisões anteriores

13/11: 8 testes do motor, 2 da página e 2 do rasterizador aprovados. 15/11, antes desta implementação: página ampliada para 5 testes, total de 15. As tentativas antigas de Chromium falharam com `Operation not permitted`; essa restrição não ocorreu nesta sessão. A imagem antiga `previa-pixels.png` continua sendo saída direta do rasterizador, não screenshot ou prova física.

A inspeção visual atual identificou uma junção de palavras em título da prévia no viewport móvel; foi inserido apenas um espaço após `<br>`. Motor, estilos, controles e arquivos arquivados da prévia permaneceram preservados. O resumo dos hashes anteriores está em `antes.json`.
