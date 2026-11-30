# Experimento de execução nativa do Pipo — SUPERADO

Esta pasta registra uma refação anterior que transferia regras e rasterização para o ESP32 e substituía o Pipo original por um terminal de quadros. A decisão foi revista após leitura do regulamento oficial do TDE: a aplicação cliente pode ser Web, Mobile ou Terminal e o regulamento não exige jogo no ESP32. Para preservar a experiência e as regras do Pipo e atender a arquitetura cliente-servidor requerida, a entrega voltou ao Pipo Web original com o ESP32 atuando como servidor, sensor e atuador.

As evidências deste diretório (framebuffer Indexed4, screenshot sem alvo e teste do renderer) são apenas históricas do experimento; não representam o firmware atual. A implementação atual e a prova na placa estão em [evidências TDE Web](../2026-11-19-tde-web/MANIFESTO.md).
