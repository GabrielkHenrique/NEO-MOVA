/* Controles da prévia. Mouse, toque e teclado simulam distância, nunca GPIO. */
'use strict';
const porId=id=>document.getElementById(id);
// Evita anunciar o mesmo estado a cada quadro em leitores de tela.
function escrever(id,texto){const elemento=porId(id);if(elemento.textContent!==texto)elemento.textContent=texto;}
const simulador=NeoMova.criarSimulador();
const desenho=NeoCenario.criarCenario(porId('cenario'));
// Na prévia, este produtor de quadros simula o desenho que caberá ao ESP32.
const video=NeoCenario.criarVideo();
const teclas={esquerda:false,direita:false};
let ultimaSequencia=-1,instanteAnterior=0,ultimaAtualizacao=0,ultimoQuadro=-100;
function lerControle(){simulador.sensor(Number(porId('distancia').value),!porId('falha').checked);atualizarPainel();}
function mudarDistancia(valor){porId('distancia').value=Math.max(10,Math.min(60,valor));lerControle();}
porId('distancia').addEventListener('input',lerControle);
porId('falha').addEventListener('change',lerControle);
porId('iniciar').addEventListener('click',()=>{simulador.sessao('iniciar');porId('cenario').focus();atualizarPainel();});
function pausar(){
  const retomar=simulador.estado.fase==='pausado';
  simulador.sessao(retomar?'retomar':'pausar');
  if(retomar)porId('cenario').focus();
  atualizarPainel();
}
porId('pausar').addEventListener('click',pausar);
function emCampo(alvo){return Boolean(alvo.closest('input,button,a,textarea,select,[contenteditable]'));}
document.addEventListener('keydown',e=>{
  if(emCampo(e.target))return;
  if(['ArrowLeft','ArrowRight','Space'].includes(e.code))e.preventDefault();
  if(e.code==='ArrowLeft')teclas.esquerda=true;
  if(e.code==='ArrowRight')teclas.direita=true;
  if(e.code==='Space'&&!e.repeat){
    if(['pronto','perdeu','concluido'].includes(simulador.estado.fase)){
      simulador.sessao('iniciar');porId('cenario').focus();atualizarPainel();
    }else pausar();
  }
});
document.addEventListener('focusin',e=>{if(emCampo(e.target))liberar();});
document.addEventListener('keyup',e=>{
  if(e.code==='ArrowLeft')teclas.esquerda=false;if(e.code==='ArrowRight')teclas.direita=false;
});
function liberar(){teclas.esquerda=false;teclas.direita=false;}
window.addEventListener('blur',()=>{liberar();if(simulador.estado.fase==='jogando')pausar();});
document.addEventListener('visibilitychange',()=>{if(document.hidden){liberar();if(simulador.estado.fase==='jogando')pausar();}});
function ponteiro(evento){
  const area=porId('cenario').getBoundingClientRect();
  mudarDistancia(10+(evento.clientX-area.left)/area.width*50);
}
porId('cenario').addEventListener('pointerdown',evento=>{porId('cenario').focus();porId('cenario').setPointerCapture(evento.pointerId);ponteiro(evento);});
porId('cenario').addEventListener('pointermove',evento=>{if(evento.pointerType==='mouse'||evento.buttons)ponteiro(evento);});
document.querySelectorAll('[data-led]').forEach(botao=>botao.addEventListener('click',()=>{simulador.led(botao.dataset.led);atualizarPainel();}));
function formatarLog(e){return `#${String(e.seq).padStart(3,'0')} ${e.tempo.toFixed(2).padStart(7,' ')}s [SIM/${e.tipo}] ${e.mensagem}`;}
porId('baixar').addEventListener('click',()=>{
  const linhas=['NEO MOVA ARCADE — LOG SIMULADO. Não é evidência de hardware.',...simulador.estado.eventos.map(formatarLog)];
  const url=URL.createObjectURL(new Blob([linhas.join('\n')],{type:'text/plain;charset=utf-8'}));
  const link=document.createElement('a');link.href=url;link.download='neo-mova-arcade-SIMULADO.txt';link.click();setTimeout(()=>URL.revokeObjectURL(url),1000);
});
function atualizarPainel(){
  const e=simulador.estado;
  porId('distancia-valor').textContent=e.valido?e.distancia.toFixed(1):'—';
  porId('marcador').style.left=((Number(porId('distancia').value)-10)/50*100)+'%';
  porId('pontos').textContent=String(e.pontos).padStart(4,'0');
  porId('blocos').textContent=String(e.destruidos).padStart(2,'0')+' / 24';
  porId('vidas').textContent='◆ '.repeat(e.vidas)+'◇ '.repeat(3-e.vidas);
  porId('vidas').setAttribute('aria-label',`${e.vidas} de 3 vidas`);
  porId('distancia').setAttribute('aria-valuetext',`${Number(porId('distancia').value).toFixed(1)} centímetros simulados${e.valido?'':'; sensor sem leitura válida'}`);
  escrever('sensor-status',e.valido?'SENSOR SIMULADO · LEITURA VÁLIDA':'SENSOR SIMULADO · SEM LEITURA VÁLIDA');
  porId('pausar').disabled=!['jogando','pausado'].includes(e.fase);
  porId('pausar').textContent=e.fase==='pausado'?'▶ RETOMAR':'Ⅱ PAUSAR';
  const nomes={pronto:'AGUARDANDO JOGADOR',jogando:!e.valido?'SENSOR SEM ECO':e.saque>0?'PREPARE A RAQUETE':'PARTIDA EM ANDAMENTO',pausado:'PARTIDA PAUSADA',concluido:'24 BLOCOS. MISSÃO CUMPRIDA.',perdeu:'FIM DE JOGO. MAIS UMA?'};
  escrever('status',nomes[e.fase]);
  porId('convite').hidden=['jogando','pausado'].includes(e.fase);
  porId('texto-convite').textContent=e.fase==='concluido'?`Você limpou a tela. ${e.pontos} pontos!`:e.fase==='perdeu'?`${e.pontos} pontos. A próxima vai ser melhor.`:'24 blocos. 3 vidas. Só mais uma.';
  porId('iniciar').textContent=e.fase==='pronto'?'▶ INICIAR PARTIDA':'↻ JOGAR NOVAMENTE';
  porId('alerta').hidden=!(e.fase==='pausado'||e.fase==='jogando'&&(!e.valido||e.saque>0));
  escrever('alerta',e.fase==='pausado'?'PAUSA · RETOME QUANDO QUISER':!e.valido?'SEM ECO · JOGO CONGELADO':'PREPARE-SE!');
  porId('led').classList.toggle('ligado',e.led);
  porId('led-status').textContent=(e.modoLed==='automatico'?'AUTOMÁTICO · ':'MANUAL · ')+(e.led?'LIGADO (SIMULADO)':'DESLIGADO (SIMULADO)');
  document.querySelectorAll('[data-led]').forEach(b=>b.setAttribute('aria-pressed',String(e.modoLed===b.dataset.led)));
  if(e.sequencia!==ultimaSequencia){ultimaSequencia=e.sequencia;porId('logs').textContent=e.eventos.slice().reverse().map(formatarLog).join('\n');porId('contador-log').textContent=`${e.eventos.length} GUARDADOS / ${e.sequencia} GERADOS`;}
}
function quadro(agora){
  const dt=instanteAnterior?Math.min((agora-instanteAnterior)/1000,.05):0;instanteAnterior=agora;
  if(teclas.esquerda||teclas.direita)mudarDistancia(Number(porId('distancia').value)+(Number(teclas.direita)-Number(teclas.esquerda))*45*dt);
  simulador.avancar(dt);
  // Alvo da prévia: 20 quadros/s. Não é uma taxa medida no ESP32.
  if(agora-ultimoQuadro>=50){desenho.apresentarQuadro(video.gerarQuadro(simulador.estado));ultimoQuadro=agora;}
  // O estado textual acompanha o jogo em até 20 atualizações por segundo.
  if(agora-ultimaAtualizacao>=50){atualizarPainel();ultimaAtualizacao=agora;}
  requestAnimationFrame(quadro);
}
lerControle();requestAnimationFrame(quadro);
