// Requer Playwright instalado fora do produto. Servidor fictício, NÃO ESP32.
const {chromium}=require(process.env.NEO_PLAYWRIGHT||'playwright');
const http=require('node:http'),fs=require('node:fs'),path=require('node:path'),assert=require('node:assert/strict');
const raiz=path.resolve(__dirname,'..'),destino=path.join(raiz,'docs/evidencias/2026-11-15');
const {criarSimulador}=require('../simulador.js'),{criarVideo}=require('../cenario.js');
const bytes=Buffer.from(criarVideo().gerarQuadro(criarSimulador().estado));
let fora=false,curto=false,sequencia=0,rejeitar=false,quadrosAtivos=0,maxQuadros=0,comandos=0;
const estado={origem:'ESP32',versao:'FIXTURE-NAO-HARDWARE',boot_id:'fixture-1',uptime_ms:123,sensor:{valido:true,distancia_cm:35,idade_ms:20},jogo:{fase:'pronto',vidas:3,pontos:0,combo:0},led:{modo:'automatico',ligado:false},video:{formato:'indexed2-320x224-v1',sequencia:0},metricas:{fixture:'dados fictícios de teste'}};
const servidor=http.createServer(async(req,res)=>{
 if(req.url.startsWith('/api/')){
  if(fora){res.writeHead(503);res.end('{"erro":"fixture desconectada"}');return;}
  if(req.url==='/api/quadro'){
   quadrosAtivos++;maxQuadros=Math.max(maxQuadros,quadrosAtivos);
   res.writeHead(200,{'Content-Type':'application/octet-stream','X-Quadro-Formato':estado.video.formato,'X-Quadro-Sequencia':String(++sequencia),'X-Boot-Id':estado.boot_id});
   setTimeout(()=>{res.end(curto?bytes.subarray(0,50):bytes);quadrosAtivos--;},80);return;
  }
  if(req.method==='POST'){
   comandos++;let texto='';for await(const parte of req)texto+=parte;
   if(rejeitar){res.writeHead(409,{'Content-Type':'application/json'});res.end('{"erro":"rejeitado pela fixture"}');return;}
   const c=JSON.parse(texto);
   if(c.acao){estado.jogo.fase={iniciar:'jogando',pausar:'pausado',retomar:'jogando'}[c.acao];if(c.acao==='retomar'){estado.led.modo='automatico';estado.led.ligado=false;}}
   if(c.modo){estado.led.modo=c.modo;estado.led.ligado=c.modo==='ligar';if(c.modo!=='automatico'&&estado.jogo.fase==='jogando')estado.jogo.fase='pausado';}
  }
  res.writeHead(200,{'Content-Type':'application/json'});res.end(JSON.stringify(req.url==='/api/logs'?{origem:'ESP32',boot_id:estado.boot_id,eventos:[]}:estado));return;
 }
 if(req.url==='/embarcado'){
  const h=fs.readFileSync(path.join(raiz,'firmware/neo_mova/pagina.h'),'utf8');
  const pagina=h.split('R"NEOMOVA(')[1].split(')NEOMOVA";')[0];res.writeHead(200,{'Content-Type':'text/html'});res.end(pagina);return;
 }
 const arquivo=path.join(raiz,req.url==='/'?'index.html':req.url);
 if(!arquivo.startsWith(raiz+'/')){res.writeHead(403);res.end();return;}
 try{const tipo={'.html':'text/html','.js':'application/javascript','.css':'text/css'}[path.extname(arquivo)]||'application/octet-stream';const conteudo=fs.readFileSync(arquivo);res.writeHead(200,{'Content-Type':tipo});res.end(conteudo);}catch{res.writeHead(404);res.end();}
});
(async()=>{
 await new Promise(r=>servidor.listen(0,'127.0.0.1',r));const url=`http://127.0.0.1:${servidor.address().port}`;
 const browser=await chromium.launch({executablePath:'/usr/bin/chromium',headless:true,args:['--disable-dev-shm-usage']});
 const page=await browser.newPage({viewport:{width:1280,height:1000}}),erros=[];page.on('pageerror',e=>erros.push(e.message));
 try{
  await page.goto(url);await page.screenshot({path:destino+'/previa-desktop.png',fullPage:true});
  await page.locator('#iniciar').click();
  await page.waitForTimeout(150);assert.ok(await page.locator('canvas').count());
  await page.setViewportSize({width:390,height:844});await page.screenshot({path:destino+'/previa-mobile.png',fullPage:true});
  assert.equal(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),true);
  await page.goto(url+'/cliente/index.html');await page.waitForFunction(()=>document.querySelector('#quadroEstado').textContent.includes('recebido'));
  await page.getByRole('button',{name:'Iniciar',exact:true}).click();await page.waitForFunction(()=>document.querySelector('#fase').textContent==='jogando');
  await page.getByRole('button',{name:'Ligar',exact:true}).click();await page.waitForFunction(()=>document.querySelector('#fase').textContent==='pausado'&&document.querySelector('#led').textContent.includes('ligado'));
  await page.getByRole('button',{name:'Retomar',exact:true}).click();await page.waitForFunction(()=>document.querySelector('#fase').textContent==='jogando');
  estado.sensor={valido:false,distancia_cm:null,idade_ms:30};await page.waitForFunction(()=>document.querySelector('#sensor').textContent.includes('inválida'));
  assert.equal(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),true);
  const rotulo=()=>page.evaluate(()=>{const p=document.createElement('p');p.id='fixture';p.textContent='TESTE DE INTERFACE • HTTP FICTÍCIO • NÃO É HARDWARE';p.style='padding:12px;background:#f5a15f;color:#08110d;font-weight:bold';document.querySelector('main').prepend(p);});
  await rotulo();await page.screenshot({path:destino+'/cliente-mobile-fixture.png',fullPage:true});
  await page.setViewportSize({width:1280,height:1000});await page.screenshot({path:destino+'/cliente-desktop-fixture.png',fullPage:true});
  curto=true;await page.waitForFunction(()=>document.querySelector('#quadroEstado').textContent.includes('incompleto'));assert.equal(await page.locator('canvas').evaluate(e=>e.classList.contains('antigo')),true);
  curto=false;await page.waitForFunction(()=>document.querySelector('#quadroEstado').textContent.includes('recebido'));
  rejeitar=true;await page.getByRole('button',{name:'Pausar',exact:true}).click();await page.waitForFunction(()=>document.querySelector('#comando').textContent.includes('sem confirmação'));assert.equal(estado.jogo.fase,'jogando');rejeitar=false;
  await page.waitForFunction(()=>!document.querySelector('[data-valor="pausar"]').disabled);
  fora=true;await page.waitForFunction(()=>document.querySelector('#conexao').textContent.includes('Sem confirmação'));await page.screenshot({path:destino+'/cliente-desconectado-fixture.png',fullPage:true});
  assert.equal(await page.locator('[data-valor="pausar"]').isDisabled(),true);
  fora=false;estado.boot_id='fixture-2';sequencia=0;await page.waitForFunction(()=>document.querySelector('#conexao').textContent.includes('fixture-2'));await page.waitForFunction(()=>document.querySelector('#quadroEstado').textContent.includes('recebido'));
  await page.evaluate(()=>window.dispatchEvent(new Event('blur')));await page.waitForFunction(()=>document.querySelector('#fase').textContent==='pausado');
  assert.equal(maxQuadros,1);assert.equal(erros.length,0,JSON.stringify(erros));assert.ok(comandos>=5);
  await page.goto(url+'/embarcado');await page.waitForFunction(()=>document.querySelector('#quadroEstado').textContent.includes('recebido'));
  assert.equal(await page.locator('script[src],link[rel=stylesheet]').count(),0);
  console.log('Página embarcada sem recursos externos aprovada.');
  console.log('Chromium: prévia desktop/mobile; cliente HTTP fictício; início, LED manual, retomada, sensor inválido, quadro truncado, rejeição, desconexão, reboot e pausa por blur aprovados. Sem overflow horizontal a 390px. Um quadro em voo. Sem erros JS.');
 }finally{await browser.close();servidor.close();}
})().catch(e=>{console.error(e);servidor.close();process.exitCode=1;});
