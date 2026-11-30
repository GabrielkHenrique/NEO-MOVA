/*
 * Cenário em perspectiva feito somente com formas do Canvas.
 * Não usa imagens, motores 3D ou internet. Este arquivo apenas desenha:
 * posição, pontuação e conclusão vêm do simulador (futuramente, do ESP32).
 */
(function (raiz) {
  'use strict';
  function criarCenario(canvas) {
    const ctx = canvas.getContext('2d');
    const L = 1100, A = 650, HORIZONTE = 195;
    const reduzirMovimento = matchMedia('(prefers-reduced-motion: reduce)').matches;
    let entregaAnterior = 0, inicioCarta = -10000, ladoCarta = 1;

    function poligono(pontos, cor) {
      ctx.fillStyle = cor; ctx.beginPath();
      pontos.forEach(([x,y], i) => i ? ctx.lineTo(x,y) : ctx.moveTo(x,y));
      ctx.closePath(); ctx.fill();
    }
    function elipse(x,y,rx,ry,cor) {
      ctx.fillStyle=cor;ctx.beginPath();ctx.ellipse(x,y,rx,ry,0,0,Math.PI*2);ctx.fill();
    }
    function retangulo(x,y,l,a,cor) {ctx.fillStyle=cor;ctx.fillRect(x,y,l,a);}
    // Objetos distantes ficam menores. Não existe geometria 3D de verdade aqui.
    function projetar(z, posicao) {
      const escala=1/(1+Math.max(-90,z)/260);
      const y=HORIZONTE+480*escala;
      const curva=Math.sin((posicao+z)/490)*90;
      return {x:L/2+curva*(1-escala*.65),y,s:escala};
    }
    function nuvem(x,y,s) {
      elipse(x,y,40*s,10*s,'#f9f6df');elipse(x-17*s,y-7*s,20*s,12*s,'#f9f6df');elipse(x+14*s,y-11*s,23*s,15*s,'#f9f6df');
    }
    function arvore(x,y,s,variacao=0) {
      retangulo(x-3*s,y-55*s,6*s,55*s,'#746b44');
      const cor=variacao?'#6f8c5b':'#52795d';
      elipse(x,y-65*s,24*s,39*s,cor);elipse(x-15*s,y-53*s,20*s,27*s,cor);
      elipse(x+15*s,y-65*s,19*s,29*s,variacao?'#88a168':'#668a62');
    }
    function casa(x,y,s,lado,indice,entregue) {
      ctx.save();ctx.translate(x,y);ctx.scale(s,s);
      elipse(0,4,63,14,'#4e65432b');
      const cores=['#e9b88b','#efd6a3','#d2d6b6','#dca68e','#e6c78f'];
      const parede=cores[indice%cores.length];
      retangulo(-46,-103,86,103,parede);
      poligono([[40,-103],[62,-88],[62,0],[40,0]],'#b9a37b');
      poligono([[-55,-101],[-2,-149],[49,-101]],'#a65f4c');
      poligono([[-2,-149],[21,-145],[70,-88],[49,-101]],'#7f5245');
      retangulo(19,-143,12,26,'#c38463');retangulo(16,-147,17,5,'#a66550');
      retangulo(-33,-84,18,24,'#58716a');retangulo(8,-84,18,24,'#58716a');
      retangulo(-25,-84,3,24,'#f6e1ba');retangulo(-33,-74,18,3,'#f6e1ba');
      retangulo(16,-84,3,24,'#f6e1ba');retangulo(8,-74,18,3,'#f6e1ba');
      retangulo(-18,-39,26,39,'#6a7160');retangulo(-15,-35,20,35,'#788575');
      elipse(2,-17,2,2,'#ead18b');
      retangulo(-38,-54,29,6,'#9c624b');retangulo(4,-54,29,6,'#9c624b');
      for(let i=0;i<5;i++)elipse(-35+i*5,-56-(i%2)*3,3,4,'#b17c6b');
      const bx=-lado*70;
      retangulo(bx-2,-28,4,28,'#716945');retangulo(bx-13,-43,26,19,entregue?'#9ab177':'#b3694d');
      retangulo(bx-9,-38,17,3,'#f4dfb2');
      if(entregue){ctx.fillStyle='#fff8db';ctx.font='bold 17px Arial';ctx.fillText('✓',bx-7,-26);}
      // O número identifica a casa; não é uma medição do sensor.
      ctx.fillStyle='#f8edcd';ctx.font='11px Arial';ctx.fillText(String(indice+1),-10,-95);
      ctx.restore();
    }
    function desenharBarco(x,y,temps,bouge) {
      const balanco=reduzirMovimento?0:Math.sin(temps*2.2)*2;
      ctx.save();ctx.translate(x,y+balanco);
      if(bouge){for(let i=0;i<4;i++)elipse(0,32+i*16,36+i*13,3,'#d7e7d075');}
      elipse(0,20,48,15,'#2e756b55');
      poligono([[-43,-18],[36,-18],[49,7],[20,34],[-23,32],[-49,8]],'#805d3f');
      poligono([[-40,-18],[35,-18],[39,4],[17,23],[-19,21],[-42,4]],'#d6a46a');
      poligono([[-28,-10],[25,-10],[29,4],[13,15],[-12,14],[-30,3]],'#a7754d');
      retangulo(-33,-2,63,6,'#ebca89');
      // Passageiro e pequeno saco de cartas, desenhados com formas básicas.
      elipse(0,-14,13,17,'#326f67');elipse(0,-36,10,11,'#d6a77a');
      elipse(0,-43,17,5,'#e9d395');elipse(0,-47,11,6,'#e9d395');
      retangulo(16,-20,16,15,'#e9d9ae');
      ctx.strokeStyle='#b7a77d';ctx.lineWidth=1;ctx.beginPath();ctx.moveTo(17,-18);ctx.lineTo(24,-12);ctx.lineTo(31,-18);ctx.stroke();
      ctx.strokeStyle='#d9c18b';ctx.lineWidth=4;ctx.beginPath();ctx.moveTo(-8,-14);ctx.lineTo(-56,22);ctx.stroke();
      elipse(-56,23,7,13,'#e4c58b');ctx.restore();
    }
    function desenhar(estado,agora) {
      const tempo=agora/1000;
      ctx.clearRect(0,0,L,A);
      const ceu=ctx.createLinearGradient(0,0,0,HORIZONTE+70);ceu.addColorStop(0,'#c9dfd5');ceu.addColorStop(1,'#f7e8bf');retangulo(0,0,L,A,ceu);
      elipse(845,99,44,44,'#f7e5a6');elipse(845,99,56,56,'#f7e5a633');
      nuvem(170,69,1);nuvem(430,104,.8);nuvem(1000,65,.75);
      poligono([[0,230],[0,156],[100,117],[220,173],[345,102],[480,187],[625,122],[795,190],[910,133],[1100,175],[1100,245]],'#b0c4a6');
      poligono([[0,260],[0,198],[160,158],[300,213],[435,164],[580,211],[750,163],[950,205],[1100,167],[1100,265]],'#92ad89');
      retangulo(0,HORIZONTE+20,L,A,'#9eb381');
      // Faixas do canal: desenhadas do horizonte para perto, com margens claras.
      for(let i=64;i>0;i--){
        const longe=projetar(i*60,estado.posicao),perto=projetar((i-1)*60,estado.posicao);
        for(const [largura,cor] of [[430,'#b9c291'],[340,'#d8cd9d'],[300,i%2?'#77b4a5':'#7bb8a8']]){
          poligono([[longe.x-largura*longe.s,longe.y],[longe.x+largura*longe.s,longe.y],[perto.x+largura*perto.s,perto.y],[perto.x-largura*perto.s,perto.y]],cor);
        }
      }
      // Ondas decorativas: o movimento não altera distância ou progresso.
      const fluxo=reduzirMovimento?0:tempo*8;
      for(let i=0;i<38;i++){
        const z=((i*103-fluxo-estado.posicao*.5)%2600+2600)%2600;
        const p=projetar(z,estado.posicao),x=p.x+Math.sin(i*13)*235*p.s;
        elipse(x,p.y, (12+(i%3)*8)*p.s,1.5*p.s,'#d5e6c96b');
      }
      const objetos=[];
      for(let i=0;i<32;i++){
        const mundo=i*115-250;
        objetos.push({z:mundo-estado.posicao,lado:i%2?1:-1,tipo:'arvore',indice:i});
      }
      [180,380,580,780,980].forEach((mundo,i)=>objetos.push({z:mundo-estado.posicao+80,lado:i%2?1:-1,tipo:'casa',indice:i}));
      objetos.sort((a,b)=>b.z-a.z);
      for(const obj of objetos){
        if(obj.z < -95 || obj.z>2900)continue;
        const p=projetar(obj.z,estado.posicao),x=p.x+obj.lado*(obj.tipo==='casa'?385:480)*p.s;
        if(obj.tipo==='casa')casa(x,p.y,p.s*1.1,obj.lado,obj.indice,obj.indice<estado.entregas);
        else arvore(x,p.y,p.s*(.8+(obj.indice%3)*.2),obj.indice%2);
      }
      // Flores nas margens dão detalhe sem imagens externas.
      for(let i=0;i<40;i++){
        const z=((i*73-estado.posicao)%2100+2100)%2100,p=projetar(z,estado.posicao),lado=i%2?1:-1;
        elipse(p.x+lado*(362+(i%4)*10)*p.s,p.y,3*p.s,3*p.s,i%3?'#f0d499':'#e4b5a0');
      }
      const barco=projetar(0,estado.posicao);
      desenharBarco(barco.x,532,tempo,estado.fase==='jogando'&&estado.presente);
      if(estado.entregas<entregaAnterior)entregaAnterior=estado.entregas;
      if(estado.entregas>entregaAnterior){entregaAnterior=estado.entregas;inicioCarta=agora;ladoCarta=(estado.entregas-1)%2?1:-1;}
      const t=(agora-inicioCarta)/1400;
      if(t>=0&&t<1){
        const x=barco.x+ladoCarta*330*t,y=510-190*t-110*Math.sin(t*Math.PI);
        ctx.save();ctx.translate(x,y);ctx.rotate(ladoCarta*t*.5);retangulo(-16,-10,32,20,'#fff4d7');
        ctx.strokeStyle='#ae9667';ctx.lineWidth=1.5;ctx.strokeRect(-16,-10,32,20);ctx.beginPath();ctx.moveTo(-16,-10);ctx.lineTo(0,2);ctx.lineTo(16,-10);ctx.stroke();ctx.restore();
      }
      // Vinheta muito suave une a ilustração sem esconder informações.
      const vinheta=ctx.createLinearGradient(0,A-120,0,A);vinheta.addColorStop(0,'#173f3700');vinheta.addColorStop(1,'#173f3720');retangulo(0,A-120,L,120,vinheta);
    }
    return {desenhar};
  }
  raiz.NeoCenario={criarCenario};
})(globalThis);
