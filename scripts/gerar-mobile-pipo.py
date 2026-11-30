#!/usr/bin/env python3
"""Gera uma apresentação mobile do Pipo sem alterar regras ou a página ESP32."""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "pipo-entrega-gelada-final.html"
OUT = ROOT / "site-pipo-mobile" / "dist"
OUT.mkdir(parents=True, exist_ok=True)

page = SOURCE.read_text(encoding="utf-8")
page = page.replace(
    '<html lang="pt-BR">',
    '<html lang="pt-BR" class="mobile-demo">',
    1,
)
page = page.replace(
    "<title>Pipo: Entrega Gelada — Aventura no Gelo</title>",
    "<title>Pipo: Entrega Gelada — Demo Mobile</title>",
    1,
)
mobile_css = r"""
/* Demo mobile: reapresenta o jogo original com controles adequados ao toque. */
html.mobile-demo body{min-height:100svh;overscroll-behavior:none}
html.mobile-demo main{max-width:760px;padding:8px 10px 16px}
html.mobile-demo .cab{padding:8px;border-radius:16px}
html.mobile-demo .top{padding:0 2px 7px}
html.mobile-demo .brand{font-size:15px}
html.mobile-demo .led-wrap{font-size:12px;padding:6px 9px}
html.mobile-demo .mobile-note{margin:0 0 8px;padding:8px 10px;border:1px solid #5272c5;border-radius:10px;background:#0b1128;color:#dceaff;font-size:14px;line-height:1.3}
html.mobile-demo .screen{border-width:3px;border-radius:12px}
html.mobile-demo .bar{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin:9px 0 0}
html.mobile-demo .bar button{min-height:54px;font-size:14px;padding:7px}
html.mobile-demo .bar #leg{grid-column:1/-1;min-height:68px;font-size:17px;touch-action:none}
html.mobile-demo .audiobar{display:none}
html.mobile-demo .bench,html.mobile-demo .physio{display:none!important}
html.mobile-demo .ov{padding:6px}
html.mobile-demo .ov-title{font-size:clamp(17px,5vw,26px)}
html.mobile-demo .ov-rule{font-size:clamp(10px,2.8vw,13px);padding:4px 6px}
html.mobile-demo .mgrid{gap:5px;margin:5px 0}
html.mobile-demo .mcard{padding:6px 7px;border-width:2px;border-radius:10px}
html.mobile-demo .mcard .mt{font-size:clamp(10px,2.7vw,14px);gap:3px}
html.mobile-demo .mcard .md{font-size:clamp(9px,2.25vw,12px)}
html.mobile-demo .badge{font-size:8px;padding:2px 4px}
html.mobile-demo .mfoot{gap:4px;padding:4px 6px;font-size:10px}
html.mobile-demo .mfoot select,html.mobile-demo .mfoot button{font-size:10px;padding:4px;min-height:30px}
html.mobile-demo .mfoot .rec{font-size:9px}
html.mobile-demo .fs-leg{min-height:62px!important;font-size:14px}
@media(max-width:390px){html.mobile-demo main{padding:5px 6px 12px}html.mobile-demo .cab{padding:6px}html.mobile-demo .mfoot{font-size:9px}html.mobile-demo .mfoot label{gap:3px}}
@media(max-height:700px) and (orientation:landscape){html.mobile-demo main{max-width:900px;padding:4px 8px}html.mobile-demo .mobile-note{padding:4px 8px;margin-bottom:4px}html.mobile-demo .top{padding-bottom:4px}html.mobile-demo .bar{margin-top:5px}html.mobile-demo .bar #leg{min-height:54px}}
"""
page = page.replace("</style>", mobile_css + "</style>", 1)
page = page.replace(
    '  <div class="screen" id="scr">',
    '  <div class="mobile-note" role="note">Demonstração por toque: segure o botão laranja para levantar a perna; solte para abaixar. O sensor físico não está conectado.</div>\n  <div class="screen" id="scr">',
    1,
)
page = page.replace(
    " const isBoard=location.protocol==='http:'&&location.hostname==='192.168.4.1';",
    " const isBoard=location.protocol==='http:'&&location.hostname==='192.168.4.1';\n if(document.documentElement.classList.contains('mobile-demo'))document.getElementById('ledTxt').textContent='TOQUE DEMO';",
    1,
)
page = page.replace(
    "ledTxt.textContent=sigOK?(conf?'PERNA NO ALTO · '+dec(M.cur)+' s':'SENSOR PRONTO'):'SEM SINAL';",
    "ledTxt.textContent=document.documentElement.classList.contains('mobile-demo')?('TOQUE DEMO'+(conf?' · PERNA NO ALTO · '+dec(M.cur)+' s':'')):(sigOK?(conf?'PERNA NO ALTO · '+dec(M.cur)+' s':'SENSOR PRONTO'):'SEM SINAL');",
    1,
)
(OUT / "index.html").write_text(page, encoding="utf-8")
audio = ROOT / "data" / "audio.ogg"
if audio.exists():
    (OUT / "audio.ogg").write_bytes(audio.read_bytes())
print(f"Demo mobile gerada em {OUT}")
