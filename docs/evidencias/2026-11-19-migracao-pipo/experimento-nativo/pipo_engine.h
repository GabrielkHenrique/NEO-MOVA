#pragma once

// Núcleo nativo do Pipo. Sem Arduino, Wi-Fi, heap dinâmico ou dependência da tela.
// O chamador fornece tempo, distância e comandos; toda decisão da partida ocorre aqui.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace pipo {
constexpr unsigned MAX_OBJECTS = 256;
constexpr unsigned MAX_PENDING = 16;
constexpr unsigned MAX_HOLDS = 8;
constexpr unsigned MAX_EVENTS = 64;

enum class Phase : uint8_t { Menu, Train, Run, Fly, Rest, ForceRest, End, Lost, Paused };
enum class Mode : uint8_t { Calm, Normal, Force };
enum class Kind : uint8_t { Fish, AirFish, Gold, Puff, Gate, Gull, Ramp, Walrus, Canal, WaterFish, Long };
enum class Flight : uint8_t { Kite, Whale, Rocket };
enum class FlightPhase : uint8_t { Wait, Air, Land };

struct Object { Kind kind{}; int32_t p=0, len=0; float down=0; uint8_t flags=0; bool done=false, wet=false; };
struct Pending { uint16_t object=0; float remaining=0; bool active=false; };
struct Hold { Flight kind{}; float need=0,best=0; uint8_t drops=0; bool ok=false; };
struct Event { uint32_t seq=0,ms=0; char kind[12]{},text[48]{}; };
struct Metrics {
  uint32_t sensorSamples=0,sensorValidSamples=0,sensorInvalid=0,invalidEpisodes=0,transitions=0,transitionLatencyLastMs=0,transitionLatencyMaxMs=0,frames=0,frameDrops=0;
  uint32_t hops=0,gates=0,gulls=0,canals=0,canalsDry=0,maxCombo=0,freeLifts=0,replays=0;
  uint32_t holdsTotal=0,holdsWon=0,holdsPerfect=0;
  uint64_t raisedMs=0; uint32_t longestRaisedMs=0;
};

struct Engine {
  Phase phase=Phase::Menu, beforePause=Phase::Menu;
  Mode mode=Mode::Calm;
  FlightPhase flightPhase=FlightPhase::Wait;
  Flight flight=Flight::Kite;
  Object objects[MAX_OBJECTS]{}; unsigned objectCount=0;
  Pending pending[MAX_PENDING]{}; unsigned pendingCount=0;
  Hold holds[MAX_HOLDS]{}; unsigned holdCount=0;
  Event events[MAX_EVENTS]{}; unsigned eventStart=0,eventCount=0;
  Metrics metrics{};
  uint32_t now=0, rng=0x5049504f, eventSeq=0, discardedEvents=0, steps=0, droppedSteps=0;
  int stage=0, lives=3, points=0, fish=0, totalFish=0, combo=0, stars[3]{}, score=0;
  int menuSelection=0, holdBase=16, unlockedHats=1, hat=0,bestScore=0,bestStars=0;
  float distanceCm=0, progress=0, stageStart=0, world=0, speed=56, height=0, holdProgress=0;
  float phaseTime=0, restTime=0, graceTime=0, eventTimer=13, holdGrace=1.15f;
  float legUpSeconds=0, legLongest=0, stageFish=0, stageAirFish=0, stageAvailable=1;
  float flightNeed=0, flightHeld=0, flightGot=0, flightBest=0, flightElapsed=0, flightDown=0, flightLandTime=0;
  uint8_t flightDrops=0;
  float pauseTime=0, resumeTo=0, fever=0, feverPoints=0, groundFishRun=0;
  float flightMark=0,flightFishTimer=.52f,flightFishDistance=260;
  uint16_t stageGroundAvailable=0,stageGroundCollected=0,stageOkFlights=0,stagePerfectFlights=0;
  bool sensorValid=false, legUp=false, previousLeg=false, wet=false, hadPlay=false;
  bool audioEnabled=true, newRecord=false, flightFishSpawned=false,trained=false,persistenceDirty=false;
  bool signalOk=false; uint8_t candidate=0,candidateCount=0,invalidRun=0,validRun=0,confirmed=0;
  uint8_t trainStep=0,trainFish=0; float trainProgress=0,trainDone=0,trainFishDistance[3]{180,230,280};
  uint32_t lastTransitionMs=0,candidateSince=0;

  static float clamp(float v,float lo,float hi){return std::max(lo,std::min(hi,v));}
  uint32_t random(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return rng;}
  float random01(){return (random()&0xFFFFFF)/16777216.0f;}
  void log(const char* kind,const char* text){
    unsigned i=(eventStart+eventCount)%MAX_EVENTS;
    if(eventCount==MAX_EVENTS){eventStart=(eventStart+1)%MAX_EVENTS;++discardedEvents;}else ++eventCount;
    Event& e=events[i];e={};e.seq=++eventSeq;e.ms=now;
    std::strncpy(e.kind,kind,sizeof(e.kind)-1);std::strncpy(e.text,text,sizeof(e.text)-1);
  }
  void setPhase(Phase p,const char* why){if(phase!=p){phase=p;phaseTime=0;log("FASE",why);}}
  static const char* phaseName(Phase p){switch(p){case Phase::Menu:return"menu";case Phase::Train:return"treino";case Phase::Run:return"corrida";case Phase::Fly:return"voo";case Phase::Rest:return"descanso";case Phase::ForceRest:return"intervalo";case Phase::End:return"fim";case Phase::Lost:return"sem_sinal";case Phase::Paused:return"pausado";}return"?";}
  static const char* modeName(Mode m){return m==Mode::Calm?"calmo":m==Mode::Normal?"normal":"forca";}
  static const char* flightName(Flight f){return f==Flight::Kite?"pipa":f==Flight::Whale?"baleia":"foguete";}
  float grace()const{return mode==Mode::Normal?.48f:mode==Mode::Force? .60f:.60f;}
  float holdGraceSeconds()const{return mode==Mode::Normal?.90f:mode==Mode::Force?1.05f:1.15f;}
  float holdFor(int l)const{return holdBase+2*l;}
  void unlockHat(unsigned id){if(id>=6)return;unsigned bit=1u<<id;if(unlockedHats&bit)return;unlockedHats|=bit;hat=static_cast<int>(id);persistenceDirty=true;log("CHAPEU","desbloqueado");}
  void nextHat(){for(unsigned n=1;n<=6;++n){unsigned candidate=(static_cast<unsigned>(hat)+n)%6;if(unlockedHats&(1u<<candidate)){hat=static_cast<int>(candidate);persistenceDirty=true;return;}}}
  int rankTier()const{unsigned total=stars[0]+stars[1]+stars[2],ok=0,perfect=0;for(unsigned i=0;i<holdCount;++i)if(holds[i].ok){++ok;if(holds[i].drops==0)++perfect;}if(mode==Mode::Force){if(perfect>=3)return 4;if(ok>=3)return 3;if(ok>=2)return 2;return 1;}bool allPerfect=holdCount>=6&&perfect>=6;if(total==9&&allPerfect)return 4;if(total>=8)return 3;if(total>=6)return 2;return 1;}
  void finishSession(){setPhase(Phase::End,"entrega_concluida");unlockHat(1);int total=stars[0]+stars[1]+stars[2],tier=rankTier();if(mode!=Mode::Force&&total>bestStars){bestStars=total;persistenceDirty=true;}if(score>bestScore){bestScore=score;persistenceDirty=true;}if(tier>=2)unlockHat(4);}

  void sensor(float cm,bool valid,uint32_t timestamp){
    now=timestamp;++metrics.sensorSamples;
    bool accepted=valid&&std::isfinite(cm)&&cm>=5&&cm<=60;
    if(accepted){distanceCm=cm;invalidRun=0;++validRun;++metrics.sensorValidSamples;
      uint8_t next=cm<=28?1:cm>=32?0:candidate;
      if(next==candidate){if(candidateCount<255)++candidateCount;}else{candidate=next;candidateCount=1;candidateSince=timestamp;}
      if(!signalOk&&validRun>=2){signalOk=true;log("SENSOR","leitura_recuperada");}
      if(candidateCount>=2&&candidate!=confirmed){confirmed=candidate;metrics.transitionLatencyLastMs=timestamp-candidateSince;metrics.transitionLatencyMaxMs=std::max(metrics.transitionLatencyMaxMs,metrics.transitionLatencyLastMs);log("PERNA",confirmed?"levantada":"abaixada");}
    }else{distanceCm=0;validRun=0;++metrics.sensorInvalid;if(invalidRun<255)++invalidRun;if(invalidRun>=2&&signalOk){signalOk=false;++metrics.invalidEpisodes;log("SENSOR","sem_leitura_valida");}}
    sensorValid=signalOk;
    legUp=confirmed==1;
    if(legUp!=previousLeg){previousLeg=legUp;++metrics.transitions;lastTransitionMs=now;if(legUp&&phase==Phase::Run&&!precisaLevantar(220))++metrics.freeLifts;log("PERNA",legUp?"levantada":"abaixada");}
    if(!sensorValid&&phase!=Phase::Menu&&phase!=Phase::End&&phase!=Phase::Paused&&phase!=Phase::Lost){beforePause=phase;setPhase(Phase::Lost,"aguardando_sensor");}
    else if(sensorValid&&phase==Phase::Lost){phase=beforePause==Phase::Lost?Phase::Menu:beforePause;phaseTime=0;log("SENSOR","leitura_recuperada");}
  }

  static const char* const LEVELS[3];
  void generate(int l){
    objectCount=pendingCount=0;stage=l;stageFish=stageAirFish=0;stageAvailable=0;eventTimer=13;groundFishRun=0;
    stageGroundAvailable=stageGroundCollected=stageOkFlights=stagePerfectFlights=0;
    const char* s=LEVELS[l];const int32_t base=static_cast<int32_t>(progress);
    stageStart=progress;
    for(unsigned i=0;s[i]&&objectCount+2<MAX_OBJECTS;){
      char c=s[i];int32_t at=base+static_cast<int32_t>(i)*20;
      if(c=='w'||c=='='){
        unsigned j=i;while(s[j]==c)++j;unsigned n=j-i;
        objects[objectCount++]={Kind::Canal,at,static_cast<int32_t>(n*20),0,static_cast<uint8_t>(c=='='?1:0),false,false};
        for(unsigned k=0;k<n&&objectCount<MAX_OBJECTS;++k)objects[objectCount++]={Kind::WaterFish,at+static_cast<int32_t>(k*20+10),0,0,static_cast<uint8_t>(c=='='?1:0),false,false};
        stageAvailable+=n+(c=='='?4:3);i=j;continue;
      }
      Kind k;bool add=true;
      switch(c){case'f':k=Kind::Fish;stageAvailable+=1;++stageGroundAvailable;break;case'a':k=Kind::AirFish;stageAvailable+=1;stageAirFish+=1;break;case'F':k=Kind::Gold;stageAvailable+=3;break;case'p':k=Kind::Puff;break;case'G':k=Kind::Gate;break;case'g':k=Kind::Gull;stageAvailable+=2;break;case'^':k=Kind::Ramp;stageAvailable+=5;break;case'm':k=Kind::Walrus;stageAvailable+=3;break;case'K':k=Kind::Long;stageAvailable+=holdFor(l)*2.4f+8;break;case'B':k=Kind::Long;stageAvailable+=holdFor(l)*2.4f+8;break;case'R':k=Kind::Long;stageAvailable+=holdFor(l)*2.4f+8;break;default:add=false;}
      if(add){uint8_t tag=c=='K'?0:c=='B'?1:c=='R'?2:0;objects[objectCount++]={k,at,0,0,tag,false,false};}
      ++i;
    }
    log("FASE","bioma_iniciado");
  }
  void clearRun(){
    progress=stageStart=world=score=0;speed=mode==Mode::Normal?74:mode==Mode::Force?58:56;
    fish=totalFish=combo=0;lives=3;stage=0;std::memset(stars,0,sizeof stars);fever=feverPoints=groundFishRun=0;
    holdCount=0;wet=false;holdProgress=0;legUpSeconds=legLongest=0;
    metrics.hops=metrics.gates=metrics.gulls=metrics.canals=metrics.canalsDry=metrics.maxCombo=metrics.freeLifts=0;
    metrics.holdsTotal=metrics.holdsWon=metrics.holdsPerfect=0;
    metrics.raisedMs=metrics.longestRaisedMs=0;generate(0);
  }
  bool start(Mode m){if(!sensorValid)return false;if(hadPlay)++metrics.replays;mode=m;clearRun();hadPlay=true;
    if(mode==Mode::Force){stage=0;beginFlight(Flight::Kite,holdFor(0));}
    else setPhase(Phase::Run,"partida_iniciada");
    log("COMANDO","iniciar");return true;}
  bool command(const char* value){
    if(!std::strcmp(value,"iniciar"))return start(Mode::Calm);
    if(!std::strcmp(value,"calmo"))return start(Mode::Calm);
    if(!std::strcmp(value,"normal"))return start(Mode::Normal);
    if(!std::strcmp(value,"forca"))return start(Mode::Force);
    if(!std::strcmp(value,"treino")){if(!sensorValid)return false;mode=Mode::Calm;clearRun();trainStep=0;trainProgress=trainDone=0;trainFish=0;stage=0;phaseTime=0;setPhase(Phase::Train,"treino_iniciado");return true;}
    if(!std::strcmp(value,"pausar")&&(phase==Phase::Run||phase==Phase::Fly||phase==Phase::Rest||phase==Phase::Train||phase==Phase::ForceRest)){beforePause=phase;setPhase(Phase::Paused,"pausado");return true;}
    if(!std::strcmp(value,"retomar")&&phase==Phase::Paused){setPhase(beforePause,"retomado");return true;}
    if(!std::strcmp(value,"menu")){setPhase(Phase::Menu,"menu");return true;}
    if(!std::strcmp(value,"chapeu")){nextHat();return true;}
    if(!std::strcmp(value,"proximo")){menuSelection=(menuSelection+1)%4;return true;}
    return false;
  }
  void beginFlight(Flight f,float need){flight=f;flightNeed=need;flightHeld=flightGot=flightBest=flightElapsed=flightDown=flightLandTime=flightMark=0;flightFishTimer=.52f;flightFishDistance=260;flightFishSpawned=false;flightDrops=0;holdGrace=holdGraceSeconds();flightPhase=legUp?FlightPhase::Air:FlightPhase::Wait;setPhase(Phase::Fly,"desafio_iniciado");log("DESAFIO",flightName(flight));}
  void finishFlight(bool ok){
    if(holdCount<MAX_HOLDS)holds[holdCount++]={flight,flightNeed,flightBest,flightDrops,ok};
    ++metrics.holdsTotal;if(ok){++metrics.holdsWon;++stageOkFlights;if(flightDrops==0){++metrics.holdsPerfect;++stagePerfectFlights;}int bonus=(flightDrops==0?8:4)+static_cast<int>(flightGot/5);fish+=bonus;totalFish+=bonus;score+=bonus*150+(flightDrops==0?1500:700);}
    if(ok&&flightDrops==0){unlockHat(5);}
    if(ok&&flight==Flight::Whale){unlockHat(3);}
    log("DESAFIO",ok?"concluido":"encerrado");flightPhase=FlightPhase::Land;flightLandTime=0;
  }
  bool airNeeded(Kind k)const{return k==Kind::AirFish||k==Kind::Gold||k==Kind::Puff||k==Kind::Gate||k==Kind::Gull||k==Kind::Ramp||k==Kind::Walrus;}
  bool precisaLevantar(float range)const{if(pendingCount)return true;for(unsigned i=0;i<objectCount;++i){const Object& o=objects[i];float d=o.p-progress;if(!o.done&&d<range&&d>-20&&(airNeeded(o.kind)||o.kind==Kind::Long))return true;if(o.kind==Kind::Canal&&d<range&&d+o.len>0)return true;}return false;}
  void addFever(float pointsNow){if(phase!=Phase::Run||fever>0)return;feverPoints+=pointsNow;if(feverPoints>=12){feverPoints=0;fever=8;unlockHat(2);log("BONUS","festa_da_aurora");}}
  void gain(int n){int mult=fever>0&&phase==Phase::Run?2:1,amount=n*mult;fish+=amount;totalFish+=amount;score+=amount*100;++combo;metrics.maxCombo=std::max(metrics.maxCombo,static_cast<uint32_t>(combo));}
  void award(Kind k){
    if(k==Kind::Gate){++metrics.gates;if(fever>0){fish+=5;totalFish+=5;score+=600;}else{score+=250;addFever(2);}++combo;metrics.maxCombo=std::max(metrics.maxCombo,static_cast<uint32_t>(combo));}
    else if(k==Kind::Puff){score+=150;addFever(2);++combo;metrics.maxCombo=std::max(metrics.maxCombo,static_cast<uint32_t>(combo));}
    else if(k==Kind::Ramp){++metrics.hops;gain(5);score+=400;addFever(4);}
    else if(k==Kind::Walrus){gain(3);score+=250;addFever(3);}
    else if(k==Kind::AirFish){gain(1);++stageAirFish;addFever(1);}
    else if(k==Kind::Gold){gain(3);addFever(3);}
    else if(k==Kind::Gull){++metrics.gulls;gain(2);addFever(3);unlockHat(1);}
  }
  void miss(Kind k){if(k==Kind::Puff&&fever>0){gain(3);return;}if(k==Kind::Gate){combo=0;fish=std::max(0,fish-2);}else if(k==Kind::Puff){combo=0;fish=std::max(0,fish-1);}log("OBSTACULO","janela_perdida");}
  void run(float dt){
    float graceNow=grace();
    float target=mode==Mode::Normal?74:mode==Mode::Force?58:56;
    speed+=(target-speed)*std::min(1.0f,dt*4.5f);progress+=speed*dt;world+=speed*dt;
    for(unsigned i=0;i<objectCount;++i){Object& o=objects[i];if(o.done||o.p>static_cast<int32_t>(progress))continue;if(o.kind==Kind::Canal)continue;o.done=true;
      if(o.kind==Kind::Fish){if(!legUp){gain(1);++stageFish;++stageGroundCollected;if(++groundFishRun>=8){groundFishRun=0;fish+=2;totalFish+=2;score+=200;}}}
      else if(o.kind==Kind::WaterFish){if(legUp)gain(1);}
      else if(o.kind==Kind::Long){Flight f=o.flags==0?Flight::Kite:o.flags==1?Flight::Whale:Flight::Rocket;beginFlight(f,holdFor(stage));return;}
      else if(airNeeded(o.kind)){if(legUp)award(o.kind);else if(pendingCount<MAX_PENDING)pending[pendingCount++]={static_cast<uint16_t>(i),graceNow,true};}
    }
    for(unsigned i=0;i<pendingCount;++i){Pending& q=pending[i];if(!q.active)continue;q.remaining-=dt;Object& o=objects[q.object];if(legUp){award(o.kind);q.active=false;}else if(q.remaining<=0){miss(o.kind);q.active=false;}}
    unsigned alive=0;for(unsigned i=0;i<pendingCount;++i)if(pending[i].active)pending[alive++]=pending[i];pendingCount=alive;
    // A canal is scored only if the leg stays above water; a missed interval marks it wet.
    for(unsigned i=0;i<objectCount;++i){Object& c=objects[i];if(c.kind!=Kind::Canal)continue;int32_t x=static_cast<int32_t>(progress);if(x>=c.p&&x<c.p+c.len){if(!legUp){c.down+=dt;if(c.down>graceNow)c.wet=true;}else c.down=0;}if(x>=c.p+c.len&&!c.done){c.done=true;++metrics.canals;if(!c.wet){++metrics.canalsDry;unsigned b=(c.flags&1)?4:3;fish+=b;totalFish+=b;score+=b*150;addFever(4);}}}
    eventTimer-=dt;if(eventTimer<=0&&!legUp&&pendingCount==0){eventTimer=14+random01()*8;unsigned which=random()%3;if(which==0){fish+=4;totalFish+=4;score+=400;log("BONUS","chuva_de_peixes");}}
    float hTarget=0;if((phase==Phase::Run||phase==Phase::Train)&&legUp)hTarget=38;
    if(phase==Phase::Fly&&flightPhase==FlightPhase::Air&&legUp)hTarget=flight==Flight::Whale?50:68;
    height+=clamp(hTarget-height,-235*dt,235*dt);
    if(progress>=stageStart+static_cast<float>(std::strlen(LEVELS[stage]))*20.0f){float r=fish/std::max(1.0f,stageAvailable),g=static_cast<float>(stageGroundCollected)/std::max(1,static_cast<int>(stageGroundAvailable));stars[stage]=r>=.7f&&stagePerfectFlights>0&&g>=.55f?3:r>=.45f&&stageOkFlights>0&&g>=.3f?2:1;setPhase(Phase::Rest,"bioma_concluido");phaseTime=0;}
  }
  void training(float dt){
    if(trainDone>0){trainDone-=dt;if(trainDone<=0){
      if(trainStep>=2){trained=true;persistenceDirty=true;mode=Mode::Calm;clearRun();setPhase(Phase::Run,"treino_concluido");return;}
      ++trainStep;trainProgress=0;trainFish=0;if(trainStep==1){trainFishDistance[0]=110;trainFishDistance[1]=165;trainFishDistance[2]=220;}
    }return;}
    if(trainStep==0){if(legUp){trainProgress+=dt;if(trainProgress>=.6f)trainDone=1.8f;}else trainProgress=0;}
    else if(trainStep==1){for(float& d:trainFishDistance){d-=48*dt;if(d<=0){d=240;if(!legUp){++trainFish;++fish;++totalFish;score+=100;}}}if(!legUp&&trainFish>=3)trainDone=1.8f;}
    else{if(legUp){trainProgress+=dt;if(trainProgress>=3)trainDone=2.2f;}else trainProgress=std::max(0.0f,trainProgress-dt*.4f);}
  }
  void flightStep(float dt){
    flightElapsed+=dt;
    if(flightPhase==FlightPhase::Land){flightLandTime+=dt;if(flightLandTime>=3){if(mode==Mode::Force){if(stage>=2)setPhase(Phase::End,"desafio_forca_concluido");else setPhase(Phase::ForceRest,"descanso_forca");}else setPhase(Phase::Run,"retorno_a_rota");}return;}
    if(flightPhase==FlightPhase::Wait){if(legUp){flightPhase=FlightPhase::Air;flightElapsed=0;}else if(flightElapsed>24)finishFlight(false);return;}
    if(flightPhase==FlightPhase::Air){if(legUp){flightDown=0;flightHeld+=dt;flightGot+=dt;flightBest=std::max(flightBest,flightHeld);}else{flightDown+=dt;if(flightDown>holdGrace){flightPhase=FlightPhase::Wait;++flightDrops;flightHeld=0;flightMark=0;combo=0;}}
      flightFishTimer-=dt;if(flightFishTimer<=0){flightFishTimer=.52f;flightFishDistance=260;flightFishSpawned=true;}
      if(flightFishSpawned){flightFishDistance-=speed*dt;if(flightFishDistance<=0){if(legUp)gain(1);flightFishSpawned=false;}}
      if(flightHeld>=flightMark+5&&flightGot<flightNeed-.8f){flightMark+=5;fish+=2;totalFish+=2;score+=300;}
      if(flightGot>=flightNeed){finishFlight(true);return;}
      if(flightElapsed>flightNeed*2+18)finishFlight(false);
    }
  }
  void tick(uint32_t elapsedMs,uint32_t timestamp){
    now=timestamp;++steps;float dt=std::min<uint32_t>(elapsedMs,100)/1000.0f;if(phase==Phase::Paused||phase==Phase::Menu||phase==Phase::End||phase==Phase::Lost)return;
    phaseTime+=dt;
    if(fever>0)fever=std::max(0.0f,fever-dt);
    if(phase==Phase::Run||phase==Phase::Fly||phase==Phase::Train){if(legUp){legUpSeconds+=dt;legLongest=std::max(legLongest,legUpSeconds);metrics.raisedMs+=static_cast<uint32_t>(dt*1000);metrics.longestRaisedMs=std::max(metrics.longestRaisedMs,static_cast<uint32_t>(legLongest*1000));}else legUpSeconds=0;}
    switch(phase){case Phase::Run:run(dt);break;case Phase::Fly:flightStep(dt);break;
      case Phase::Rest:if(phaseTime>=9){fish=0;combo=0;++stage;if(stage>=3)finishSession();else{progress=0;generate(stage);setPhase(Phase::Run,"proximo_bioma");}}break;
      case Phase::ForceRest:if(phaseTime>=12){++stage;if(stage>=3)finishSession();else beginFlight(stage==1?Flight::Whale:Flight::Rocket,holdFor(stage));}break;
      case Phase::Train:training(dt);break;default:break;}
  }
  unsigned activeObjects()const{unsigned n=0;for(unsigned i=0;i<objectCount;++i)if(!objects[i].done)++n;return n;}
};

inline const char* const Engine::LEVELS[3]={
  ".........fffff....^....ffff....G.....fff....aaaF....m....ffff....g....fff.....wwwwwwwwwwww.....ffff.....K.....ff..ff..ff..ff..ff..ff..ff..ff.....G.....ffff....^....fff....p....aaaF.....B.....ff..ff..ff..ff..ff..ff..ff..ff.....G....^....fffff",
  ".........ffff....m....ffff....G....^....fff...aaaF....g....ffff.....===============.....fff....G....ffff.....B.....ff..ff..ff..ff..ff..ff..ff..ff.....p....fff....^....G....g....ffff....aaaF.....R.....ff..ff..ff..ff..ff..ff..ff..ff.....G....p....ffff....F",
  ".........ffff....^....G....ffff....m....fff....g....aaaF....ffff.....================.....ffff....G.....K.....ff..ff..ff..ff..ff..ff..ff..ff.....p....ffff.....wwwwwwwwwwww.....^....fff....aaaF.....R.....ff..ff..ff..ff..ff..ff..ff..ff.....G....m....ffff....F"
};
}
