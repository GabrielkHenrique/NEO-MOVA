#include "../firmware/neo_mova/video.h"
#include <cassert>
#include "../firmware/neo_mova/protocolo.h"
#include <cstdio>
#include <fstream>
using namespace neo;
Jogo inicio(){Jogo j;j.sensor(35,true);assert(j.sessao("iniciar"));j.saque=0;return j;}
int main(int argc,char** argv){
 {auto j=inicio();j.sensor(10,true);assert(j.raquete==24);j.sensor(60,true);assert(j.raquete==296);j.sensor(35,true);assert(j.raquete==160);auto b=j.bola;j.sensor(NAN,true);j.avancar(100);assert(j.bola.y==b.y&&j.vidas==3&&!j.valido);j.sensor(35,true);j.avancar(10);assert(j.bola.y!=b.y);}
 {auto a=inicio(),b=inicio();for(int i=0;i<50;i++)a.avancar(20);for(int i=0;i<100;i++)b.avancar(10);assert(a.passos==100&&a.bola.y==b.bola.y);auto c=inicio();c.avancar(1000);assert(c.passos==10&&c.atrasados==90);}
 {auto j=inicio();j.bola={7,150,-100,0};j.avancar(10);assert(j.bola.x==7&&j.bola.vx==100&&j.led);j.avancar(100);j.avancar(100);assert(!j.led);}
 {auto j=inicio();j.bola={178,197,0,100};j.avancar(20);assert(j.bola.vy<0&&j.bola.vx>0);j.bola={160,207,0,-100};j.avancar(10);assert(j.bola.vy==-100);}
 {auto j=inicio();auto b=j.blocos[16];j.bola={float(b.x+15),float(b.y+b.a+4),0,-100};j.avancar(20);assert(j.destruidos==1&&j.pontos==10&&!j.blocos[16].ativo&&j.bola.vy>0);for(int i=0;i<24;i++)j.blocos[i].ativo=i==17;j.destruidos=23;b=j.blocos[17];j.combo=8;j.bola={float(b.x+15),float(b.y+b.a+4),0,-100};j.avancar(20);assert(j.fase==CONCLUIDO&&j.pontos==60&&!j.led);}
 {auto j=inicio();for(int i=0;i<3;i++){j.saque=0;j.bola.y=230;j.avancar(10);}assert(j.fase==PERDEU&&j.vidas==0);assert(j.sessao("iniciar")&&j.vidas==3);for(auto& b:j.blocos)assert(b.ativo);}
 {auto j=inicio();j.pontos=50;assert(!j.sessao("iniciar")&&j.pontos==50);assert(j.comandarLed("ligar"));auto b=j.bola;j.avancar(100);assert(j.bola.y==b.y&&j.led&&j.fase==PAUSADO);j.sensor(0,false);assert(j.led);j.comandarLed("desligar");assert(!j.led);assert(!j.comandarLed("x"));j.comandarLed("automatico");assert(j.fase==PAUSADO);assert(j.sessao("retomar")&&j.modo==AUTOMATICO);}
 {Jogo j;for(int i=0;i<150;i++){j.agora=i;j.registrar("TESTE","evento");}assert(j.totalEventos==100&&j.descartados==50);for(int i=0;i<100;i++)assert(j.eventos[(j.inicioEventos+i)%100].seq==unsigned(i+51));}
 {Video v;v.pixel(0,0,0);v.pixel(1,0,1);v.pixel(2,0,2);v.pixel(3,0,3);assert(v.quadro[0]==0x1b);v.retangulo(-100,-100,110,110,3);v.retangulo(319,223,100,100,2);assert((v.quadro[TAM_QUADRO-1]&3)==2);}
 {Jogo j;j.sensor(35,true);Video v;v.gerar(j);assert(sizeof(v.quadro)==17920);if(argc>1){std::ofstream f(argv[1],std::ios::binary);f.write(reinterpret_cast<char*>(v.quadro),sizeof v.quadro);}}
 {char valor[16]{};
  auto aceita=[&](const char* s,const char* chave="modo"){return lerComando(s,std::strlen(s),chave,valor);};
  assert(aceita("{\"modo\":\"ligar\"}"));
  assert(aceita(" { \"modo\" : \"desligar\" } \n"));
  assert(aceita(R"({"m\u006fdo":"l\u0069gar"})"));
  assert(aceita("{\"acao\":\"retomar\"}","acao"));
  for(const char* s:{"{\"acao\":\"calmo\"}","{\"acao\":\"normal\"}","{\"acao\":\"forca\"}","{\"acao\":\"treino\"}","{\"acao\":\"menu\"}","{\"acao\":\"proximo\"}","{\"acao\":\"chapeu\"}"})assert(lerComando(s,std::strlen(s),"acao",valor));
  for(const char* s:{"", "null", "[]", "{}", "{", "{\"modo\":true}", "{\"modo\":\"x\"}", "{\"modo\":\"ligar\",\"modo\":\"desligar\"}", "{\"modo\":\"ligar\",}", "{\"acao\":\"iniciar\"}", "{\"modo\":\"ligar\"}x", R"({"modo":"ligar\u0000x"})", R"({"modo":"ligar\q"})"})assert(!aceita(s));
  const char nul[]="{\"modo\":\"ligar\"}\0resto";assert(!lerComando(nul,sizeof(nul)-1,"modo",valor));
  char grande[129];std::memset(grande,' ',sizeof grande);assert(!lerComando(grande,sizeof grande,"modo",valor));
  // Truncar em cada byte jamais pode aceitar o prefixo de um objeto incompleto.
  const char* corpo="{\"modo\":\"automatico\"}";for(size_t n=0;n<std::strlen(corpo);n++)assert(!lerComando(corpo,n,"modo",valor));
 }
 puts("11 grupos nativos aprovados (motor, logs, tempo e rasterizador).");
}
