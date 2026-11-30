#include "../firmware/neo_mova/pipo_video.h"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <cstring>

using namespace pipo;

int main(int argc,char** argv){
  {
    Engine g;
    assert(!g.command("calmo"));
    g.sensor(20,true,70); // a primeira borda ainda não é confirmada
    assert(!g.legUp);
    g.sensor(20,true,140);
    assert(g.sensorValid&&g.legUp&&g.metrics.transitions==1);
    assert(g.command("calmo")&&g.phase==Phase::Run&&g.mode==Mode::Calm);
    assert(g.objectCount>30);
  }
  {
    Engine g;
    g.sensor(20,true,70);g.sensor(20,true,140);assert(g.command("normal"));
    g.sensor(40,true,210);assert(g.legUp); // histerese: 28–32 cm preserva o estado
    g.sensor(40,true,280);assert(!g.legUp);
    g.sensor(0,false,350);assert(g.sensorValid);
    g.sensor(0,false,420);assert(!g.sensorValid&&g.phase==Phase::Lost);
    g.sensor(40,true,490);assert(g.phase==Phase::Lost);
    g.sensor(40,true,560);assert(g.sensorValid&&g.phase==Phase::Run);
  }
  {
    Engine g;
    g.sensor(20,true,70);g.sensor(20,true,140);assert(g.command("forca"));
    assert(g.phase==Phase::Fly&&g.flight==Flight::Kite&&g.flightNeed==16);
    for(uint32_t t=150;t<16500;t+=10)g.tick(10,t);
    assert(g.phase==Phase::Fly&&g.flightGot>=16);
    for(uint32_t t=16500;t<19600;t+=10)g.tick(10,t);
    assert(g.phase==Phase::ForceRest&&g.metrics.holdsWon==1&&g.metrics.holdsPerfect==1);
  }
  {
    Engine g;
    g.sensor(40,true,70);g.sensor(40,true,140);assert(g.command("calmo"));
    for(uint32_t t=150;t<5000;t+=10)g.tick(10,t);
    assert(g.phase==Phase::Run&&g.fish>0&&g.score>0);
    assert(g.metrics.maxCombo>0);
  }
  {
    Engine g;
    g.sensor(40,true,70);g.sensor(40,true,140);assert(g.command("calmo"));
    assert(g.command("pausar")&&g.phase==Phase::Paused);
    g.tick(500,1000);assert(g.progress==0);
    assert(g.command("retomar")&&g.phase==Phase::Run);
    g.command("menu");assert(g.phase==Phase::Menu);
  }
  {
    Engine g;g.unlockedHats=0b000101;g.hat=0;assert(g.command("chapeu")&&g.hat==2);
    g.mode=Mode::Calm;g.stage=2;g.stars[0]=g.stars[1]=g.stars[2]=3;g.score=900;g.phase=Phase::Rest;g.phaseTime=8.99f;
    g.tick(10,9000);assert(g.phase==Phase::End&&g.bestScore==900&&g.bestStars==9);
    assert((g.unlockedHats&(1u<<1))&&(g.unlockedHats&(1u<<4))&&g.persistenceDirty);
  }
  {
    Engine g;Video v;v.generate(g);assert(sizeof(v.frame)==FRAME_BYTES);bool ink=false;
    for(uint8_t b:v.frame){if(b){ink=true;break;}}
    assert(ink);
    uint8_t first=v.frame[0];v.pixel(-1,0,3);assert(v.frame[0]==first);
    g.sensor(40,true,70);g.sensor(40,true,140);assert(g.command("calmo"));g.tick(10,150);v.generate(g);
    if(argc>1){std::ofstream f(argv[1],std::ios::binary);f.write(reinterpret_cast<char*>(v.frame),sizeof v.frame);}
  }
  std::puts("Pipo: 5 grupos nativos de estado, sensor, desafio, pontuação e comandos aprovados.");
}
