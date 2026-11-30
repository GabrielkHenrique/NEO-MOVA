"""Gera a apresentação de venda do MOVA em sete slides, sem jargão técnico.

O ritmo visual e a estrutura seguem a apresentação antiga do MOVA.
"""

from pathlib import Path

docs = Path(__file__).resolve().parents[1] / "docs"
slides = []


def slide(n, etapa, titulo, conteudo, tema=""):
    slides.append(
        f'<section class="slide {tema}"><header><span class="brand">MOVA</span>'
        f'<span class="etapa">{etapa}</span></header><main><h1>{titulo}</h1>{conteudo}</main>'
        f'<footer><span>Uma aventura a cada movimento</span><b>{n:02d} / 07</b></footer></section>'
    )


slide(1, "CAPA", "MOVA — o corpo é o controle",
      '<div class="cover-grid"><div><p class="lead">NEO MOVA transforma os movimentos do corpo em uma experiência de jogo interativa.</p>'
      '<div class="tag">MOVIMENTO • JOGO • DIVERSÃO</div></div>'
      '<div class="screen"><img src="../assets/mova-pipo.svg" alt="Identidade visual MOVA"></div></div>'
      '<p class="caption">NEO MOVA • conecte-se e jogue.</p>', "night")

slide(2, "INTRODUÇÃO", "E se o movimento ganhasse vida?",
      '<p class="wide">O MOVA transforma gestos do corpo em ações dentro de jogos digitais. A pessoa participa com o próprio movimento e vê a resposta acontecer na tela.</p>'
      '<div class="three"><div><span class="icon">01</span><h2>Movimente-se</h2><p>Use o corpo para interagir.</p></div>'
      '<div><span class="icon">02</span><h2>Veja a resposta</h2><p>O jogo responde ao movimento.</p></div>'
      '<div><span class="icon">03</span><h2>Continue</h2><p>Cada ação move a experiência.</p></div></div>'
      '<p class="ribbon">Tecnologia que aproxima o jogo do movimento real.</p>')

slide(3, "DESENVOLVIMENTO", "Da pessoa ao jogo, em um movimento.",
      '<div class="flow"><div><b>1</b><strong>Faça um gesto</strong><small>O movimento inicia a interação.</small></div>'
      '<span>→</span><div><b>2</b><strong>O MOVA percebe</strong><small>O dispositivo acompanha a ação.</small></div>'
      '<span>→</span><div><b>3</b><strong>O jogo responde</strong><small>A experiência muda na tela.</small></div></div>'
      '<div class="message">A interação acontece sem controles complicados.</div>'
      '<p class="subtle">O projeto pode ser adaptado com diferentes jogos e formas de interação.</p>')

slide(4, "DESENVOLVIMENTO", "Uma experiência simples e versátil.",
      '<div class="feature-grid"><div class="feature"><span>✦</span><h2>Interação natural</h2><p>O corpo participa da experiência.</p></div>'
      '<div class="feature"><span>◉</span><h2>Resposta imediata</h2><p>O jogo acompanha cada movimento.</p></div>'
      '<div class="feature"><span>▣</span><h2>Fácil de acompanhar</h2><p>A tela mostra o que acontece.</p></div>'
      '<div class="feature"><span>☀</span><h2>Espaço para crescer</h2><p>Novas atividades podem ampliar o projeto.</p></div></div>'
      '<p class="ribbon">MOVA: o corpo é o controle.</p>')

slide(5, "DEMONSTRAÇÃO", "MOVA em ação.",
      '<div class="demo-grid"><div class="demo-steps"><div><b>01</b><span>Inicie a experiência.</span></div>'
      '<div><b>02</b><span>Faça um movimento diante do sensor.</span></div>'
      '<div><b>03</b><span>Observe a resposta do jogo.</span></div>'
      '<div><b>04</b><span>Experimente novamente e explore.</span></div></div>'
      '<div class="game-shot"><img src="evidencias/2026-11-19-pipo/pipo-gameplay-local.png" alt="Exemplo de jogo desenvolvido para o MOVA"></div></div>'
      '<p class="caption">Pipo é um exemplo de experiência criada para o MOVA.</p>')

slide(6, "FINALIZAÇÃO", "O movimento vira jogo.",
      '<p class="wide">O protótipo mostra como o movimento pode fazer parte de uma experiência digital de um jeito direto, divertido e envolvente.</p>'
      '<div class="two"><div><h2>Uma base pronta</h2><p>Dispositivo, jogo e interação trabalhando juntos.</p></div>'
      '<div><h2>Muitas possibilidades</h2><p>Novos jogos, desafios e contextos de uso podem ser explorados.</p></div></div>'
      '<p class="ribbon">MOVA: transformar movimento em participação.</p>')

slide(7, "AGRADECIMENTO", "Obrigado por conhecer o MOVA.",
      '<p class="lead thanks">Vamos descobrir juntos até onde um movimento pode nos levar?</p>'
      '<div class="thanks-box"><strong>MOVA • NEO MOVA</strong><span>github.com/GabrielkHenrique/NEO-MOVA</span></div>'
      '<p class="end">MOVA • o corpo é o controle.</p>', "night")

css = '''
@page{size:320mm 180mm;margin:0}
*{box-sizing:border-box}
body{margin:0;color:#ebe8ff;font:25px/1.28 "Courier New",monospace;letter-spacing:.01em}
.slide{width:320mm;height:180mm;overflow:hidden;break-after:page;position:relative;padding:15mm 18mm 13mm;background:#17133e}
.slide:last-child{break-after:auto}
.slide:before{content:"";position:absolute;width:110mm;height:110mm;right:-34mm;top:-45mm;border-radius:50%;background:#28245a;opacity:.8}
header,footer{position:relative;display:flex;align-items:center;justify-content:space-between}
header{font-size:16px;font-weight:800;letter-spacing:.12em;color:#56e1c1}
.brand{font-size:22px;letter-spacing:.16em}
footer{position:absolute;left:18mm;right:18mm;bottom:8mm;border-top:1px solid #bdd8df;padding-top:7px;font-size:14px;color:#587385}
footer b{font-size:16px;color:#56e1c1}
main{position:relative}h1{font-size:49px;letter-spacing:-.045em;line-height:1.07;margin:20px 0 26px;max-width:950px;color:#ffc947;text-transform:uppercase;text-shadow:4px 4px #ed5578}
h2{font-size:25px;color:#56e1c1;margin:10px 0 8px}p{margin:0 0 16px}
.lead{font-size:32px;line-height:1.28;max-width:520px}.wide{font-size:31px;line-height:1.26;max-width:990px;margin:10px 0 35px}
.tag,.ribbon,.message{padding:16px 22px;border-radius:12px;font-weight:750}
.tag{display:inline-block;background:#ffbf37;color:#17133e;margin-top:16px}
.ribbon{background:#29255b;border:2px dashed #56e1c1;border-left:7px solid #56e1c1;margin-top:24px;font-size:23px}
.caption{font-size:15px;color:#607785;text-align:right;margin-top:8px}
.cover-grid{display:grid;grid-template-columns:1fr 1.05fr;gap:36px;align-items:center}
.screen{height:315px;border:8px solid #2c566f;border-radius:20px;overflow:hidden;box-shadow:0 20px 45px #0005;background:#0c1732}
.screen img{width:100%;height:100%;object-fit:cover;object-position:center 4%}
.three{display:grid;grid-template-columns:repeat(3,1fr);gap:18px;margin-top:8px}
.three>div,.feature,.two>div{background:#211d4d;color:#ebe8ff;border:2px solid #453f83;border-radius:16px;padding:22px 25px;box-shadow:0 8px 20px #0004}
.three p{font-size:23px}.icon{font-size:18px;font-weight:800;color:#fff;background:#0d8296;border-radius:50%;display:grid;place-items:center;width:48px;height:48px}
.slide:nth-child(2) h1{font-size:44px;margin-bottom:16px}
.slide:nth-child(2) .wide{font-size:27px;margin-bottom:20px}
.slide:nth-child(2) .three>div{padding:15px 20px}
.slide:nth-child(2) .ribbon{margin-top:13px;padding:11px 18px;font-size:20px}
.flow{display:flex;align-items:center;gap:10px;margin:30px 0}
.flow>div{background:#211d4d;color:#ebe8ff;border:2px solid #56e1c1;border-radius:20px;min-height:210px;flex:1;padding:24px}
.flow>span{font-size:44px;color:#56e1c1}.flow b{display:grid;place-items:center;border-radius:50%;width:48px;height:48px;background:#ffc444;color:#17354e;margin-bottom:17px}
.flow strong,.flow small{display:block}.flow small{font-size:20px;margin-top:12px;color:#c5c0e8}
.message{background:#29255b;color:#fff;border:2px solid #ff5478;font-size:26px;margin:15px 0}.subtle{color:#c5c0e8;font-size:20px}
.feature-grid{display:grid;grid-template-columns:1fr 1fr;gap:16px}
.feature{min-height:140px;position:relative;padding-left:68px}.feature span{font-size:31px;position:absolute;left:22px;top:23px;color:#56e1c1}
.feature h2{margin:0 0 8px}.feature p{font-size:21px;color:#d4cfee}
.slide:nth-child(4) h1{font-size:44px;margin-bottom:15px}
.slide:nth-child(4) .feature{min-height:108px;padding-top:15px;padding-bottom:11px}
.slide:nth-child(4) .feature span{top:17px}
.slide:nth-child(4) .ribbon{margin-top:13px;font-size:20px;padding:12px 18px}
.demo-grid{display:grid;grid-template-columns:1fr .85fr;gap:36px;align-items:start}
.demo-steps>div{display:flex;align-items:center;gap:20px;margin:0 0 16px;background:#211d4d;border:1px solid #453f83;border-radius:13px;padding:14px 18px;min-height:69px}
.demo-steps b{color:#56e1c1;font-size:27px}.demo-steps span{font-size:24px}
.game-shot{height:360px;overflow:hidden;border-radius:18px;border:6px solid #253b60;box-shadow:0 13px 28px #162d3b22}
.game-shot img{width:100%;height:100%;object-fit:cover;object-position:center 15%}
.two{display:grid;grid-template-columns:1fr 1fr;gap:20px;margin:30px 0 0}.two>div{min-height:160px}.two p{font-size:22px}
.night{background:#17133e;color:#f4fdff}
.night:before{background:#1789a4;opacity:.18}.night header,.night footer,.night footer b{color:#c0f3f8}.night h1{color:#ffc947}
.night .caption{color:#b6d3df}.night .screen{border-color:#4584a4}
.thanks{max-width:820px;margin-top:35px}.thanks-box{background:#211d4d;border:2px solid #56e1c1;border-radius:18px;padding:23px 28px;margin-top:35px;max-width:880px}
.thanks-box strong,.thanks-box span{display:block}.thanks-box span{font-size:23px;color:#bce8ef;margin-top:10px}.end{font-size:25px;color:#56e1c1;margin-top:35px;font-weight:800}
'''

saida = docs / 'Apresentacao-venda-NEO-MOVA.html'
saida.write_text('<!doctype html><html lang="pt-BR"><head><meta charset="utf-8">'
                 '<title>NEO MOVA | Apresentação de venda</title><style>' + css +
                 '</style></head><body>' + ''.join(slides) + '</body></html>', encoding='utf-8')
print(f'{saida}: {len(slides)} slides')
