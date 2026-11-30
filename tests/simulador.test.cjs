// Testes das decisões que serão portadas para C++. Não validam hardware.
const {test}=require('node:test');const assert=require('node:assert/strict');
const {criarSimulador}=require('../simulador.js');
function iniciar(){const s=criarSimulador();s.sessao('iniciar');s.estado.saque=0;return s;}
function passos(s,n){for(let i=0;i<n;i++)s.avancar(.01);}
test('distância controla extremos e leitura inválida congela física',()=>{
 const s=iniciar();s.sensor(10);assert.equal(s.estado.raquete,24);s.sensor(60);assert.equal(s.estado.raquete,296);
 s.sensor(35);assert.equal(s.estado.raquete,160);const antes={...s.estado.bola};s.sensor(NaN);passos(s,100);
 assert.deepEqual(s.estado.bola,antes);assert.equal(s.estado.vidas,3);assert.equal(s.estado.valido,false);
 s.sensor(35);passos(s,1);assert.notEqual(s.estado.bola.y,antes.y);
});
test('passo fixo independe do agrupamento de quadros',()=>{
 const a=iniciar(),b=iniciar();for(let i=0;i<50;i++)a.avancar(.02);for(let i=0;i<100;i++)b.avancar(.01);
 assert.equal(a.estado.passos,100);assert.deepEqual(a.estado.bola,b.estado.bola);
 a.avancar(-1);a.avancar(NaN);assert.equal(a.estado.passos,100);
});
test('paredes refletem a bola e disparam pulso do LED',()=>{
 const s=iniciar();Object.assign(s.estado.bola,{x:7,y:150,vx:-100,vy:0});s.avancar(.01);
 assert.equal(s.estado.bola.x,7);assert.equal(s.estado.bola.vx,100);assert.equal(s.estado.led,true);
 passos(s,20);assert.equal(s.estado.led,false);
});
test('raquete rebate por cima, varia ângulo e não rebate por baixo',()=>{
 const s=iniciar();Object.assign(s.estado.bola,{x:178,y:197,vx:0,vy:100});s.avancar(.02);
 assert.ok(s.estado.bola.vy<0);assert.ok(s.estado.bola.vx>0);
 Object.assign(s.estado.bola,{x:160,y:207,vx:0,vy:-100});s.avancar(.01);assert.equal(s.estado.bola.vy,-100);
});
test('bloco destruído pontua uma vez e último bloco encerra',()=>{
 const s=iniciar();const b=s.estado.blocos[16];Object.assign(s.estado.bola,{x:b.x+15,y:b.y+b.a+4,vx:0,vy:-100});s.avancar(.02);
 assert.equal(s.estado.destruidos,1);assert.equal(s.estado.pontos,10);assert.equal(b.ativo,false);assert.ok(s.estado.bola.vy>0);
 s.estado.blocos.forEach((b,i)=>b.ativo=i===17);s.estado.destruidos=23;const ultimo=s.estado.blocos[17];
 Object.assign(s.estado.bola,{x:ultimo.x+15,y:ultimo.y+ultimo.a+4,vx:0,vy:-100});s.avancar(.02);
 assert.equal(s.estado.fase,'concluido');assert.equal(s.estado.destruidos,24);assert.equal(s.estado.led,false);
});
test('perder três bolas encerra, reiniciar repõe blocos e vidas',()=>{
 const s=iniciar();for(let i=0;i<3;i++){s.estado.saque=0;s.estado.bola.y=230;s.avancar(.01);}
 assert.equal(s.estado.fase,'perdeu');assert.equal(s.estado.vidas,0);
 assert.equal(s.sessao('iniciar'),true);assert.equal(s.estado.vidas,3);assert.equal(s.estado.blocos.filter(b=>b.ativo).length,24);
});
test('pausa, início duplicado, LED manual e retomada',()=>{
 const s=iniciar();s.estado.pontos=50;assert.equal(s.sessao('iniciar'),false);assert.equal(s.estado.pontos,50);
 s.led('ligar');const antes={...s.estado.bola};passos(s,50);assert.deepEqual(s.estado.bola,antes);assert.equal(s.estado.led,true);
 s.sensor(35,false);assert.equal(s.estado.led,true);s.led('desligar');assert.equal(s.estado.led,false);
 assert.equal(s.led('x'),false);s.sensor(35);s.sessao('retomar');assert.equal(s.estado.modoLed,'automatico');
});
test('buffer limitado identifica simulação e custo conta verificações reais',()=>{
 const s=iniciar();passos(s,5);assert.ok(s.estado.testesColisao>0);
 for(let i=0;i<150;i++)s.led('ligar');assert.equal(s.estado.eventos.length,100);
 assert.ok(s.estado.eventos.every(e=>e.origem==='SIMULADOR'));
});
