// Testes das regras que serão transferidas para o ESP32.
const {test}=require('node:test');
const assert=require('node:assert/strict');
const {criarSimulador}=require('../simulador.js');
function andar(s,passos){for(let i=0;i<passos;i++)s.avancar(.1);}
test('a viagem depende de alvo válido na faixa',()=>{
 const s=criarSimulador();s.sessao('iniciar');andar(s,10);assert.equal(s.estado.posicao,0);
 s.sensor(30);andar(s,10);assert.ok(s.estado.posicao>0);assert.equal(s.estado.led,true);
 const p=s.estado.posicao;s.sensor(85);andar(s,10);assert.equal(s.estado.posicao,p);assert.equal(s.estado.led,false);
 s.sensor(30,false);andar(s,10);assert.equal(s.estado.posicao,p);assert.equal(s.estado.distancia,null);
});
test('início repetido não zera viagem e pausa não avança',()=>{
 const s=criarSimulador();s.sensor(30);s.sessao('iniciar');andar(s,20);const p=s.estado.posicao;
 assert.equal(s.sessao('iniciar'),false);assert.equal(s.estado.posicao,p);
 s.sessao('pausar');andar(s,20);assert.equal(s.estado.posicao,p);assert.equal(s.estado.led,false);
 s.sessao('retomar');andar(s,20);assert.ok(s.estado.posicao>p);
});
test('cinco entregas únicas, conclusão e reinício',()=>{
 const s=criarSimulador();s.sensor(30);s.sessao('iniciar');andar(s,500);
 assert.equal(s.estado.entregas,5);assert.equal(s.estado.fase,'concluido');assert.equal(s.estado.posicao,s.META);assert.equal(s.estado.led,false);
 assert.equal(s.estado.eventos.filter(e=>e.tipo==='ENTREGA').length,5);
 andar(s,500);assert.equal(s.estado.entregas,5);s.sessao('iniciar');assert.equal(s.estado.entregas,0);assert.equal(s.estado.posicao,0);
});
test('controle manual pausa jogo e não é anulado pela leitura',()=>{
 const s=criarSimulador();s.sensor(30);s.sessao('iniciar');s.led('ligar');
 assert.equal(s.estado.fase,'pausado');s.sensor(85,false);assert.equal(s.estado.led,true);
 s.led('desligar');assert.equal(s.estado.led,false);assert.equal(s.led('invalido'),false);
 s.sensor(30);s.sessao('retomar');assert.equal(s.estado.modoLed,'automatico');assert.equal(s.estado.led,true);
});
test('logs limitados e origem explícita; entradas inválidas não movem',()=>{
 const s=criarSimulador();for(let i=0;i<150;i++)s.led(i%2?'ligar':'desligar');
 assert.equal(s.estado.eventos.length,100);assert.ok(s.estado.sequencia>100);
 assert.ok(s.estado.eventos.every(e=>e.origem==='SIMULADOR'));
 s.sessao('iniciar');for(const valor of [NaN,Infinity,-1,401]){s.sensor(valor);andar(s,10);assert.equal(s.estado.posicao,0);}
 s.sensor(30);s.avancar(NaN);s.avancar(-1);assert.equal(s.estado.posicao,0);
});
