import subprocess,time,json,urllib.request,pathlib,concurrent.futures
out=pathlib.Path('/home/gabrielhenri/projects/NEO-MOVA/docs/evidencias/2026-11-18')
def run(*args): return subprocess.run(args,text=True,capture_output=True,timeout=40)
previous=run('nmcli','-g','GENERAL.CON-UUID','device','show','wlp1s0').stdout.strip()
if not previous or previous=='--': raise RuntimeError('Sem conexão anterior identificada')
report={'restauracao':False,'amostras':[]}
try:
 r=run('nmcli','device','wifi','connect','NEO-MOVA','password','neo-mova-2026','ifname','wlp1s0')
 report['conexao']={'code':r.returncode,'saida':r.stdout,'erro':r.stderr}
 if r.returncode: raise RuntimeError('Falha ao conectar AP')
 opener=urllib.request.build_opener(urllib.request.ProxyHandler({}))
 def get(path):
  t=time.monotonic()
  with opener.open('http://192.168.4.1'+path,timeout=5) as r: b=r.read();h=dict(r.headers)
  return b,h,(time.monotonic()-t)*1000
 b,_,_=get('/');(out/'pagina-real.html').write_bytes(b)
 b,_,_=get('/api/status');report['inicial']=json.loads(b)
 def frames():
  samples=[]
  for i in range(100):
   b,h,ms=get('/api/quadro')
   if len(b)!=17920:raise RuntimeError('Tamanho de quadro inválido')
   samples.append(ms)
   if i==0:(out/'quadro-real.bin').write_bytes(b)
   time.sleep(.1)
  return samples
 with concurrent.futures.ThreadPoolExecutor() as pool:
  f=pool.submit(frames)
  while not f.done():
   b,_,ms=get('/api/status');report['amostras'].append({'latencia_ms':ms,'status':json.loads(b)});time.sleep(.5)
  report['quadros_ms']=f.result()
 b,_,_=get('/api/logs');(out/'logs-reais.json').write_bytes(b)
 b,_,_=get('/api/status');report['final']=json.loads(b)
except Exception as e: report['erro']=str(e)
finally:
 r=run('nmcli','connection','up','uuid',previous,'ifname','wlp1s0');report['restauracao']=r.returncode==0
 (out/'http-bancada.json').write_text(json.dumps(report,indent=2))
 print(json.dumps({k:v for k,v in report.items() if k not in ['amostras','quadros_ms']},indent=2))
