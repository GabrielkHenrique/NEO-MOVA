/* Liga os controles da página ao simulador. Nenhum fetch ou GPIO nesta etapa. */
'use strict';
const porId = id => document.getElementById(id);
const simulador = NeoMova.criarSimulador();
const desenho = NeoCenario.criarCenario(porId('cenario'));
let segurando = false;
let ultimaSequencia = -1;
let ultimaFase = '';
let ultimoTotal = 0;
let avisoAte = 0;

function lerControle() {
  simulador.sensor(segurando ? 30 : Number(porId('distancia').value), !porId('falha').checked);
  atualizarPainel();
}
function segurar(valor) {
  segurando = valor;
  porId('segurar').classList.toggle('pressionado', valor);
  lerControle();
}
porId('distancia').addEventListener('input', lerControle);
porId('falha').addEventListener('change', lerControle);
porId('segurar').addEventListener('pointerdown', evento => {
  if(evento.button !== 0) return;
  porId('segurar').setPointerCapture(evento.pointerId);
  segurar(true);
});
for(const evento of ['pointerup','pointercancel','lostpointercapture']) {
  porId('segurar').addEventListener(evento,()=>segurar(false));
}
// Não roubar a barra de espaço de campos, links ou outros botões acessíveis.
function aceitaEspaco(evento) {
  return evento.code === 'Space' && !evento.target.closest('input,button,a,textarea,select,[contenteditable]');
}
document.addEventListener('keydown', evento => {
  if(aceitaEspaco(evento)){evento.preventDefault();if(!evento.repeat)segurar(true);}
});
document.addEventListener('keyup', evento => {
  if(evento.code === 'Space' && segurando){evento.preventDefault();segurar(false);}
});
// Enter/Espaço no próprio botão também permite experimentar sem mouse.
porId('segurar').addEventListener('keydown', evento => {
  if(['Space','Enter'].includes(evento.code)){evento.preventDefault();segurar(true);}
});
porId('segurar').addEventListener('keyup', evento => {
  if(['Space','Enter'].includes(evento.code)){evento.preventDefault();segurar(false);}
});
window.addEventListener('blur',()=>segurar(false));
document.addEventListener('visibilitychange',()=>{if(document.hidden)segurar(false);});
porId('partir').addEventListener('click',()=>{simulador.sessao('iniciar');atualizarPainel();});
porId('pausar').addEventListener('click',()=>{
  simulador.sessao(simulador.estado.fase==='pausado'?'retomar':'pausar');atualizarPainel();
});
document.querySelectorAll('[data-led]').forEach(botao=>{
  botao.addEventListener('click',()=>{simulador.led(botao.dataset.led);atualizarPainel();});
});
porId('baixar').addEventListener('click',()=>{
  const linhas=['NEO MOVA — REGISTRO SIMULADO. Não comprova teste físico.',...simulador.estado.eventos.map(formatarLog)];
  const url=URL.createObjectURL(new Blob([linhas.join('\n')],{type:'text/plain;charset=utf-8'}));
  const link=document.createElement('a');link.href=url;link.download='neo-mova-log-SIMULADO.txt';link.click();
  setTimeout(()=>URL.revokeObjectURL(url),1000);
});
function formatarLog(evento) {
  return `#${String(evento.seq).padStart(3,'0')}  ${evento.tempo.toFixed(1).padStart(6,' ')}s  [SIM/${evento.tipo}] ${evento.mensagem}`;
}
function atualizarPainel() {
  const e=simulador.estado;
  const distancia=e.valido?e.distancia.toFixed(0):'—';
  porId('distancia-valor').textContent=distancia;
  porId('leitura').textContent=e.valido?`${e.distancia.toFixed(1).replace('.',',')} cm`:'Sem eco';
  porId('sensor-status').textContent=e.valido?'Leitura simulada válida':'Falha simulada · avanço bloqueado';
  porId('presenca').classList.toggle('ativo',e.presente);
  porId('presenca').querySelector('span').textContent=!e.valido?'Sensor sem eco':e.presente?'Alvo na faixa · pode navegar':'Alvo fora da faixa';
  porId('entregas').textContent=e.entregas;
  porId('led').classList.toggle('ligado',e.led);
  porId('led-estado').textContent=e.led?'Ligado':'Desligado';
  porId('led-modo').textContent=e.modoLed==='automatico'?'Modo automático · acompanha o barco':'Modo manual · jogo pausado se estava ativo';
  document.querySelectorAll('[data-led]').forEach(b=>b.setAttribute('aria-pressed',String(b.dataset.led===e.modoLed)));
  const porcentagem=Math.round(e.posicao/simulador.META*100);
  porId('progresso').setAttribute('aria-valuenow',porcentagem);
  porId('progresso').querySelector('span').style.width=porcentagem+'%';
  const nomes={pronto:'Pronto para partir',pausado:'Viagem pausada',concluido:'Todas as cartas entregues',jogando:e.presente?'Navegando pela vila':!e.valido?'Aguardando leitura válida':'Aproxime para navegar'};
  porId('estado-jogo').textContent=nomes[e.fase];
  porId('pausar').disabled=!['jogando','pausado'].includes(e.fase);
  porId('pausar').textContent=e.fase==='pausado'?'Retomar':'Pausar';
  porId('convite').hidden=!['pronto','concluido'].includes(e.fase);
  if(ultimaFase!==e.fase){
    ultimaFase=e.fase;
    if(e.fase==='concluido'){
      porId('convite').querySelector('h2').innerHTML='Você fez<br>o dia da vila.';
      porId('convite').querySelector('p').textContent='As cinco cartas chegaram ao destino.';
      porId('partir').textContent='Viajar de novo →';
    }
  }
  porId('orientacao').textContent=e.fase==='concluido'?'Uma viagem, cinco boas notícias.':e.fase==='pausado'?'Tudo bem fazer uma pausa.':e.presente?'Continue assim. A próxima casa espera.':'Seu movimento leva a próxima carta.';
  if(e.entregas>ultimoTotal){avisoAte=performance.now()+2400;}
  ultimoTotal=e.entregas;
  porId('mensagem-jogo').hidden=performance.now()>avisoAte||e.fase==='concluido';
  porId('mensagem-jogo').textContent=`✉ Carta ${e.entregas} entregue!`;
  // Atualizar o texto só quando há evento evita reconstruir o log a cada quadro.
  if(ultimaSequencia!==e.sequencia){
    ultimaSequencia=e.sequencia;
    porId('logs').textContent=e.eventos.slice().reverse().map(formatarLog).join('\n');
    porId('contador-log').textContent=`${e.eventos.length} guardados / ${e.sequencia} gerados`;
  }
}
// O passo de 100 ms espelha um loop simples de firmware. Abas suspensas podem
// ficar mais lentas: esta prévia não promete execução em segundo plano como o ESP.
setInterval(()=>{simulador.avancar(.1);atualizarPainel();},100);
function quadro(agora){desenho.desenhar(simulador.estado,agora);requestAnimationFrame(quadro);}
lerControle();requestAnimationFrame(quadro);
