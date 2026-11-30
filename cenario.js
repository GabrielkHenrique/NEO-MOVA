/*
 * Desenho por software: esta parte também será portada para o ESP32.
 * Um quadro tem 320 × 224 pixels e quatro cores (2 bits por pixel).
 * Tamanho: 320 × 224 / 4 = 17.920 bytes. Nenhum Canvas decide o desenho.
 * O navegador só expande a paleta e apresenta o quadro que recebeu.
 */
(function(raiz){
  'use strict';
  const LARGURA=320,ALTURA=224;
  const PALETA=[[8,17,13],[48,67,40],[197,237,121],[245,161,95]];
  function criarVideo(){
    const quadro=new Uint8Array(LARGURA*ALTURA/4);
    function pixel(x,y,cor){
      // Quatro pixels cabem em um byte. Os dois bits mais altos são o primeiro.
      const indice=y*LARGURA+x,byte=indice>>2,deslocamento=(3-(indice&3))*2;
      quadro[byte]=(quadro[byte]&~(3<<deslocamento))|(cor<<deslocamento);
    }
    function retangulo(x,y,largura,altura,cor){
      const inicioX=Math.max(0,Math.round(x)),inicioY=Math.max(0,Math.round(y));
      const fimX=Math.min(LARGURA,Math.round(x)+largura),fimY=Math.min(ALTURA,Math.round(y)+altura);
      for(let py=inicioY;py<fimY;py++)for(let px=inicioX;px<fimX;px++)pixel(px,py,cor);
    }
    function gerarQuadro(estado){
      quadro.fill(0);
      // Grade, bordas, blocos, raquete e bola são rasterizados no motor.
      for(let x=12;x<LARGURA;x+=12)for(let y=12;y<ALTURA;y+=12)pixel(x,y,1);
      retangulo(3,3,314,1,1);retangulo(3,3,1,217,1);retangulo(316,3,1,217,1);
      for(let x=8;x<316;x+=8)retangulo(x,216,4,1,1);
      for(const b of estado.blocos){
        if(!b.ativo)continue;
        retangulo(b.x,b.y,b.l,b.a,b.linha===0?3:2);
        retangulo(b.x+1,b.y+1,b.l-2,1,1);
        retangulo(b.x+b.l-2,b.y+2,2,b.a-2,1);
      }
      retangulo(estado.raquete-24,201,48,5,estado.valido?2:1);
      retangulo(estado.raquete-24,201,5,5,3);retangulo(estado.raquete+19,201,5,5,3);
      retangulo(estado.bola.x-3,estado.bola.y-3,6,6,2);
      // Barras pequenas mostram o multiplicador sem uma biblioteca de fontes.
      for(let i=0;i<Math.min(estado.combo,5);i++)retangulo(147+i*6,16,4,3,3);
      return quadro;
    }
    return {gerarQuadro};
  }
  function criarCenario(canvas){
    const ctx=canvas.getContext('2d');ctx.imageSmoothingEnabled=false;
    const imagem=ctx.createImageData(LARGURA,ALTURA);
    function apresentarQuadro(quadro){
      if(quadro.length!==LARGURA*ALTURA/4)throw new Error('Quadro com tamanho inválido');
      // Esta é a única tarefa gráfica do cliente final: desempacotar as cores.
      // Ele não conhece a bola, os blocos nem as regras para montar a cena.
      for(let i=0;i<LARGURA*ALTURA;i++){
        const indice=(quadro[i>>2]>>((3-(i&3))*2))&3;
        const cor=PALETA[indice],destino=i*4;
        imagem.data[destino]=cor[0];imagem.data[destino+1]=cor[1];imagem.data[destino+2]=cor[2];imagem.data[destino+3]=255;
      }
      ctx.putImageData(imagem,0,0);
    }
    return {apresentarQuadro};
  }
  raiz.NeoCenario={criarVideo,criarCenario,PALETA};
  if(typeof module!=='undefined')module.exports={criarVideo,PALETA};
})(globalThis);
