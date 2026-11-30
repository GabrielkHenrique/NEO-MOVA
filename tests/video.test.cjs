// Verifica o quadro que será produzido na placa, sem Canvas e sem navegador.
const {test}=require('node:test'),assert=require('node:assert/strict');
const {criarVideo}=require('../cenario.js');const {criarSimulador}=require('../simulador.js');
function cor(q,x,y){const i=y*320+x;return(q[i>>2]>>((3-(i&3))*2))&3;}
test('quadro de 2 bits tem tamanho exato, bola e blocos desenhados',()=>{
 const s=criarSimulador(),v=criarVideo(),q=v.gerarQuadro(s.estado);
 assert.equal(q.length,17920);assert.equal(cor(q,160,185),2);assert.equal(cor(q,15,36),3);
 s.estado.blocos[0].ativo=false;v.gerarQuadro(s.estado);assert.equal(cor(q,15,36),0);
});
test('renderização não altera regras e posições fora da tela são recortadas',()=>{
 const s=criarSimulador(),v=criarVideo();s.estado.bola.x=-10;s.estado.bola.y=300;
 const antes=JSON.stringify(s.estado);const q=v.gerarQuadro(s.estado);assert.equal(JSON.stringify(s.estado),antes);assert.equal(q.length,17920);
});
