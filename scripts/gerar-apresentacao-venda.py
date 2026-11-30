"""Gera a apresentação de venda do Pipo em sete slides, sem jargão técnico."""

from pathlib import Path

docs = Path(__file__).resolve().parents[1] / "docs"
slides = []


def slide(n, etapa, titulo, conteudo, tema=""):
    slides.append(
        f'<section class="slide {tema}"><header><span class="brand">NEO MOVA <i>•</i> PIPO</span>'
        f'<span class="etapa">{etapa}</span></header><main><h1>{titulo}</h1>{conteudo}</main>'
        f'<footer><span>Uma aventura a cada movimento</span><b>{n:02d} / 07</b></footer></section>'
    )


slide(1, "CAPA", "Seu movimento vira aventura.",
      '<div class="cover-grid"><div><p class="lead">Conheça <strong>Pipo: Entrega Gelada</strong>, um jogo que responde aos movimentos da sua perna.</p>'
      '<div class="tag">Jogue • Mova-se • Divirta-se</div></div>'
      '<div class="screen"><img src="evidencias/2026-11-19-pipo/pipo-menu-local.png" alt="Prévia do menu do Pipo"></div></div>'
      '<p class="caption">Visual do jogo em prévia ilustrativa.</p>', "night")

slide(2, "INTRODUÇÃO", "E se um movimento simples ganhasse uma história?",
      '<p class="wide">O Pipo transforma o gesto de levantar a perna em uma missão no gelo. A pessoa deixa de apenas repetir um movimento: ela participa de uma aventura.</p>'
      '<div class="three"><div><span class="icon">01</span><h2>Um gesto</h2><p>Aproxime a perna.</p></div>'
      '<div><span class="icon">02</span><h2>Uma reação</h2><p>Pipo salta na tela.</p></div>'
      '<div><span class="icon">03</span><h2>Uma conquista</h2><p>A partida avança.</p></div></div>'
      '<p class="ribbon">Movimento e diversão na mesma experiência.</p>')

slide(3, "DESENVOLVIMENTO 1/2", "Você controla a aventura com o corpo.",
      '<div class="flow"><div><b>1</b><strong>Posicione a perna</strong><small>Perto ou longe do pequeno sensor.</small></div>'
      '<span>→</span><div><b>2</b><strong>Veja a resposta</strong><small>O jogo percebe a mudança.</small></div>'
      '<span>→</span><div><b>3</b><strong>Ajude Pipo</strong><small>Salte, desvie e continue.</small></div></div>'
      '<div class="message">Sem movimentos? Pipo segue no chão e a aventura continua.</div>'
      '<p class="subtle">O alcance pode ser ajustado para adaptar a experiência ao espaço e à pessoa.</p>')

slide(4, "DESENVOLVIMENTO 2/2", "Uma experiência feita para ser fácil de usar.",
      '<div class="feature-grid"><div class="feature"><span>✦</span><h2>Comece pelo celular</h2><p>Abra o jogo e escolha como jogar.</p></div>'
      '<div class="feature"><span>◉</span><h2>Ajuste o alcance</h2><p>Calibre a distância para o seu movimento.</p></div>'
      '<div class="feature"><span>▣</span><h2>Acompanhe na tela</h2><p>Veja a resposta do jogo e o estado do dispositivo.</p></div>'
      '<div class="feature"><span>☀</span><h2>Receba retorno físico</h2><p>Uma luz acompanha a interação e também pode ser comandada.</p></div></div>'
      '<p class="ribbon">A placa cria a própria conexão local; a experiência pode funcionar sem internet externa.</p>')

slide(5, "DEMONSTRAÇÃO", "Agora, veja Pipo em ação.",
      '<div class="demo-grid"><div class="demo-steps"><div><b>01</b><span>Abra o jogo no celular.</span></div>'
      '<div><b>02</b><span>Toque em <strong>Começar</strong>.</span></div>'
      '<div><b>03</b><span>Levante e abaixe a perna para controlar o salto.</span></div>'
      '<div><b>04</b><span>Veja a luz e acompanhe a resposta na tela.</span></div></div>'
      '<div class="game-shot"><img src="evidencias/2026-11-19-pipo/pipo-gameplay-local.png" alt="Prévia visual da partida do Pipo"></div></div>'
      '<p class="caption">Imagem ilustrativa da partida. Na apresentação, o movimento será demonstrado com a placa conectada.</p>')

slide(6, "FINALIZAÇÃO", "Uma ideia pequena. Uma experiência memorável.",
      '<p class="wide">O NEO MOVA mostra como um movimento do mundo real pode ganhar significado dentro de um jogo. Pipo é o primeiro passo dessa proposta.</p>'
      '<div class="two"><div><h2>Hoje</h2><p>Um protótipo jogável que une movimento, resposta visual e interação física.</p></div>'
      '<div><h2>Amanhã</h2><p>Novos desafios, ritmos e formas de acompanhar a evolução da experiência.</p></div></div>'
      '<p class="ribbon">Nossa proposta: tornar o ato de se mover mais interessante e convidativo.</p>')

slide(7, "AGRADECIMENTO", "Obrigado! Vamos jogar?",
      '<p class="lead thanks">O Pipo está pronto para mostrar como uma aventura pode começar com um único movimento.</p>'
      '<div class="thanks-box"><strong>NEO MOVA • Pipo: Entrega Gelada</strong><span>github.com/GabrielkHenrique/NEO-MOVA</span></div>'
      '<p class="end">Uma aventura a cada movimento.</p>', "night")

css = '''
@page{size:320mm 180mm;margin:0}
*{box-sizing:border-box}
body{margin:0;color:#172c46;font:25px/1.28 system-ui,Arial,sans-serif}
.slide{width:320mm;height:180mm;overflow:hidden;break-after:page;position:relative;padding:15mm 18mm 13mm;background:#f7fafc}
.slide:last-child{break-after:auto}
.slide:before{content:"";position:absolute;width:110mm;height:110mm;right:-34mm;top:-45mm;border-radius:50%;background:#c8f0f4;opacity:.52}
header,footer{position:relative;display:flex;align-items:center;justify-content:space-between}
header{font-size:16px;font-weight:800;letter-spacing:.12em;color:#12748c}
.brand{font-size:19px}.brand i{font-style:normal;color:#ffb924;margin:0 8px}
footer{position:absolute;left:18mm;right:18mm;bottom:8mm;border-top:1px solid #bdd8df;padding-top:7px;font-size:14px;color:#587385}
footer b{font-size:16px;color:#12748c}
main{position:relative}h1{font-size:51px;letter-spacing:-.045em;line-height:1.07;margin:20px 0 26px;max-width:950px}
h2{font-size:25px;color:#08758c;margin:10px 0 8px}p{margin:0 0 16px}
.lead{font-size:32px;line-height:1.28;max-width:520px}.wide{font-size:31px;line-height:1.26;max-width:990px;margin:10px 0 35px}
.tag,.ribbon,.message{padding:16px 22px;border-radius:12px;font-weight:750}
.tag{display:inline-block;background:#ffbf37;color:#182b45;margin-top:16px}
.ribbon{background:#d5f0f1;border-left:7px solid #11a5ad;margin-top:24px;font-size:23px}
.caption{font-size:15px;color:#607785;text-align:right;margin-top:8px}
.cover-grid{display:grid;grid-template-columns:1fr 1.05fr;gap:36px;align-items:center}
.screen{height:315px;border:8px solid #2c566f;border-radius:20px;overflow:hidden;box-shadow:0 20px 45px #0005;background:#0c1732}
.screen img{width:100%;height:100%;object-fit:cover;object-position:center 4%}
.three{display:grid;grid-template-columns:repeat(3,1fr);gap:18px;margin-top:8px}
.three>div,.feature,.two>div{background:white;border:1px solid #c9dfe2;border-radius:16px;padding:22px 25px;box-shadow:0 8px 20px #193f5110}
.three p{font-size:23px}.icon{font-size:18px;font-weight:800;color:#fff;background:#0d8296;border-radius:50%;display:grid;place-items:center;width:48px;height:48px}
.slide:nth-child(2) h1{font-size:44px;margin-bottom:16px}
.slide:nth-child(2) .wide{font-size:27px;margin-bottom:20px}
.slide:nth-child(2) .three>div{padding:15px 20px}
.slide:nth-child(2) .ribbon{margin-top:13px;padding:11px 18px;font-size:20px}
.flow{display:flex;align-items:center;gap:10px;margin:30px 0}
.flow>div{background:#fff;border:1px solid #c7e1e4;border-radius:20px;min-height:210px;flex:1;padding:24px}
.flow>span{font-size:44px;color:#08a4ae}.flow b{display:grid;place-items:center;border-radius:50%;width:48px;height:48px;background:#ffc444;color:#17354e;margin-bottom:17px}
.flow strong,.flow small{display:block}.flow small{font-size:20px;margin-top:12px;color:#526c7b}
.message{background:#153f57;color:#fff;font-size:26px;margin:15px 0}.subtle{color:#557283;font-size:20px}
.feature-grid{display:grid;grid-template-columns:1fr 1fr;gap:16px}
.feature{min-height:140px;position:relative;padding-left:68px}.feature span{font-size:31px;position:absolute;left:22px;top:23px;color:#10a0a6}
.feature h2{margin:0 0 8px}.feature p{font-size:21px}
.slide:nth-child(4) h1{font-size:44px;margin-bottom:15px}
.slide:nth-child(4) .feature{min-height:108px;padding-top:15px;padding-bottom:11px}
.slide:nth-child(4) .feature span{top:17px}
.slide:nth-child(4) .ribbon{margin-top:13px;font-size:20px;padding:12px 18px}
.demo-grid{display:grid;grid-template-columns:1fr .85fr;gap:36px;align-items:start}
.demo-steps>div{display:flex;align-items:center;gap:20px;margin:0 0 16px;background:white;border-radius:13px;padding:14px 18px;min-height:69px}
.demo-steps b{color:#07899d;font-size:27px}.demo-steps span{font-size:24px}
.game-shot{height:360px;overflow:hidden;border-radius:18px;border:6px solid #253b60;box-shadow:0 13px 28px #162d3b22}
.game-shot img{width:100%;height:100%;object-fit:cover;object-position:center 15%}
.two{display:grid;grid-template-columns:1fr 1fr;gap:20px;margin:30px 0 0}.two>div{min-height:160px}.two p{font-size:22px}
.night{background:radial-gradient(circle at 80% 10%,#1e5370,#10253d 56%,#0a1729);color:#f4fdff}
.night:before{background:#1789a4;opacity:.18}.night header,.night footer,.night footer b{color:#c0f3f8}.night h1{color:#fff}
.night .caption{color:#b6d3df}.night .screen{border-color:#4584a4}
.thanks{max-width:820px;margin-top:35px}.thanks-box{background:#173a53;border:1px solid #4c839a;border-radius:18px;padding:23px 28px;margin-top:35px;max-width:880px}
.thanks-box strong,.thanks-box span{display:block}.thanks-box span{font-size:23px;color:#bce8ef;margin-top:10px}.end{font-size:25px;color:#ffca46;margin-top:35px;font-weight:800}
'''

saida = docs / 'Apresentacao-venda-NEO-MOVA.html'
saida.write_text('<!doctype html><html lang="pt-BR"><head><meta charset="utf-8">'
                 '<title>NEO MOVA | Apresentação de venda</title><style>' + css +
                 '</style></head><body>' + ''.join(slides) + '</body></html>', encoding='utf-8')
print(f'{saida}: {len(slides)} slides')
