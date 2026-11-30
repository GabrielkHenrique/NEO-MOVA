#!/usr/bin/env python3
"""Renderiza o HTML editável do relatório em PDF A4 e verifica limites de página."""
import base64
import json
from pathlib import Path
import shutil
import subprocess
import time
import urllib.request

ROOT = Path(__file__).resolve().parents[1]
HTML = ROOT / 'docs/PROJETO-TDE-2026-11-24.html'
PDF = HTML.with_suffix('.pdf')
PORT = 9527

def main():
    binary = shutil.which('chromedriver')
    if not binary:
        raise SystemExit('chromedriver não encontrado')
    driver = subprocess.Popen([binary, f'--port={PORT}', '--allowed-ips=127.0.0.1'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    session = None
    def call(method, path, payload=None):
        data = None if payload is None else json.dumps(payload).encode()
        req = urllib.request.Request(f'http://127.0.0.1:{PORT}'+path, data=data, method=method, headers={'Content-Type':'application/json'})
        with urllib.request.urlopen(req, timeout=60) as response:
            obj = json.load(response)
        if isinstance(obj.get('value'),dict) and 'error' in obj['value']:
            raise RuntimeError(obj['value'])
        return obj['value']
    try:
        for attempt in range(50):
            try:
                call('GET','/status'); break
            except OSError:
                time.sleep(.1)
        created = call('POST','/session',{'capabilities':{'alwaysMatch':{'browserName':'chrome','goog:chromeOptions':{'args':['--headless=new','--no-sandbox','--disable-dev-shm-usage']}}}})
        session = created['sessionId']
        prefix = f'/session/{session}'
        call('POST',prefix+'/url',{'url':HTML.as_uri()})
        layout = call('POST',prefix+'/execute/sync',{'script':'''return [...document.querySelectorAll('.page')].map((p,i)=>{const r=p.getBoundingClientRect(), f=p.querySelector('.foot').getBoundingClientRect(); const elems=[...p.children].filter(x=>!x.classList.contains('foot'));return {page:i+1, overflow:p.scrollHeight>p.clientHeight, contentBottom:Math.max(...elems.map(x=>x.getBoundingClientRect().bottom))-r.top, footerTop:f.top-r.top, brokenImages:[...p.querySelectorAll('img')].filter(x=>!x.complete||!x.naturalWidth).length}})''','args':[]})
        for row in layout:
            if row['overflow'] or row['contentBottom'] > row['footerTop']-8 or row['brokenImages']:
                raise RuntimeError(f'Página inválida: {row}')
        result = call('POST',prefix+'/goog/cdp/execute',{'cmd':'Page.printToPDF','params':{'printBackground':True,'preferCSSPageSize':True,'displayHeaderFooter':False}})
        PDF.write_bytes(base64.b64decode(result['data']))
        print(json.dumps({'pdf':str(PDF),'pages':len(layout),'layout':layout},ensure_ascii=False,indent=2))
    finally:
        if session:
            try: call('DELETE',f'/session/{session}')
            except Exception: pass
        driver.terminate()
        try: driver.wait(timeout=5)
        except subprocess.TimeoutExpired: driver.kill()

if __name__=='__main__': main()
