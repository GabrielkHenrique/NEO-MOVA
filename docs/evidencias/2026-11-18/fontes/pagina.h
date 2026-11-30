// Gerado por scripts/gerar-pagina.py; editar cliente/.
#pragma once
static const char PAGINA[] = R"NEOMOVA(<!doctype html>
<html lang="pt-BR"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><title>NEO MOVA • ESP32</title><style>:root{color-scheme:dark;--fundo:#08110d;--painel:#111f17;--linha:#304328;--texto:#c5ed79;--acento:#f5a15f}*{box-sizing:border-box}body{margin:0;background:var(--fundo);color:var(--texto);font:16px/1.6 system-ui,sans-serif}main{max-width:1160px;margin:auto;padding:40px 28px}header{border-bottom:1px solid var(--linha);padding-bottom:20px}.etiqueta{font:12px monospace;letter-spacing:.18em}h1{font-size:clamp(36px,7vw,70px);line-height:1.1;letter-spacing:-.05em;margin:16px 0}em{font-style:normal;color:var(--acento)}header p{margin:0}.layout{display:grid;grid-template-columns:minmax(0,1.7fr) minmax(280px,1fr);gap:24px;margin:24px 0}.tela,section#painel{border:1px solid var(--linha);padding:20px;background:var(--painel);min-width:0}canvas{display:block;width:100%;height:auto;aspect-ratio:320/224;image-rendering:pixelated;background:var(--fundo);border:1px solid var(--linha)}canvas.antigo{opacity:.45}.placar{display:flex;gap:12px;flex-wrap:wrap;border-top:1px solid var(--linha);padding-top:16px;font:14px monospace}h2{font-size:20px;margin:0 0 16px}h3{font-size:14px;text-transform:uppercase;letter-spacing:.1em;margin:22px 0 8px}.botoes{display:flex;flex-wrap:wrap;gap:8px}button{font:inherit;min-height:44px;padding:8px 13px;border:1px solid var(--texto);background:transparent;color:var(--texto);cursor:pointer;border-radius:3px}button:hover:not(:disabled){background:var(--texto);color:var(--fundo)}button:disabled{opacity:.4;cursor:not-allowed}:focus-visible{outline:3px solid var(--acento);outline-offset:4px}.ajuda,footer{font-size:14px;color:#acb69d}#conexao{border-left:3px solid var(--acento);padding:8px 14px;background:var(--painel)}#quadroEstado,#comando{font-size:14px;min-height:23px}pre{white-space:pre-wrap;overflow-wrap:anywhere;font-size:12px}details{border-top:1px solid var(--linha);padding:16px 0}summary{cursor:pointer;min-height:44px}footer{margin-top:20px}.salto{position:absolute;left:12px;top:-80px;background:var(--texto);color:var(--fundo);padding:8px}.salto:focus{top:8px}@media(max-width:760px){main{padding:24px 16px}.layout{grid-template-columns:1fr}.tela,section#painel{padding:14px}}@media(prefers-reduced-motion:reduce){*{scroll-behavior:auto}}
</style></head>
<body><a class="salto" href="#painel">Pular para os controles</a><main>
<header><span class="etiqueta">TERMINAL HTTP / ESP32</span><h1>NEO <em>MOVA</em></h1><p>Quebra-blocos controlado por distância.</p></header>
<p id="conexao" role="status">Conectando ao ESP32…</p>
<div class="layout"><section class="tela" aria-label="Vídeo recebido da placa"><canvas id="video" width="320" height="224" aria-label="Quadro do jogo produzido pelo ESP32"></canvas><p id="quadroEstado" role="status">Aguardando quadro da placa.</p><div class="placar"><span id="fase">Estado desconhecido</span><span id="pontos">Pontos —</span><span id="vidas">Vidas —</span><span id="combo">Combo —</span></div></section>
<section id="painel" tabindex="-1"><h2>Painel da placa</h2><p id="sensor">Sensor: desconhecido</p><p id="led">LED: desconhecido</p><p class="ajuda">Mova o alvo entre 10 e 60 cm do sensor. Mouse e teclado não movem a raquete neste cliente.</p>
<h3>Partida</h3><div class="botoes"><button data-rota="sessao" data-valor="iniciar" disabled>Iniciar</button><button data-rota="sessao" data-valor="pausar" disabled>Pausar</button><button data-rota="sessao" data-valor="retomar" disabled>Retomar</button></div>
<h3>LED</h3><div class="botoes"><button data-rota="led" data-valor="ligar" disabled>Ligar</button><button data-rota="led" data-valor="desligar" disabled>Desligar</button><button data-rota="led" data-valor="automatico" disabled>Automático</button></div><p class="ajuda">LED manual pausa a partida. Retomar restaura o automático.</p><p id="comando" role="status">Comandos aguardam confirmação da placa.</p><button id="logs">Baixar logs da placa</button>
</section></div><details><summary>Métricas recebidas</summary><pre id="metricas">Aguardando dados.</pre></details><footer>Sem simulação e sem movimento interpolado. Logs e partida são voláteis. Perder conexão não confirma pausa.</footer>
</main><script>/* Cliente de apresentação: nenhuma regra, sensor simulado ou construção de cena. */
(function(raiz){
'use strict';
const FORMATO='indexed2-320x224-v1',TAMANHO=17920;
const PALETA=[[8,17,13],[48,67,40],[197,237,121],[245,161,95]];
function validarStatus(s){
 if(!s||s.origem!=='ESP32'||typeof s.boot_id!=='string'||!s.boot_id||!Number.isFinite(s.uptime_ms)||
 !s.sensor||typeof s.sensor.valido!=='boolean'||(s.sensor.valido&&!Number.isFinite(s.sensor.distancia_cm))||
 !s.jogo||!['pronto','jogando','pausado','concluido','perdeu'].includes(s.jogo.fase)||
 !['pontos','vidas','combo'].every(k=>Number.isFinite(s.jogo[k]))||!s.led||typeof s.led.ligado!=='boolean'||
 !['ligar','desligar','automatico'].includes(s.led.modo)||s.video?.formato!==FORMATO)throw Error('Estado incompatível');
 return s;
}
function validarQuadro(bytes,cab,boot,ultima){
 const seqTexto=cab.get('X-Quadro-Sequencia'),seq=Number(seqTexto);
 if(bytes.byteLength!==TAMANHO||cab.get('X-Quadro-Formato')!==FORMATO||cab.get('X-Boot-Id')!==boot||
 !seqTexto||!/^\d+$/.test(seqTexto)||!Number.isSafeInteger(seq)||seq<=ultima)throw Error('Quadro incompleto, antigo ou incompatível');
 return seq;
}
async function requisitar(url,opcoes={},fetcher=fetch){
 const controle=new AbortController(),timer=setTimeout(()=>controle.abort(),2500);
 try{
  const r=await fetcher(url,{...opcoes,cache:'no-store',signal:controle.signal});
  if(!r.ok){let detalhe='';try{detalhe=(await r.json()).erro||'';}catch{}throw Error(`HTTP ${r.status}${detalhe?': '+detalhe:''}`);}
  const dados=url==='/api/quadro'?await r.arrayBuffer():await r.json();return {dados,cab:r.headers};
 }finally{clearTimeout(timer);}
}
function iniciar(doc){
 const el=id=>doc.getElementById(id),escrever=(id,t)=>{if(el(id).textContent!==t)el(id).textContent=t;};
 const canvas=el('video'),ctx=canvas.getContext('2d'),imagem=ctx.createImageData(320,224);
 const botoes=[...doc.querySelectorAll('[data-rota]')];
 let estado=null,boot=null,seq=-1,ultimoStatus=0,ultimoQuadro=0,ocupado=false,geracao=0,statusEmVoo=false;
 function controles(){botoes.forEach(b=>{b.disabled=ocupado||!estado||(b.dataset.rota==='sessao'&&!({iniciar:['pronto','concluido','perdeu'],pausar:['jogando'],retomar:['pausado']}[b.dataset.valor].includes(estado.jogo.fase)));});}
 function antigo(msg){canvas.classList.add('antigo');escrever('quadroEstado',msg);}
 function falha(e){estado=null;geracao++;controles();escrever('conexao','Sem confirmação recente do ESP32. '+e.message);escrever('sensor','Sensor: desconhecido; dados anteriores não são atuais.');escrever('led','LED: desconhecido');escrever('fase','Partida: estado desconhecido');antigo('Quadro antigo ou indisponível. Pausa não confirmada.');}
 function aplicar(s){
  validarStatus(s);
  if(boot!==s.boot_id){boot=s.boot_id;seq=-1;geracao++;ultimoQuadro=0;ctx.clearRect(0,0,320,224);antigo('Novo boot; aguardando quadro.');}
  estado=s;ultimoStatus=Date.now();escrever('conexao','ESP32 respondeu • boot '+boot);
  escrever('sensor',s.sensor.valido?`Sensor: ${s.sensor.distancia_cm.toFixed(1)} cm • amostra há ${s.sensor.idade_ms} ms`:'Sensor: leitura inválida; física congelada.');
  escrever('led',`LED: ${s.led.ligado?'ligado':'desligado'} • ${s.led.modo}`);escrever('fase',s.jogo.fase);
  escrever('pontos',`Pontos ${s.jogo.pontos}`);escrever('vidas',`Vidas ${s.jogo.vidas}`);escrever('combo',`Combo ${Math.min(s.jogo.combo,5)}×`);
  escrever('metricas',JSON.stringify(s.metricas,null,2));controles();
 }
 async function consultar(){
  if(!ocupado&&!statusEmVoo){statusEmVoo=true;const g=geracao;
   try{const {dados}=await requisitar('/api/status');if(g===geracao&&!ocupado)aplicar(dados);}catch(e){if(g===geracao&&!ocupado)falha(e);}finally{statusEmVoo=false;}}
  setTimeout(consultar,500);
 }
 async function quadro(){
  if(estado&&!doc.hidden){const g=geracao,b=boot;
   try{const {dados,cab}=await requisitar('/api/quadro');if(g!==geracao||b!==boot)return;
    const novaSeq=validarQuadro(dados,cab,boot,seq),bytes=new Uint8Array(dados);
    for(let i=0;i<71680;i++){const cor=PALETA[(bytes[i>>2]>>((3-(i&3))*2))&3];imagem.data.set([...cor,255],i*4);}
    ctx.putImageData(imagem,0,0);seq=novaSeq;ultimoQuadro=Date.now();canvas.classList.remove('antigo');escrever('quadroEstado',`Quadro ${seq} recebido da placa.`);
   }catch(e){antigo('Vídeo indisponível: '+e.message);}
   finally{setTimeout(quadro,100);} // Apenas um pedido de vídeo em voo; teto inferior a 10 fps.
  }else setTimeout(quadro,250);
 }
 async function comando(rota,valor){
  if(ocupado||!estado)return;ocupado=true;geracao++;controles();escrever('comando','Aguardando confirmação…');
  try{const {dados}=await requisitar('/api/'+rota,{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({[rota==='led'?'modo':'acao']:valor})});aplicar(dados);escrever('comando','Comando confirmado pelo ESP32.');}
  catch(e){falha(e);escrever('comando','Comando sem confirmação: '+e.message+' Consulte o estado antes de repetir.');}
  finally{ocupado=false;controles();}
 }
 botoes.forEach(b=>b.addEventListener('click',()=>comando(b.dataset.rota,b.dataset.valor)));
 el('logs').addEventListener('click',async()=>{
  try{const {dados}=await requisitar('/api/logs');if(dados.origem!=='ESP32'||!Array.isArray(dados.eventos))throw Error('Logs incompatíveis');
   const url=URL.createObjectURL(new Blob([JSON.stringify(dados,null,2)],{type:'application/json'})),a=doc.createElement('a');a.href=url;a.download='neo-mova-'+dados.boot_id+'.json';a.click();setTimeout(()=>URL.revokeObjectURL(url),1000);
  }catch(e){escrever('comando','Falha ao baixar logs: '+e.message);}
 });
 function pausar(){if(estado?.jogo.fase==='jogando')comando('sessao','pausar');}
 doc.addEventListener('visibilitychange',()=>{if(doc.hidden)pausar();});raiz.addEventListener('blur',pausar);
 setInterval(()=>{if(estado&&Date.now()-ultimoStatus>3500)falha(Error('Estado vencido.'));if(ultimoQuadro&&Date.now()-ultimoQuadro>3500)antigo('Quadro antigo; aguardando vídeo atual.');},500);
 consultar();quadro();
}
if(typeof module!=='undefined')module.exports={validarStatus,validarQuadro,requisitar};
if(typeof document!=='undefined')iniciar(document);
})(globalThis);
</script></body></html>
)NEOMOVA";
