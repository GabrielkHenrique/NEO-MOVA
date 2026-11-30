// DOM e Canvas substitutos verificam integração; não são um navegador real.
const {test}=require('node:test');const assert=require('node:assert/strict');
const fs=require('node:fs'),vm=require('node:vm'),path=require('node:path');
function ambiente(){
 const elementos=new Map();
 function el(id){
  if(elementos.has(id))return elementos.get(id);
  const e={value:id==='distancia'?'35':'',checked:false,style:{},dataset:{},atributos:{},eventos:{},classList:{toggle(){}},
   addEventListener(k,f){(this.eventos[k]??=[]).push(f);},disparar(k,d={}){for(const f of this.eventos[k]??[])f({target:this,preventDefault(){},...d});},
   closest(){return null;},setAttribute(k,v){this.atributos[k]=v;},setPointerCapture(){},focus(){this.focado=true;},getBoundingClientRect(){return {left:0,width:320};},click(){this.disparar('click');}};
  elementos.set(id,e);return e;
 }
 const ctx={createImageData(l,a){return {data:new Uint8ClampedArray(l*a*4)};},putImageData(){}};el('cenario').getContext=()=>ctx;
 const botoes=['ligar','desligar','automatico'].map(m=>{const b=el('led-'+m);b.dataset.led=m;return b;});
 const doc=el('documento');Object.assign(doc,{getElementById:el,querySelectorAll:()=>botoes,createElement:()=>el('download')});
 let proximo;
 const contexto=vm.createContext({document:doc,window:el('janela'),Blob,URL:{createObjectURL:()=> 'blob:sim',revokeObjectURL(){}},setTimeout:f=>f(),requestAnimationFrame:f=>proximo=f});
 for(const nome of ['simulador.js','cenario.js','pagina.js'])vm.runInContext(fs.readFileSync(path.resolve(__dirname,'..',nome),'utf8'),contexto);
 return {el,quadro:t=>proximo(t),contexto};
}
test('página inicia, move, pausa, falha e exporta com origem simulada',()=>{
 const a=ambiente(),e=a.el;e('iniciar').click();a.quadro(100);assert.equal(e('convite').hidden,true);
 e('cenario').disparar('pointermove',{pointerType:'mouse',clientX:0});assert.equal(e('distancia').value,10);
 e('falha').checked=true;e('falha').disparar('change');assert.equal(e('distancia-valor').textContent,'—');assert.equal(e('alerta').hidden,false);
 e('falha').checked=false;e('falha').disparar('change');
 e('led-ligar').click();assert.equal(e('status').textContent,'PARTIDA PAUSADA');
 e('pausar').click();a.quadro(200);assert.notEqual(e('status').textContent,'PARTIDA PAUSADA');
 e('baixar').click();assert.equal(e('download').download,'neo-mova-arcade-SIMULADO.txt');
 assert.match(e('logs').textContent,/SIM/);
});
test('teclado funciona, campos não são interceptados e perder foco pausa',()=>{
 const a=ambiente(),e=a.el;e('iniciar').click();a.quadro(100);
 e('documento').disparar('keydown',{code:'ArrowRight'});a.quadro(150);assert.ok(Number(e('distancia').value)>35);
 e('documento').disparar('keyup',{code:'ArrowRight'});const antes=e('distancia').value;
 e('documento').disparar('keydown',{code:'ArrowLeft',target:{closest:()=>true}});a.quadro(200);assert.equal(e('distancia').value,antes);
 e('janela').disparar('blur');assert.equal(e('status').textContent,'PARTIDA PAUSADA');
});

test('início por espaço atualiza a página imediatamente e retomar devolve foco',()=>{
 const a=ambiente(),e=a.el;
 e('documento').disparar('keydown',{code:'Space',repeat:false});
 assert.equal(e('convite').hidden,true);assert.equal(e('cenario').focado,true);
 e('pausar').click();e('cenario').focado=false;e('pausar').click();
 assert.equal(e('cenario').focado,true);assert.notEqual(e('status').textContent,'PARTIDA PAUSADA');
});
test('mudar foco para um controle libera uma seta que estava pressionada',()=>{
 const a=ambiente(),e=a.el;e('iniciar').click();a.quadro(100);
 e('documento').disparar('keydown',{code:'ArrowRight'});a.quadro(150);
 const antes=e('distancia').value;
 e('documento').disparar('focusin',{target:{closest:()=>true}});a.quadro(200);
 assert.equal(e('distancia').value,antes);
});
test('sensor tem estado independente e região viva não repete texto sem mudança',()=>{
 const a=ambiente(),e=a.el;let texto=e('status').textContent,escritas=0;
 Object.defineProperty(e('status'),'textContent',{get:()=>texto,set:v=>{texto=v;escritas++;}});
 a.quadro(100);a.quadro(200);assert.equal(escritas,0);
 assert.match(e('sensor-status').textContent,/LEITURA VÁLIDA/);
 e('falha').checked=true;e('falha').disparar('change');
 assert.match(e('sensor-status').textContent,/SEM LEITURA/);
 assert.match(e('distancia').atributos['aria-valuetext'],/sem leitura/);
 assert.equal(e('vidas').atributos['aria-label'],'3 de 3 vidas');
});
