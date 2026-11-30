#pragma once
#include "jogo.h"
namespace neo {
constexpr unsigned TAM_QUADRO=17920;
constexpr const char* FORMATO="indexed2-320x224-v1";
struct Video {
 uint8_t quadro[TAM_QUADRO]{};
 void pixel(int x,int y,int cor){unsigned i=y*320+x,s=(3-(i&3))*2;quadro[i>>2]=(quadro[i>>2]&~(3<<s))|(cor<<s);}
 void retangulo(float x,float y,int l,int a,int cor){
  int ix=std::floor(x+.5f),iy=std::floor(y+.5f);
  for(int py=std::max(0,iy);py<std::min(224,iy+a);py++)
   for(int px=std::max(0,ix);px<std::min(320,ix+l);px++)pixel(px,py,cor);
 }
 void gerar(const Jogo& e){
  std::memset(quadro,0,sizeof quadro);
  for(int x=12;x<320;x+=12)for(int y=12;y<224;y+=12)pixel(x,y,1);
  retangulo(3,3,314,1,1);retangulo(3,3,1,217,1);retangulo(316,3,1,217,1);
  for(int x=8;x<316;x+=8)retangulo(x,216,4,1,1);
  for(auto& b:e.blocos)if(b.ativo){retangulo(b.x,b.y,b.l,b.a,b.linha==0?3:2);retangulo(b.x+1,b.y+1,b.l-2,1,1);retangulo(b.x+b.l-2,b.y+2,2,b.a-2,1);}
  retangulo(e.raquete-24,201,48,5,e.valido?2:1);retangulo(e.raquete-24,201,5,5,3);retangulo(e.raquete+19,201,5,5,3);
  retangulo(e.bola.x-3,e.bola.y-3,6,6,2);
  for(int i=0;i<std::min(e.combo,5);i++)retangulo(147+i*6,16,4,3,3);
 }
};
}
