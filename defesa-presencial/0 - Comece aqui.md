# Comece aqui · Defesa do NEO MOVA

Escolha a pergunta e siga o link. No editor de texto, use Ctrl + clique. Se preferir, abra o arquivo numerado e use Ctrl + G para ir à linha.

## Quando o servidor começa?

Quando a placa liga ou reinicia, o ESP32 executa setup() uma vez. Primeiro cria o Wi-Fi. Em seguida, httpd_start() inicia o servidor HTTP na porta 80. Por último, registra a função que atende os pedidos.

[Inicialização (L355)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:355) · [Criação do Wi-Fi (L371)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:371) · [Início do HTTP (L340)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:340) · [Registro das rotas (L350)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:350)

## Quando o jogador vê a página?

Quando o navegador acessa 192.168.4.1, ele envia GET /. O firmware responde com o HTML do jogo. O celular executa essa página.

[Entrada das requisições (L219)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:219)

## Quando começa a partida?

Abrir a página exibe o menu. Clicar em Começar chama togglePause(). Se estiver no menu, ela inicia o modo selecionado com startMode(). Tocar diretamente em Entrega calma também inicia esse modo. A corrida começa quando o estado passa a run.

[Clique em Começar (L1540)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:1540) · [Decisão no menu (L1524)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:1524) · [Início do modo (L584)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:584)

## Quem lê a perna?

No ESP32, loop() chama adquirirSensor() continuamente. O sensor recebe um pulso a cada 70 ms. A interrupção mede o tempo do eco e o firmware calcula a distância.

[Ciclo da placa (L379)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:379) · [Disparo e cálculo (L101)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:101) · [Bordas do eco (L36)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:36)

## Como a distância chega ao jogo?

O navegador consulta /api/sensor, confere se a medida é válida e recente, e converte centímetros em milímetros.

[Consulta do navegador (L451)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:451)

## Quando o Pipo pula?

No alcance padrão, aproximar a perna até 28 cm aciona o salto uma vez. Afastar até 32 cm ou receber duas amostras sem eco libera o controle. A corrida continua.

[Decisão de levantar ou baixar (L385)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:385) · [Impulso do salto (L460)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:460)

## Quem desenha o jogo?

O navegador agenda os quadros. Em cada quadro, update() avança a partida e draw() desenha a imagem. A animação do menu pode rodar antes de o jogador começar.

[Ciclo do navegador (L1516)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:1516) · [Regras da corrida (L800)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/pipo-entrega-gelada-final.html:800)

## Como o botão acende o LED?

O navegador envia POST /api/led. A placa valida o comando, escolhe o modo e escreve no GPIO 2. No automático, usa a posição detectada pelo firmware.

[Receber o comando (L219)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:219) · [Alterar a saída física (L61)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/neo_mova.ino:61) · [Conferir os pinos (L4)](vscode://file/home/gabrielhenri/projects/NEO-MOVA/firmware/neo_mova/config.h:4)

