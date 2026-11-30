# Guia rápido dos requisitos do TDE

Baseado no [regulamento oficial](TDE01-regulamento-tde.pdf). O cliente pode ser Web, Mobile ou Terminal; nesta implementação usamos o Pipo Web original. O ESP32 precisa continuar como servidor de rede ativo.

## Requisitos obrigatórios

| Requisito | Implementação / evidência |
|---|---|
| ESP32 com Wi-Fi (4.1) | SoftAP `NEO-MOVA`; endereço usual `192.168.4.1`. |
| Sensor e atuador (4.2) | HC-SR04 e LED/GPIO. A equipe relata validação física; anexar registro com alvo e confirmação visual do LED. |
| ESP32 como servidor (4.3) | Firmware inicia HTTP/80 e hospeda a página Pipo e API. |
| Protocolo (4.4) | GET/POST HTTP entre navegador e ESP32. |
| Consultar sensor (4.5.1) | GET `/api/sensor`; Pipo consulta e passa as distâncias para o jogo original. |
| Comandar atuador (4.5.2) | POST `/api/led` com `ligar`, `desligar` ou `automatico`. |
| Mostrar conexão/estados (4.5.3) | Painel da página mostra cliente, servidor, validade/distância do sensor e estado do LED. |
| Cliente funcional / Etapa 3 | HTML/JS do Pipo original; regras e apresentação preservadas no navegador. |

O regulamento não exige que as regras do jogo executem dentro do ESP32. Exige que o ESP32 não seja apenas cliente: ele deve escutar e responder às requisições. Consulte §§2.2, 4.3–4.5, 6.2 e Etapa 3 no PDF.

## O que falta para afirmar conformidade completa

- Gravar evidência da leitura física válida com perna/alvo e variação de distância.
- Demonstrar o LED montado/visível em resposta ao POST.
- Fazer ensaio de stress e tratamento de falhas/reconexão (Etapa 3).
- Inserir esquema/foto da pinagem e validar modelo completo/alimentação.
- Completar README com integrantes/RAs, repositório/commits e template oficial do relatório.

## Demonstração

1. Conecte à rede `NEO-MOVA` e abra `http://192.168.4.1/`.
2. Mostre Pipo original e uma partida.
3. Abra DevTools → Network: mostre `GET /api/sensor` e `/api/status`.
4. Mova perna/alvo para mostrar leitura mudando.
5. Envie comandos para `/api/led`, mostre resposta e estado físico.

Detalhes e perguntas prováveis: [defesa](DEFESA.md), [auditoria completa](AUDITORIA-TDE.md) e [API](API.md).
