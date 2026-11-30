"""Gera os slides HTML da defesa; exporte para PDF com Chromium headless.

O HTML usa imagens relativas em docs/evidencias e pode ser aberto no navegador.
"""

from pathlib import Path
from html import escape

DOCS = Path(__file__).resolve().parents[1] / "docs"
slides = []


def s(numero, etiqueta, titulo, corpo, fonte="", classe=""):
    slides.append(
        f'<section class="slide {classe}"><header><b>NEO MOVA</b><span>{etiqueta}</span></header>'
        f'<h1>{titulo}</h1><main>{corpo}</main>'
        f'<footer><span>{fonte}</span><strong>{numero:02d} / 22</strong></footer></section>'
    )


def cols(*items):
    return '<div class="cols">' + ''.join(f'<div class="card">{item}</div>' for item in items) + '</div>'


def bullets(*items):
    return '<ul>' + ''.join(f'<li>{item}</li>' for item in items) + '</ul>'


def code(text):
    return f'<pre>{escape(text)}</pre>'


def strip(*items):
    return '<div class="strip">' + ''.join(f'<div>{item}</div>' for item in items) + '</div>'


s(1, 'Defesa presencial • TDE', 'Pipo: Entrega Gelada',
  '<p class="hero">Movimento da perna → sensor → ESP32 → rede → jogo no navegador.</p>'
  '<p>O NEO MOVA une uma placa física a um jogo web. O ESP32 cria a rede, serve a página, publica leituras e recebe comandos para o LED.</p>'
  '<p class="callout">Nesta apresentação: arquitetura, rede, código, testes, requisitos e demonstração.</p>',
  'Código e evidências: github.com/GabrielkHenrique/NEO-MOVA', 'dark')

s(2, 'Problema e solução', 'O que o projeto faz',
  cols('<h2>Entrada física</h2><p>A perna se aproxima ou se afasta de um HC-SR04. O sensor mede distância por ultrassom.</p>',
       '<h2>Processamento</h2><p>O ESP32 transforma o tempo do eco em centímetros, valida a amostra e disponibiliza o estado pela rede.</p>',
       '<h2>Saída</h2><p>O navegador usa a leitura para o salto do Pipo. Um LED físico pode ser ligado, desligado ou controlado automaticamente.</p>')
  + '<p class="callout">O jogo continua quando não há eco: Pipo fica no chão e pode saltar novamente quando a perna volta ao alcance.</p>',
  'Fontes: firmware/neo_mova/neo_mova.ino; pipo-entrega-gelada-final.html')

s(3, 'Requisitos do TDE', 'O que precisamos demonstrar',
  cols('<h2>Hardware</h2>' + bullets('ESP32 físico com Wi-Fi', 'Pelo menos um sensor', 'Pelo menos um atuador'),
       '<h2>Rede</h2>' + bullets('ESP32 como servidor ativo', 'Protocolo aceito: HTTP', 'Cliente externo consultando e comandando'),
       '<h2>Entrega</h2>' + bullets('Interface com estados visíveis', 'Código e README no GitHub', 'Relatório e defesa individual'))
  + '<p class="callout">Rubrica: hardware/firmware 25%; servidor/protocolo 25%; cliente 15%; GitHub 15%; apresentação 20%.</p>',
  'Fonte: docs/TDE01-regulamento-tde.pdf; docs/CONFORMIDADE-2026-11-28.md')

s(4, 'Arquitetura', 'Quem faz cada parte',
  strip('<b>HC-SR04</b><small>mede a distância</small>', '<b>ESP32</b><small>lê, serve HTTP e controla LED</small>',
        '<b>Wi-Fi local</b><small>NEO-MOVA</small>', '<b>Navegador</b><small>executa e desenha o jogo</small>')
  + '<div class="two"><p><strong>Cliente:</strong> navegador no celular ou computador. Ele inicia requisições <code>GET</code> e <code>POST</code>.</p>'
    '<p><strong>Servidor:</strong> ESP32. Ele espera requisições na porta 80 e devolve HTML, JSON ou áudio.</p></div>'
  + '<p class="callout">A mesma placa é ponto de acesso Wi-Fi, servidor HTTP, leitor do sensor e controlador do LED.</p>',
  'Fonte: firmware/neo_mova/neo_mova.ino; docs/API.md')

s(5, 'Montagem', 'Componentes e pinos',
  cols('<h2>Sensor HC-SR04</h2><p><strong>TRIG → GPIO 13</strong><br><strong>ECHO → GPIO 26</strong><br>O pulso de eco informa a distância.</p>',
       '<h2>Atuador</h2><p><strong>LED → GPIO 2</strong><br>O firmware escreve o estado da saída com <code>digitalWrite()</code>.</p>',
       '<h2>Alimentação e sinal</h2><p>USB alimenta a placa. A montagem precisa de GND comum e adaptação do ECHO para 3,3 V.</p>')
  + '<p class="callout">Na defesa: apontar os três sinais na placa e mostrar o esquema ou foto da montagem real.</p>',
  'Fonte: firmware/neo_mova/config.h; docs/HARDWARE.md')

s(6, 'Inicialização', 'Quando o servidor começa',
  '<div class="two"><div>' + code('void setup() {\n  // configura GPIO e interrupção\n  WiFi.mode(WIFI_AP);\n  WiFi.softAP(AP_NOME, AP_SENHA);\n  iniciarServidorHttp();\n}') + '</div>'
  '<div><h2>Sequência após ligar</h2>' + bullets('A placa configura pinos e estado.', 'Cria o ponto de acesso NEO-MOVA.',
  'Chama iniciarServidorHttp().', 'httpd_start() inicia a escuta HTTP.', 'Registra a função que atende as rotas.') + '</div></div>'
  '<p class="callout">O jogo só começa depois, quando alguém o inicia no navegador. O servidor já estava ativo desde o boot.</p>',
  'Fonte: neo_mova.ino, setup() e iniciarServidorHttp()')

s(7, 'Código do servidor', 'A prova no firmware',
  code('httpd_config_t config = HTTPD_DEFAULT_CONFIG();\nhttpd_start(&servidor, &config);\nrota.uri = "/*";\nrota.handler = tratar;\nservidorPronto = httpd_register_uri_handler(servidor, &rota) == ESP_OK;')
  + '<div class="two"><p><strong>httpd_start</strong> inicia o serviço. A configuração padrão usa a porta HTTP 80.</p>'
    '<p><strong>tratar → atender</strong> lê método e caminho e escolhe qual resposta enviar. O status expõe <code>http_pronto</code>.</p></div>'
  + '<p class="callout">Criar o Wi-Fi permite conectar clientes. Registrar e atender pedidos HTTP é o que caracteriza o serviço servidor.</p>',
  'Fonte: neo_mova.ino, linhas 330–351')

s(8, 'Rede local', 'IP, porta e rota',
  '<p class="url">http://192.168.4.1:80/api/sensor</p>'
  + strip('<b>HTTP</b><small>protocolo do pedido</small>', '<b>192.168.4.1</b><small>IP local da placa</small>',
          '<b>80</b><small>porta do servidor</small>', '<b>/api/sensor</b><small>recurso solicitado</small>')
  + '<p>O nome <strong>NEO-MOVA</strong> identifica a rede Wi-Fi. O celular entra nela e recebe um IP próprio. O endereço <code>192.168.4.1</code> identifica o ESP32 nessa rede.</p>'
  + '<p class="callout">É possível trocar pedidos nessa rede sem internet externa. A porta 80 é implícita em <code>http://192.168.4.1/</code>.</p>',
  'Fonte: firmware/neo_mova/config.h; neo_mova.ino, setup()')

s(9, 'Comunicação', 'O que é uma requisição HTTP',
  '<div class="two"><div><h2>Pedido do cliente</h2>' + code('GET /api/sensor HTTP/1.1\nHost: 192.168.4.1') +
  '<p>O navegador inicia o pedido. GET consulta informação.</p></div><div><h2>Resposta do ESP32</h2>' +
  code('HTTP/1.1 200 OK\nContent-Type: application/json\n\n{"valido":true,"distancia_cm":20}') +
  '<p>Exemplo didático: o valor muda conforme a medição. O servidor devolve código, tipo e corpo.</p></div></div>'
  + '<p class="callout">HTTP usa TCP/IP sobre o Wi-Fi. JSON é o formato de dados que o JavaScript lê.</p>',
  'Fonte: docs/API.md; neo_mova.ino, atender()')

s(10, 'Página servida', 'O HTML vem do ESP32',
  '<div class="two"><div>' + code('if (!strcmp(rota, "/")) {\n  httpd_resp_set_type(req,\n    "text/html; charset=utf-8");\n  return httpd_resp_send(\n    req, PAGINA, sizeof(PAGINA) - 1);\n}') + '</div>'
  '<div><h2>Do arquivo ao celular</h2>' + bullets('Editamos pipo-entrega-gelada-final.html.',
  'gerar-pagina.py transforma o HTML em pagina.h.', 'O firmware inclui a constante PAGINA.',
  'GET / faz o ESP32 enviar esse HTML.', 'O navegador executa JavaScript e desenha o Canvas.') + '</div></div>'
  + '<p class="callout">O ESP32 entrega o programa web; os quadros, regras e filtro CRT são processados no navegador.</p>',
  'Fonte: neo_mova.ino, atender(); scripts/gerar-pagina.py')

s(11, 'API', 'Cada rota tem um papel',
  '<table><tr><th>Pedido</th><th>Resposta ou efeito</th><th>Onde ver</th></tr>'
  '<tr><td><code>GET /</code></td><td>HTML do jogo</td><td>PAGINA em atender()</td></tr>'
  '<tr><td><code>GET /api/sensor</code></td><td>Distância, validade e idade</td><td>JSON em atender()</td></tr>'
  '<tr><td><code>GET /api/status</code></td><td>Boot, uptime, sensor, LED e métricas</td><td>criarStatus()</td></tr>'
  '<tr><td><code>POST /api/led</code></td><td>Liga, desliga ou ativa automático</td><td>atender() e aplicarLed()</td></tr>'
  '<tr><td><code>GET /audio.ogg</code></td><td>Trilha do jogo</td><td>SPIFFS e enviarAudio()</td></tr></table>'
  + '<p class="callout">A barra de endereços envia GET. Para comandar o LED, o cliente precisa enviar POST com JSON.</p>',
  'Fonte: docs/API.md; neo_mova.ino, atender()')

s(12, 'Sensor', 'Como a distância é medida',
  strip('<b>TRIG</b><small>pulso de 10 µs</small>', '<b>Som</b><small>vai até o alvo</small>',
        '<b>ECHO</b><small>pulso mede ida e volta</small>', '<b>Distância</b><small>duração × 0,0343 ÷ 2</small>')
  + '<div class="two"><p>O firmware dispara uma medição a cada <strong>70 ms</strong>. Aguarda o eco por até <strong>25 ms</strong> e aceita valores de <strong>5 a 60 cm</strong>.</p>'
    '<p>Sem eco ou fora da faixa: <code>valido:false</code> e <code>distancia_cm:null</code>. O JSON ainda pode ser entregue normalmente pela rede.</p></div>'
  + '<p class="callout">Uma resposta inválida do sensor não significa que o servidor HTTP caiu. A ausência de resposta HTTP é uma falha diferente.</p>',
  'Fonte: neo_mova.ino, bordaEco(), adquirirSensor(), registrarLeitura()')

s(13, 'Controle do jogo', 'Do centímetro ao salto',
  '<div class="two"><div>' + code('GET /api/sensor\n  ↓\nvalidade + idade ≤ 250 ms\n  ↓\ndistancia_cm × 10 → mm\n  ↓\nfeedDist() → salto ou chão') + '</div>'
  '<div><h2>Regras importantes</h2>' + bullets('O limite inicial de salto é 28 cm e pode ser calibrado.',
  'Leitura próxima pode acionar o salto.', 'Distância maior libera o controle.',
  'Duas ausências consecutivas de eco deixam Pipo no chão; a corrida prossegue.') + '</div></div>'
  + '<p class="callout">Quando a página está no IP da placa, usa sensor real. A prévia HTML aberta como arquivo local é uma simulação identificada.</p>',
  'Fonte: pipo-entrega-gelada-final.html, lerSensorReal() e feedDist()')

s(14, 'Atuador', 'O comando que vira luz',
  '<div class="two"><div>' + code('POST /api/led\nContent-Type: application/json\n\n{"modo":"ligar"}') +
  '<p>Modos aceitos: <code>ligar</code>, <code>desligar</code> e <code>automatico</code>.</p></div>'
  '<div>' + code('ledLigado = modoLed == Ligado ||\n  (modoLed == Automatico &&\n   sensorValido && pernaLevantada);\ndigitalWrite(PIN_LED, ...);') +
  '<p>O firmware valida o pedido, muda o modo e escreve no GPIO 2.</p></div></div>'
  + '<p class="callout">A resposta JSON confirma o estado comandado. Na apresentação, mostrar a luz física acendendo e apagando completa a prova do atuador.</p>',
  'Fonte: neo_mova.ino, atender() e aplicarLed(); protocolo.h')

s(15, 'Cliente web', 'O navegador consulta e mostra estado',
  '<div class="two"><div>' + bullets('fetch consulta /api/status para o painel.',
  'Outra consulta lê /api/sensor para o jogo.', 'Botões enviam POST /api/led.',
  'Timeout de 2 s identifica pedidos sem resposta.', 'O painel mostra conexão, sensor e saída comandada.') + '</div>'
  '<figure><img src="evidencias/2026-11-27-usb/interface-usb-real.png" alt="Interface real pela ponte USB"><figcaption>Captura real da interface pela ponte USB em 27/11. A tela identifica “via USB”.</figcaption></figure></div>'
  + '<p class="callout">Essa captura mostra o cliente funcionando com a placa por cabo; a prova de Wi-Fi está no ensaio HTTP de 24/11.</p>',
  'Fonte: pipo-entrega-gelada-final.html; evidencias/2026-11-27-usb/')

s(16, 'Transportes', 'Qual endereço prova o quê',
  '<table><tr><th>Endereço</th><th>Origem da resposta</th><th>Uso na defesa</th></tr>'
  '<tr><td><code>192.168.4.1</code></td><td>ESP32 via Wi-Fi NEO-MOVA</td><td>Prova direta do servidor de rede</td></tr>'
  '<tr><td><code>127.0.0.1:8766</code></td><td>Programa no PC via ponte USB</td><td>Uso local sem perder internet</td></tr>'
  '<tr><td><code>file:///...</code></td><td>Arquivo no dispositivo</td><td>Prévia simulada da interface</td></tr></table>'
  + '<p><code>127.0.0.1</code> sempre aponta para o próprio aparelho que abriu a URL. No PC, é o PC. A ponte USB não transforma esse endereço no IP do ESP32.</p>'
  + '<p class="callout">Na banca, deixe a barra de endereço visível ao demonstrar que o navegador está falando diretamente com a placa.</p>',
  'Fonte: README.md; docs/evidencias/README.md')

s(17, 'Evidência por Wi-Fi', 'O que já foi medido na rede',
  '<div class="two"><div>' + bullets('Em 24/11, cliente externo acessou <code>http://192.168.4.1/</code>.',
  'Página HTML: HTTP 200, 92.758 bytes.', 'Áudio Ogg: HTTP 200, 1.022.632 bytes.',
  'Sensor e status: HTTP 200.', 'POST ligar, desligar e automático: HTTP 200.') + '</div>'
  '<figure><img src="evidencias/2026-11-24/baseline/pipo-web-esp32.png" alt="Página servida pelo ESP32"><figcaption>Captura do navegador acessando a página servida pelo ESP32.</figcaption></figure></div>'
  + '<p class="callout">No momento desse ensaio, o sensor respondeu inválido. Os POSTs confirmam estado do GPIO, sem foto da luz física.</p>',
  'Fonte: docs/evidencias/2026-11-24/baseline/verificacao-http.json')

s(18, 'Versão final', 'O que sabemos da gravação de 28/11',
  cols('<h2>Build e upload</h2><p>O firmware foi compilado e a gravação terminou com verificação de hash. A primeira tentativa foi interrompida; a segunda concluiu.</p>',
       '<h2>Boot e comandos</h2><p>Pela ponte USB, a placa informou <code>neo-mova-2026-11-28</code>, <code>http_pronto:true</code> e respondeu ligar/desligar.</p>',
       '<h2>Leitura imediata</h2><p>As dez consultas coletadas após o upload retornaram <code>valido:false</code>. Isso não é prova de distância física válida.</p>')
  + '<p class="callout">Acesso HTTP direto por cliente externo na versão final ainda precisa ser repetido na apresentação.</p>',
  'Fonte: evidencias/2026-11-28/upload.log e verificacao-real.json')

s(19, 'Histórico do sensor', 'O que os contadores mostram',
  '<p class="number">386 <small>amostras válidas</small> &nbsp;&nbsp; 5 <small>transições de perna</small></p>'
  + '<p>O status anterior à gravação de 28/11 registrou esses contadores na versão <code>neo-mova-web-1</code>. Eles mostram que houve leituras válidas desde aquele boot.</p>'
  + cols('<h2>O que o arquivo mostra</h2><p>Contadores acumulados, uptime, estado e origem ESP32 via USB.</p>',
         '<h2>O que ele não mostra</h2><p>Sequência das distâncias válidas, alvo na imagem, jogo saltando ou LED físico aceso.</p>')
  + '<p class="callout">Na defesa, produzir uma sequência atual de leitura válida, distância mudando e reação visível do Pipo.</p>',
  'Fonte: docs/evidencias/2026-11-28/antes.json')

s(20, 'Demonstração ao vivo', 'A sequência que fecha o TDE',
  '<ol><li>Mostrar placa, sensor, LED e alimentação.</li>'
  '<li>Conectar o celular à rede <strong>NEO-MOVA</strong>.</li>'
  '<li>Abrir <code>http://192.168.4.1/api/status</code>; atualizar e mostrar <code>uptime_ms</code> avançando.</li>'
  '<li>Abrir <code>http://192.168.4.1/</code> e iniciar Pipo.</li>'
  '<li>Mover a perna; mostrar distância válida, salto e retorno ao chão.</li>'
  '<li>Enviar Ligar e Desligar LED pela página; observar a luz; restaurar automático.</li></ol>'
  + '<p class="callout">Manter URL, painel e montagem visíveis na mesma demonstração conecta pedido, resposta e efeito físico.</p>',
  'Roteiro: docs/evidencias/README.md; docs/CONFORMIDADE-2026-11-28.md')

s(21, 'Código e repositório', 'Onde o professor pode conferir',
  '<table><tr><th>Arquivo</th><th>O que demonstra</th></tr>'
  '<tr><td><code>firmware/neo_mova/neo_mova.ino</code></td><td>setup, servidor, rotas, sensor e LED</td></tr>'
  '<tr><td><code>firmware/neo_mova/config.h</code></td><td>Pinos e ponto de acesso</td></tr>'
  '<tr><td><code>pipo-entrega-gelada-final.html</code></td><td>Cliente, jogo, calibração, painel e CRT</td></tr>'
  '<tr><td><code>docs/evidencias/README.md</code></td><td>Dossiê, matriz de provas e limites</td></tr>'
  '<tr><td><code>docs/Manual-completo-NEO-MOVA-rede-e-defesa.pdf</code></td><td>Estudo detalhado para a defesa</td></tr></table>'
  + '<p class="url smallurl">github.com/GabrielkHenrique/NEO-MOVA</p>',
  'Fonte: README.md e repositório público')

s(22, 'Conclusão', 'O sistema e a prova',
  '<p class="hero">O sensor produz uma medida. O ESP32 a publica e recebe comandos. O navegador joga e mostra o estado.</p>'
  + cols('<h2>Demonstrado</h2><p>HTTP direto em versão anterior; HTML/áudio/API e POSTs; firmware final gravado e iniciado via USB.</p>',
         '<h2>Para concluir ao vivo</h2><p>HTTP direto da versão final, leitura válida da perna controlando Pipo e LED físico obedecendo ao comando pela rede.</p>')
  + '<p class="callout">Todas as evidências e limitações estão datadas e acessíveis no dossiê do GitHub.</p>',
  'github.com/GabrielkHenrique/NEO-MOVA • docs/evidencias/README.md', 'dark')

css = '''
@page{size:320mm 180mm;margin:0}
*{box-sizing:border-box}
body{margin:0;color:#17343f;font:22px/1.33 system-ui,Arial,sans-serif}
.slide{width:320mm;height:180mm;padding:14mm 17mm 12mm;position:relative;overflow:hidden;break-after:page;background:linear-gradient(145deg,#f8fcfa,#e9f3f1)}
.slide:last-child{break-after:auto}
.slide:before{content:"";position:absolute;right:-22mm;top:-24mm;width:80mm;height:80mm;border-radius:50%;border:12mm solid #d8eae5;opacity:.55}
header{display:flex;justify-content:space-between;align-items:center;color:#12766b;text-transform:uppercase;letter-spacing:.12em;font-size:15px;font-weight:750;position:relative}
header b{font-size:20px;letter-spacing:.06em}
h1{font-size:43px;line-height:1.08;letter-spacing:-.035em;margin:14px 0 22px;color:#123c49;position:relative}
h2{font-size:25px;margin:0 0 9px;color:#116c65}
p{margin:0 0 15px}li{margin-bottom:9px}ul,ol{margin:4px 0 14px;padding-left:30px}
main{position:relative}
.hero{font-size:35px;line-height:1.21;font-weight:700;max-width:900px;margin:22px 0 34px}
.cols{display:grid;grid-template-columns:repeat(3,1fr);gap:16px;margin:8px 0 20px}
.cols:has(> :nth-child(2):last-child){grid-template-columns:repeat(2,1fr)}
.card{background:#fff;border:1px solid #c6ddd7;border-radius:14px;padding:19px 20px;min-height:145px;box-shadow:0 4px 16px #143c4710}
.card p,.card li{font-size:20px}
.card ul{padding-left:24px}
.two{display:grid;grid-template-columns:1fr 1fr;gap:28px;align-items:start;margin:7px 0 17px}
.two figure{margin:0;text-align:center}
figure img{max-width:100%;height:280px;object-fit:contain;border-radius:8px;border:1px solid #d0dedc}
figcaption{font-size:15px;line-height:1.25;color:#47676a;margin-top:5px}
.strip{display:flex;gap:12px;margin:20px 0 27px}
.strip>div{flex:1;background:#dbece8;border:1px solid #bdd8d0;padding:18px 10px;text-align:center;border-radius:12px;min-width:0}
.strip b{display:block;font-size:25px;color:#126f68}
.strip small{display:block;font-size:16px;margin-top:7px}
.callout{background:#d4ece5;border-left:7px solid #12957c;border-radius:4px;padding:12px 18px;font-weight:650;font-size:19px;line-height:1.25;margin-top:18px}
.url{font:700 37px/1.2 ui-monospace,monospace;background:#143a46;color:#e7fff9;padding:19px 24px;border-radius:12px;margin:20px 0 26px;white-space:nowrap}
.smallurl{font-size:30px;text-align:center;margin-top:24px}
pre{background:#143a46;color:#edfff9;border-radius:12px;padding:21px 24px;margin:0 0 15px;white-space:pre-wrap;font:19px/1.35 ui-monospace,monospace}
code{font:19px ui-monospace,monospace;color:#12685e}
table{width:100%;border-collapse:collapse;background:#fff;border:1px solid #c4dcd7;font-size:19px;margin:10px 0 18px}
th,td{border-bottom:1px solid #c4dcd7;padding:12px 15px;text-align:left;vertical-align:top}
th{background:#d7ece6;color:#12675d}
footer{position:absolute;left:17mm;right:17mm;bottom:8mm;border-top:1px solid #aacdc5;padding-top:7px;display:flex;justify-content:space-between;font-size:13px;color:#527075}
footer strong{font-size:15px;color:#126d66}
.number{font-size:75px;font-weight:800;color:#12766b;margin:12px 0 32px}
.number small{font-size:23px;color:#365e63}
.dark{background:linear-gradient(135deg,#103b49,#0b252f);color:#eafffa}
.dark h1,.dark h2,.dark header,.dark footer,.dark footer strong{color:#eafffa}
.dark .card{background:#184956;border-color:#347279;color:#eafffa}
.dark .callout{background:#1b5860;color:#eafffa}
.dark:before{border-color:#2a6870}
'''

saida = DOCS / 'Apresentacao-completa-NEO-MOVA.html'
saida.write_text('<!doctype html><html lang="pt-BR"><head><meta charset="utf-8">'
                 '<title>NEO MOVA | Apresentação completa</title><style>' + css +
                 '</style></head><body>' + ''.join(slides) + '</body></html>', encoding='utf-8')
print(f'{saida}: {len(slides)} slides')
