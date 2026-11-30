# Pipo Web e o servidor ESP32

## O que o TDE exige

O regulamento aceita cliente Web, Mobile ou Terminal e exige que o ESP32 funcione como servidor ativo, publique dados do sensor, receba comandos de atuador e permita visualizar o estado. Não exige que o motor do jogo execute no microcontrolador. O Pipo Web original atende a parte de cliente e preserva regras/experiência; o ESP32 cumpre aquisição, API e GPIO.

## Arquitetura

```text
HC-SR04 ──> ESP32 (AP NEO-MOVA, servidor HTTP/80, leitura e LED)
                         ↕ Wi-Fi local / HTTP
             navegador cliente: Pipo original
             regras, Canvas, áudio e métricas de jogo
```

- Servidor: ESP32 em `192.168.4.1:80`.
- Cliente: navegador no celular/computador, normalmente outro IP `192.168.4.x`.
- `GET /` carrega o Pipo embarcado; `GET /api/sensor` entrega a leitura física ao cliente; `GET /api/status` mostra estado da bancada; `POST /api/led` comanda LED.
- O jogo chama `window.pipoSensor(mm)` com distâncias recebidas e mantém os seus filtros e regras na página original.

## Passos para demonstração

1. Conectar o telefone/computador à rede `NEO-MOVA` e abrir `http://192.168.4.1/`.
2. Mostrar o Pipo original, menu, modos, tela cheia/CRT e métricas do próprio jogo.
3. Mostrar no DevTools (Network) as requisições GET para sensor/status; mover a perna/alvo e apontar mudança de validade/distância.
4. Enviar `POST /api/led` para ligar e desligar, conferir resposta e observar o LED físico; restaurar o modo automático.
5. Exportar métricas do jogo e separadamente exibir métricas de hardware em `/api/status`.

## Fala curta

“O ESP32 cria o Wi-Fi e é o servidor HTTP em 192.168.4.1. O navegador é o cliente e executa o Pipo original. A cada consulta, o jogo recebe a distância do sensor pela API do ESP32; o botão de LED envia um POST e a placa aciona o GPIO. O regulamento pede servidor e cliente funcional, e permite Web, Mobile ou Terminal.”

## Perguntas prováveis

**Por que o jogo roda no navegador?** O TDE pede uma aplicação cliente e lista Web/Mobile/Terminal como opções. Manter o jogo no navegador preserva sua implementação original; o ESP32 continua responsável pelo servidor, sensor e atuador.

**Como provam que o servidor está dentro do ESP32?** O código chama `WiFi.softAP`, `httpd_start` e registra rotas; o cliente conecta ao AP local e recebe a página em `/`. `GET /api/status` informa origem ESP32, boot ID e uptime. O servidor continua existindo sem navegador conectado.

**Quem inicia a comunicação?** O navegador cliente inicia cada GET/POST; o ESP32 atende e responde.

**O LED reportado está fisicamente aceso?** `led.ligado` informa nível GPIO comandado. A confirmação final é observar o componente montado.

**O que significam as métricas?** O jogo exporta métricas de gameplay/interação no navegador. `/api/status` informa uptime, heap e leituras/transições no ESP32. Nenhuma é avaliação clínica ou percentual exato de CPU.

## Limites ainda a demonstrar

A equipe relata validação física dos sensores; grave uma leitura com alvo/perna e distância válida. Faça partida ponta a ponta, teste de desconexão/recuperação e o ensaio de estresse/falhas da Etapa 3. Confirme também LED físico, pinagem, GitHub e dados reais da equipe. Ver [auditoria](AUDITORIA-TDE.md) e [roteiro de bancada](VALIDACAO-BANCADA.md).
