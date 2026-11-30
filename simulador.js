/*
 * Motor do NEO MOVA. Todas as decisões do jogo estão aqui, sem Canvas ou DOM.
 * Esta versão SIMULA o futuro firmware. Portar estas funções para C++ é a
 * próxima etapa; nenhum dado aqui foi lido de um ESP32 real.
 */
(function(raiz){
  'use strict';
  const LARGURA=320, ALTURA=224, PASSO=.01, RAIO=3, RAQUETE=48;
  const limitar=(valor,min,max)=>Math.max(min,Math.min(max,valor));
  function criarSimulador(){
    const estado={origem:'SIMULADOR',fase:'pronto',distancia:35,valido:true,
      raquete:160,bola:{x:160,y:185,vx:45,vy:-92},blocos:[],pontos:0,vidas:3,
      destruidos:0,combo:0,passos:0,testesColisao:0,tempo:0,saque:1,
      led:false,modoLed:'automatico',pulso:0,impacto:0,eventos:[],sequencia:0};
    let acumulado=0,relogio=0;
    function registrar(tipo,mensagem){
      estado.eventos.push({seq:++estado.sequencia,tempo:relogio,origem:'SIMULADOR',tipo,mensagem});
      if(estado.eventos.length>100)estado.eventos.shift();
    }
    function montarBlocos(){
      estado.blocos=[];
      for(let linha=0;linha<3;linha++)for(let coluna=0;coluna<8;coluna++){
        estado.blocos.push({x:12+coluna*37,y:32+linha*14,l:34,a:10,linha,ativo:true});
      }
    }
    function atualizarLed(){
      if(estado.modoLed==='automatico'){
        const novo=estado.fase==='jogando'&&estado.valido&&estado.pulso>0;
        if(novo!==estado.led){estado.led=novo;registrar('LED',novo?'Pulso simulado ligado':'Saída simulada desligada');}
      }
    }
    function impacto(){estado.pulso=.12;estado.impacto++;atualizarLed();}
    function sensor(distancia,valido=true){
      const antes=estado.valido;
      // Valores físicos plausíveis são aceitos. Fora da faixa de controle,
      // a raquete fica no extremo; ausência de eco é um estado diferente.
      estado.valido=Boolean(valido)&&Number.isFinite(distancia)&&distancia>=2&&distancia<=400;
      estado.distancia=estado.valido?distancia:null;
      if(estado.valido)estado.raquete=24+limitar((distancia-10)/50,0,1)*272;
      if(antes!==estado.valido){
        estado.pulso=0;
        registrar('SENSOR',estado.valido?'Leitura simulada recuperada':'Sem eco: física congelada, vidas preservadas');
      }
      atualizarLed();
    }
    function prepararBola(){
      estado.bola={x:estado.raquete,y:188,vx:45,vy:-92};estado.saque=1;estado.combo=0;
    }
    function sessao(acao){
      registrar('COMANDO',`Sessão ${acao}; chamada local, sem HTTP`);
      if(acao==='iniciar'&&['pronto','concluido','perdeu'].includes(estado.fase)){
        estado.pontos=0;estado.vidas=3;estado.destruidos=0;estado.tempo=0;
        estado.passos=0;estado.testesColisao=0;estado.pulso=0;
        montarBlocos();prepararBola();estado.fase='jogando';estado.modoLed='automatico';acumulado=0;
      }else if(acao==='pausar'&&estado.fase==='jogando')estado.fase='pausado';
      else if(acao==='retomar'&&estado.fase==='pausado'){estado.fase='jogando';estado.modoLed='automatico';}
      else{registrar('REJEITADO','Transição não permitida; partida preservada');return false;}
      registrar('SESSAO',estado.fase);atualizarLed();return true;
    }
    function led(modo){
      if(!['ligar','desligar','automatico'].includes(modo))return false;
      registrar('COMANDO',`LED ${modo}; GPIO não acessado`);estado.modoLed=modo;
      if(modo!=='automatico'){
        if(estado.fase==='jogando'){estado.fase='pausado';registrar('SESSAO','Pausa para atuação manual simulada');}
        estado.led=modo==='ligar';registrar('LED',estado.led?'Saída simulada ligada':'Saída simulada desligada');
      }else atualizarLed();
      return true;
    }
    function passoFisico(){
      if(estado.fase!=='jogando'||!estado.valido)return;
      estado.passos++;estado.tempo+=PASSO;
      const b=estado.bola;
      if(estado.saque>0){estado.saque=Math.max(0,estado.saque-PASSO);b.x=estado.raquete;return;}
      const anteriorX=b.x,anteriorY=b.y;
      b.x+=b.vx*PASSO;b.y+=b.vy*PASSO;
      if(b.x<7){b.x=7;b.vx=Math.abs(b.vx);impacto();}
      if(b.x>LARGURA-7){b.x=LARGURA-7;b.vx=-Math.abs(b.vx);impacto();}
      if(b.y<7){b.y=7;b.vy=Math.abs(b.vy);impacto();}
      // Só rebate ao cruzar o topo da raquete descendo. Não rebater por baixo.
      if(b.vy>0&&anteriorY+RAIO<=201&&b.y+RAIO>=201&&Math.abs(b.x-estado.raquete)<=RAQUETE/2+RAIO){
        const desvio=limitar((b.x-estado.raquete)/(RAQUETE/2),-1,1);
        const velocidade=Math.min(155,103+estado.destruidos*1.8);
        b.y=201-RAIO;b.vx=desvio*velocidade*.8;
        // Um pequeno deslocamento mínimo evita uma bola presa na vertical.
        if(Math.abs(b.vx)<12)b.vx=b.vx<0?-12:12;
        b.vy=-Math.sqrt(velocidade*velocidade-b.vx*b.vx);
        estado.combo=0;impacto();registrar('RAQUETE','Rebatida calculada pelo motor simulado');
      }
      for(const bloco of estado.blocos){
        if(!bloco.ativo)continue;
        estado.testesColisao++;
        if(b.x+RAIO<bloco.x||b.x-RAIO>bloco.x+bloco.l||b.y+RAIO<bloco.y||b.y-RAIO>bloco.y+bloco.a)continue;
        bloco.ativo=false;estado.destruidos++;estado.combo++;
        estado.pontos+=10*Math.min(estado.combo,5);
        // A posição anterior identifica a face atingida e permite separar a bola.
        if(anteriorY+RAIO<=bloco.y){b.y=bloco.y-RAIO;b.vy=-Math.abs(b.vy);}
        else if(anteriorY-RAIO>=bloco.y+bloco.a){b.y=bloco.y+bloco.a+RAIO;b.vy=Math.abs(b.vy);}
        else if(anteriorX<bloco.x){b.x=bloco.x-RAIO;b.vx=-Math.abs(b.vx);}
        else{b.x=bloco.x+bloco.l+RAIO;b.vx=Math.abs(b.vx);}
        impacto();registrar('BLOCO',`${estado.destruidos}/24; combo ${estado.combo}; ${estado.pontos} pontos`);
        if(estado.destruidos===24){estado.fase='concluido';registrar('SESSAO','Todos os blocos destruídos');atualizarLed();}
        break;
      }
      if(b.y>ALTURA+RAIO){
        estado.vidas--;registrar('VIDA',`${estado.vidas} restantes`);
        if(estado.vidas===0){estado.fase='perdeu';registrar('SESSAO','Fim de jogo');atualizarLed();}
        else prepararBola();
      }
    }
    function avancar(segundos){
      if(!Number.isFinite(segundos)||segundos<=0)return;
      // Até 10 passos por chamada. A prévia não tenta recuperar segundos de
      // uma aba suspensa: isso provocaria saltos e perda injusta de vidas.
      acumulado+=Math.min(segundos,.1);
      while(acumulado+1e-9>=PASSO){
        acumulado-=PASSO;relogio+=PASSO;
        estado.pulso=Math.max(0,estado.pulso-PASSO);
        passoFisico();atualizarLed();
      }
    }
    montarBlocos();registrar('BOOT','NEO MOVA ARCADE; execução simulada no computador');
    return {estado,sensor,sessao,led,avancar};
  }
  raiz.NeoMova={criarSimulador};
  if(typeof module!=='undefined')module.exports={criarSimulador};
})(globalThis);
