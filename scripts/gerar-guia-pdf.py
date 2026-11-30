#!/usr/bin/env python3
"""Gera HTML imprimível do guia; PDF pode ser exportado via Chromium/Playwright."""
from pathlib import Path
import markdown
raiz=Path(__file__).resolve().parents[1]
fonte=(raiz/'docs/GUIA-COMPLETO.md').read_text()
md=markdown.Markdown(extensions=['tables','fenced_code','toc'],extension_configs={'toc':{'toc_depth':'2-2'}})
corpo=md.convert(fonte)
for titulo,largura in [('ID','9%'),('Caso','8%'),('Sintoma','30%'),('Camada','17%'),('Arquivo e linha inicial','55%')]:
    corpo=corpo.replace('<th>'+titulo+'</th>', '<th style="width:'+largura+'">'+titulo+'</th>')
primeira=corpo.index('<h2')
corpo='<section class="capa">'+corpo[:primeira]+'</section><nav><h2>Conteúdo</h2>'+md.toc+'</nav>'+corpo[primeira:]
css='''
@page {size:A4;margin:19mm 17mm 19mm 17mm}
*{box-sizing:border-box}body{font-family:Arial,sans-serif;font-size:10pt;line-height:1.4;color:#24322e;margin:0}
h1{font-size:48pt;letter-spacing:-2pt;color:#163e31;margin:25mm 0 10mm}h2{font-size:23pt;line-height:1.2;color:#163e31;border-top:3pt solid #d7a14c;padding-top:7mm;margin:0 0 7mm;break-before:page}h3{font-size:12.5pt;color:#163e31;margin:7mm 0 3mm;break-after:avoid}h3+p{break-after:avoid}p{margin:0 0 3mm;orphans:3;widows:3}a{color:#245d4a;text-decoration:none}strong{color:#163e31}pre{font:8.4pt/1.5 monospace;background:#f0f4f1;padding:4mm;border-left:2pt solid #97b3a3;white-space:pre-wrap;overflow-wrap:anywhere;break-inside:avoid}code{font-size:8.6pt;overflow-wrap:anywhere}table{width:100%;border-collapse:collapse;margin:4mm 0 6mm;font-size:8.5pt;table-layout:fixed}th,td{border-bottom:1px solid #ccd8d0;padding:2mm;vertical-align:top;overflow-wrap:anywhere}th{background:#163e31;color:white;text-align:left}thead{display:table-header-group}tr{break-inside:avoid}li{margin-bottom:2mm}ul,ol{padding-left:6mm}.capa{padding-top:15mm;min-height:235mm}.capa p{font-size:12pt;margin-bottom:7mm}.capa p:first-of-type{font-size:20pt;line-height:1.4}.capa p:last-child{font-size:10pt;color:#53635b}.toc ul{list-style:none;padding:0}.toc li{font-size:12pt;padding:3mm 0;border-bottom:1px solid #dce5df}nav{break-after:page}nav h2{break-before:page}figure{break-inside:avoid;margin:8mm 0}img{max-width:100%;max-height:185mm;object-fit:contain}figcaption{font-size:9pt;color:#53635b}
'''
html='<!doctype html><html lang="pt-BR"><head><meta charset="utf-8"><title>NEO MOVA — Guia completo</title><style>'+css+'</style></head><body>'+corpo+'</body></html>'
(raiz/'docs/NEO-MOVA-Guia-Completo.html').write_text(html)
print('HTML gerado. Fonte: docs/GUIA-COMPLETO.md')
