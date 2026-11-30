#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>

// Núcleo independente de Arduino; tempo fornecido pelo chamador, em ms.
namespace neo {
inline float limitar(float v,float a,float b){return std::max(a,std::min(b,v));}
enum Fase {PRONTO,JOGANDO,PAUSADO,CONCLUIDO,PERDEU};
enum Modo {AUTOMATICO,LIGAR,DESLIGAR};
inline const char* nome(Fase f){static const char* nomes[]={"pronto","jogando","pausado","concluido","perdeu"};return nomes[f];}
inline const char* nome(Modo m){static const char* nomes[]={"automatico","ligar","desligar"};return nomes[m];}
struct Bola {float x=160,y=185,vx=45,vy=-92;};
struct Bloco {int x,y,l=34,a=10,linha;bool ativo=true;};
struct Evento {uint32_t seq=0,uptime=0;char tipo[16]{},mensagem[96]{};};
struct Jogo {
 Fase fase=PRONTO; Modo modo=AUTOMATICO;
 float distancia=0,raquete=160;bool valido=false,led=false;
 Bola bola;Bloco blocos[24];int pontos=0,vidas=3,destruidos=0,combo=0;
 uint32_t passos=0,testesColisao=0,agora=0,seq=0,descartados=0,atrasados=0;
 unsigned saque=1000,pulso=0,acumulado=0,totalEventos=0,inicioEventos=0;
 Evento eventos[100];
 Jogo(){montar();}
 void registrar(const char* tipo,const char* msg){
  unsigned i=(inicioEventos+totalEventos)%100;
  if(totalEventos==100){inicioEventos=(inicioEventos+1)%100;descartados++;}else totalEventos++;
  eventos[i]={};eventos[i].seq=++seq;eventos[i].uptime=agora;
  std::strncpy(eventos[i].tipo,tipo,sizeof(eventos[i].tipo)-1);
  std::strncpy(eventos[i].mensagem,msg,sizeof(eventos[i].mensagem)-1);
 }
 void montar(){for(int i=0;i<24;i++)blocos[i]={12+(i%8)*37,32+(i/8)*14,34,10,i/8,true};}
 void atualizarLed(){
  bool novo=modo==LIGAR || (modo==AUTOMATICO&&fase==JOGANDO&&valido&&pulso>0);
  if(novo!=led){led=novo;registrar("LED",led?"Saida ligada":"Saida desligada");}
 }
 void impacto(){pulso=120;atualizarLed();}
 void sensor(float cm,bool ok){
  bool antes=valido;valido=ok&&std::isfinite(cm)&&cm>=2&&cm<=400;
  distancia=valido?cm:0;
  if(valido)raquete=24+limitar((cm-10)/50,0,1)*272;
  if(antes!=valido){pulso=0;registrar("SENSOR",valido?"Leitura recuperada":"Leitura invalida; fisica congelada");}
  atualizarLed();
 }
 void preparar(){bola={raquete,188,45,-92};saque=1000;combo=0;}
 bool sessao(const char* acao){
  if(!std::strcmp(acao,"iniciar")&&(fase==PRONTO||fase==CONCLUIDO||fase==PERDEU)){
   pontos=destruidos=combo=0;vidas=3;passos=testesColisao=0;pulso=acumulado=0;
   montar();preparar();fase=JOGANDO;modo=AUTOMATICO;
  }else if(!std::strcmp(acao,"pausar")&&fase==JOGANDO)fase=PAUSADO;
  else if(!std::strcmp(acao,"retomar")&&fase==PAUSADO){fase=JOGANDO;modo=AUTOMATICO;}
  else {registrar("REJEITADO","Transicao de sessao impossivel");return false;}
  registrar("COMANDO",acao);registrar("SESSAO",nome(fase));atualizarLed();return true;
 }
 bool comandarLed(const char* valor){
  Modo novo;
  if(!std::strcmp(valor,"ligar"))novo=LIGAR;
  else if(!std::strcmp(valor,"desligar"))novo=DESLIGAR;
  else if(!std::strcmp(valor,"automatico"))novo=AUTOMATICO;
  else return false;
  modo=novo;registrar("COMANDO",valor);
  if(modo!=AUTOMATICO&&fase==JOGANDO){fase=PAUSADO;registrar("SESSAO","Pausa para LED manual");}
  atualizarLed();return true;
 }
 void passo(){
  if(fase!=JOGANDO||!valido)return;
  passos++;
  if(saque){saque-=10;bola.x=raquete;return;}
  auto& b=bola;float ax=b.x,ay=b.y;b.x+=b.vx*.01f;b.y+=b.vy*.01f;
  if(b.x<7){b.x=7;b.vx=std::abs(b.vx);impacto();}
  if(b.x>313){b.x=313;b.vx=-std::abs(b.vx);impacto();}
  if(b.y<7){b.y=7;b.vy=std::abs(b.vy);impacto();}
  if(b.vy>0&&ay+3<=201&&b.y+3>=201&&std::abs(b.x-raquete)<=27){
   float v=std::min(155.f,103+destruidos*1.8f);
   b.y=198;b.vx=limitar((b.x-raquete)/24,-1,1)*v*.8f;
   if(std::abs(b.vx)<12)b.vx=b.vx<0?-12:12;
   b.vy=-std::sqrt(v*v-b.vx*b.vx);combo=0;impacto();registrar("RAQUETE","Rebatida");
  }
  for(auto& a:blocos){
   if(!a.ativo)continue;
   testesColisao++;
   if(b.x+3<a.x||b.x-3>a.x+a.l||b.y+3<a.y||b.y-3>a.y+a.a)continue;
   a.ativo=false;destruidos++;combo++;pontos+=10*std::min(combo,5);
   if(ay+3<=a.y){b.y=a.y-3;b.vy=-std::abs(b.vy);}
   else if(ay-3>=a.y+a.a){b.y=a.y+a.a+3;b.vy=std::abs(b.vy);}
   else if(ax<a.x){b.x=a.x-3;b.vx=-std::abs(b.vx);}
   else{b.x=a.x+a.l+3;b.vx=std::abs(b.vx);}
   impacto();registrar("BLOCO","Bloco destruido");
   if(destruidos==24){fase=CONCLUIDO;registrar("SESSAO",nome(fase));atualizarLed();}break;
  }
  if(b.y>227){vidas--;registrar("VIDA","Bola perdida");
   if(!vidas){fase=PERDEU;registrar("SESSAO",nome(fase));atualizarLed();}else preparar();}
 }
 void avancar(uint32_t ms){
  if(ms>100){atrasados+=(ms-100)/10;ms=100;}
  acumulado+=ms;
  while(acumulado>=10){acumulado-=10;pulso=pulso>=10?pulso-10:0;passo();atualizarLed();}
 }
};
}
