/* Cliente de apresentação: nenhuma regra, sensor simulado ou construção de cena. */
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
