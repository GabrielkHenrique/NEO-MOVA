# Gravação e teste real — 18/11/2026

Firmware atual do NEO MOVA gravado em `/dev/ttyUSB0`, ESP32-D0WD-V3 rev. 3.1, flash 4 MB. Perfil `esp32:esp32:esp32`, core 3.3.12. Upload a 115200; esptool confirmou hashes dos dados gravados. Fontes e binários exatos estão em `fontes/` e `build/`, identificados por `SHA256SUMS`.

Backup integral anterior: `flash-anterior.bin`, 4.194.304 bytes. A tentativa a 460800 falhou; leitura a 115200 terminou com sucesso. Não foi diagnosticada a causa da falha na velocidade mais alta. O backup contém a flash inteira e pode incluir configurações antigas; manter local.

Teste de software: 20 testes JS e 11 grupos C++ com ASan/UBSan aprovados; quadro inicial C++/JS idêntico byte a byte. Comando: `bash scripts/testar.sh`. Build sem erros, resumo em `compilacao.txt`.

Boot final identificado: `88e976014d6ecbdb`. AP `NEO-MOVA`, HTTP `http://192.168.4.1/`. Captura serial contém trechos repetidos/truncados antes da linha completa do boot; não usada isoladamente para concluir estabilidade. Durante HTTP, boot_id permaneceu igual e uptime avançou normalmente.

GETs reais: página, status, quadro e logs. Foram recebidos 100 quadros de 17.920 bytes e 27 consultas de status concorrentes. Intervalo entre status inicial e final: 14.328 s. Nenhuma falha de envio reportada, sem reboot observado no intervalo.

- Heap livre final: 179444 bytes; mínimo desde boot: 154168 bytes.
- Desenho: média 2960.28 µs; máximo 2981 µs (inclui espera de mutex).
- Quadro HTTP no cliente: média 41.83 ms; máximo 208.87 ms.
- Status HTTP no cliente: média 27.99 ms; máximo 125.25 ms.
- Passos físicos executados: 0; descartados: 0.
- Sensor inválido durante a amostragem; jogo em `pronto`. Não conclui desempenho com física ativa, nem funcionamento elétrico de sensor/LED.

A primeira conexão usou lista Wi-Fi desatualizada e não achou o AP. Após scan explícito, AP detectado e conexão concluída. Rede original restaurada (`restauracao: true`). Scripts usados preservados nesta pasta.

B01 parcialmente evidenciado (página por HTTP); B13 parcialmente evidenciado (100 binários completos). B02/B03/B04 e B10/B11 completos continuam pendentes: falta alvo/sensor válido, observação física, jogo ativo e ensaio prolongado com cliente lento. Não declarar estabilidade prolongada a partir deste teste curto.

Arquitetura e prioridades: [ANALISE-ESP32.md](../../ANALISE-ESP32.md).
