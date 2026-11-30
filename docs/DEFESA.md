# Roteiro de apresentação e defesa — NEO MOVA / Pipo

## Demonstração em 3 minutos

1. Mostre ESP32, HC-SR04 e LED; diga quais ligações foram fisicamente verificadas.
2. Conecte à rede `NEO-MOVA` e abra `http://192.168.4.1/`. Explique: ESP32 é servidor; navegador é cliente.
3. Apresente o Pipo Web original. Mostre uma partida, tela cheia e métricas de jogo.
4. Mostre no DevTools `GET /api/sensor` e `/api/status`; mova o alvo/perna e mostre leitura atualizada.
5. Use `POST /api/led` para ligar/desligar, confira LED real e restaure automático.
6. Termine com build, requisitos atendidos e pendências de teste.

## Diagrama para desenhar na lousa

```text
HC-SR04 → ESP32 (servidor 192.168.4.1:80) ←→ navegador cliente (192.168.4.x)
              └── GPIO / LED                 └── regras e Canvas do Pipo
```

## Explicação de `setup()` e do servidor

- `setup()` configura Serial/GPIO, interrupção do ECHO, SoftAP, HTTP e SPIFFS.
- `WiFi.softAP()` cria a rede `NEO-MOVA`; `WiFi.softAPIP()` imprime o IP do servidor.
- `httpd_start()` inicia HTTP/80 e `httpd_register_uri_handler()` registra as rotas.
- `loop()` dispara o sensor e atualiza estado/LED mesmo se o navegador não fizer polling.
- O navegador inicia GETs e POSTs; a placa recebe e responde.

## Respostas curtas para a banca

**O TDE obriga a Web?** Não exclusivamente. O regulamento lista Web, Mobile ou Terminal. Escolhemos navegador; o HTML do Pipo é o cliente.

**Por que o jogo não está no ESP32?** O TDE exige o ESP32 como servidor e um cliente que consulte dados, envie comandos e mostre estado; não exige hospedar o motor do jogo nele. Preservar as regras do Pipo no navegador também evita manter duas implementações divergentes.

**Como provam que o servidor roda na placa?** A placa cria o AP e serve a página/API. O navegador conecta direto ao IP `192.168.4.1`; `GET /api/status` inclui `origem`, `boot_id` e `uptime_ms`.

**Como a perna chega ao jogo?** A página consulta `/api/sensor`, converte distância válida e chama `window.pipoSensor(mm)`. O próprio Pipo aplica histerese e atualiza a partida.

**O que a resposta de LED prova?** Que o servidor recebeu o comando e reporta o nível GPIO aplicado. A banca também deve ver o LED aceso/apagado fisicamente.

**O projeto está no limite do ESP32?** Não. O firmware atual é um servidor leve. Ocupação de flash/RAM e testes estão em `docs/ANALISE-ESP32.md`; eles não equivalem a percentual de CPU.

**O sensor está comprovado?** A equipe relata validação física anterior. O relatório de bancada deve incluir leitura válida e variação observável; uma resposta `null` sem alvo só prova estado inválido correto.

## Divisão sugerida para 5 integrantes

1. Contexto, proposta e regras do Pipo.
2. HC-SR04, classificação da perna e cuidados elétricos.
3. SoftAP, HTTP, IP do servidor/cliente e rotas.
4. Interface web, integração do sensor e experiência do jogo.
5. LED, métricas, limites, testes e pendências.

Todos devem conseguir explicar a arquitetura completa e suas próprias contribuições reais. Ver o [guia completo](GUIA-COMPLETO.md), a [auditoria](AUDITORIA-TDE.md) e as [evidências](evidencias/2026-11-19-tde-web/MANIFESTO.md).
