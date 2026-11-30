// Verificação de integração sem navegador. Não substitui inspeção visual real.
const {test}=require('node:test');
const assert=require('node:assert/strict');
const fs=require('node:fs');
const vm=require('node:vm');
const path=require('node:path');
const pasta=path.resolve(__dirname,'..');
function ambiente(){
 const elementos=new Map();
 function elemento(id){
  if(elementos.has(id))return elementos.get(id);
  const classes=new Set();
  const e={textContent:'',innerHTML:'',hidden:false,disabled:false,value:id==='distancia'?'85':'',checked:false,style:{},dataset:{},eventos:{},atributos:{},
   classList:{toggle(c,sim){if(sim)classes.add(c);else classes.delete(c);},contains(c){return classes.has(c);}},
   addEventListener(nome,fn){(this.eventos[nome]??=[]).push(fn);},
   disparar(nome,dados={}){for(const fn of this.eventos[nome]??[])fn({preventDefault(){},target:this,...dados});},
   querySelector(seletor){return elemento(id+' '+seletor);},
   setAttribute(k,v){this.atributos[k]=v;},
   setPointerCapture(){},closest(){return null;},click(){this.disparar('click');}};
  elementos.set(id,e);return e;
 }
 const botoes=['ligar','desligar','automatico'].map(m=>{const e=elemento('led-'+m);e.dataset.led=m;return e;});
 const chamadas=[];
 const ctx=new Proxy({}, {get(alvo,k){if(k in alvo)return alvo[k];return (...args)=>{chamadas.push(k);if(k==='createLinearGradient')return {addColorStop(){}};};},set(a,k,v){a[k]=v;return true;}});
 elemento('cenario').getContext=()=>ctx;
 const documento=elemento('documento');
 Object.assign(documento,{hidden:false,getElementById:elemento,querySelectorAll:()=>botoes,createElement:()=>elemento('download')});
 let passo,quadro;
 const sandbox={document:documento,window:elemento('janela'),performance:{now:()=>500},matchMedia:()=>({matches:false}),
  setInterval:fn=>{passo=fn;},requestAnimationFrame:fn=>{quadro=fn;},setTimeout:fn=>fn(),Blob,URL:{createObjectURL:()=> 'blob:simulado',revokeObjectURL(){}}};
 const contexto=vm.createContext(sandbox);
 for(const arquivo of ['simulador.js','cenario.js','pagina.js'])vm.runInContext(fs.readFileSync(path.join(pasta,arquivo),'utf8'),contexto,{filename:arquivo});
 return {elemento,passo:()=>passo(),quadro:()=>quadro(500),chamadas,contexto};
}
test('página inicializa, desenha e executa os controles',()=>{
 const a=ambiente(),e=a.elemento;
 a.quadro();assert.ok(a.chamadas.includes('fill'));assert.equal(e('estado-jogo').textContent,'Pronto para partir');
 e('partir').click();assert.equal(e('convite').hidden,true);assert.equal(e('pausar').disabled,false);
 e('segurar').disparar('pointerdown',{button:0,pointerId:1});a.passo();assert.equal(e('estado-jogo').textContent,'Navegando pela vila');assert.equal(e('led-estado').textContent,'Ligado');
 e('segurar').disparar('pointerup');a.passo();assert.equal(e('led-estado').textContent,'Desligado');
 e('distancia').value='30';e('distancia').disparar('input');e('falha').checked=true;e('falha').disparar('change');
 assert.equal(e('leitura').textContent,'Sem eco');assert.equal(e('estado-jogo').textContent,'Aguardando leitura válida');
 e('falha').checked=false;e('falha').disparar('change');
 e('led-ligar').click();assert.equal(e('pausar').textContent,'Retomar');assert.equal(e('led-estado').textContent,'Ligado');
 e('pausar').click();for(let i=0;i<500;i++)a.passo();a.quadro();
 assert.equal(e('entregas').textContent,5);assert.equal(e('convite').hidden,false);assert.equal(e('partir').textContent,'Viajar de novo →');
 e('baixar').click();assert.equal(e('download').download,'neo-mova-log-SIMULADO.txt');
 e('partir').click();assert.equal(e('entregas').textContent,0);
 assert.match(e('logs').textContent,/SIM/);
});
test('perder foco solta o controle e tecla em campo não ativa movimento',()=>{
 const a=ambiente(),e=a.elemento;e('partir').click();
 e('documento').disparar('keydown',{code:'Space',target:{closest:()=>true}});a.passo();assert.equal(e('led-estado').textContent,'Desligado');
 e('documento').disparar('keydown',{code:'Space'});a.passo();assert.equal(e('led-estado').textContent,'Ligado');
 e('janela').disparar('blur');a.passo();assert.equal(e('led-estado').textContent,'Desligado');
});
