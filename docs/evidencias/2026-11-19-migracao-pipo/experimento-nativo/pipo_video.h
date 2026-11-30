#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include "pipo_engine.h"

namespace pipo {
constexpr unsigned WIDTH=320,HEIGHT=224,FRAME_BYTES=WIDTH*HEIGHT/2;
constexpr const char* FRAME_FORMAT="indexed4-320x224-pipo-v1";

// Paleta do terminal (índice 0..3): noite, mar, gelo e faísca.
constexpr uint8_t PALETTE[16][3]={{7,11,26},{12,18,42},{21,36,84},{32,65,130},{42,103,164},{54,145,183},{76,196,196},{141,239,217},{240,248,255},{255,210,63},{255,122,61},{232,74,95},{94,35,92},{155,107,255},{92,242,168},{255,255,255}};

struct Video {
  uint8_t frame[FRAME_BYTES]{};
  void clear(uint8_t color=0){std::memset(frame,(color&15)*0x11,sizeof(frame));}
  void pixel(int x,int y,uint8_t color){
    if(static_cast<unsigned>(x)>=WIDTH||static_cast<unsigned>(y)>=HEIGHT)return;
    unsigned i=static_cast<unsigned>(y)*WIDTH+static_cast<unsigned>(x),shift=(i&1)?0:4;
    frame[i>>1]=static_cast<uint8_t>((frame[i>>1]&~(15u<<shift))|((color&15u)<<shift));
  }
  uint8_t get(int x,int y)const{unsigned i=static_cast<unsigned>(y)*WIDTH+static_cast<unsigned>(x);return(frame[i>>1]>>((i&1)?0:4))&15;}
  void rect(int x,int y,int w,int h,uint8_t color){
    int x0=std::max(0,x),y0=std::max(0,y),x1=std::min<int>(WIDTH,x+w),y1=std::min<int>(HEIGHT,y+h);
    for(int py=y0;py<y1;++py)for(int px=x0;px<x1;++px)pixel(px,py,color);
  }
  void line(int x0,int y0,int x1,int y1,uint8_t color){
    int dx=std::abs(x1-x0),sx=x0<x1?1:-1,dy=-std::abs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;
    for(;;){pixel(x0,y0,color);if(x0==x1&&y0==y1)break;int e2=2*err;if(e2>=dy){err+=dy;x0+=sx;}if(e2<=dx){err+=dx;y0+=sy;}}
  }
  static uint8_t glyph(char c,unsigned row){
    // Fonte 5x7 compacta. Letras sem acento são usadas no quadro; a página pode exibir texto completo.
    static const uint8_t font[42][7]={
      {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
      {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
      {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
      {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
      {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
      {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
      {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
      {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
      {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
      {14,17,17,14,17,17,14},{14,17,17,15,1,1,14},{0,4,4,0,4,4,0},{0,0,0,31,0,0,0},
      {0,0,0,0,0,4,8},{0,0,14,1,15,17,15},{0,16,16,30,17,17,30}
    };
    if(c>='a'&&c<='z')c=static_cast<char>(c-'a'+'A');
    unsigned i=c>='A'&&c<='Z'?static_cast<unsigned>(c-'A'):c>='0'&&c<='9'?26u+static_cast<unsigned>(c-'0'):c==':'?36:c=='-'?37:c=='.'?38:c=='+'?39:c=='/'?40:c=='!'?41:38;
    return font[i][row];
  }
  void text(const char* s,int x,int y,uint8_t color,unsigned scale=1){
    if(!s)return;
    for(;*s;++s){char c=*s;if(c==' '){x+=6*static_cast<int>(scale);continue;}
      for(unsigned row=0;row<7;++row){uint8_t bits=glyph(c,row);for(unsigned col=0;col<5;++col)if(bits&(1u<<(4-col))){
        rect(x+static_cast<int>(col*scale),y+static_cast<int>(row*scale),static_cast<int>(scale),static_cast<int>(scale),color);
      }}x+=6*static_cast<int>(scale);
    }
  }
  void penguin(int x,int y,bool raised,int hat){
    static const char* body[20]={"........1111........","......11111111......","....111111111111....","...11118888881111...","..1111888888881111..","..1118888888888111..","..1118888888888111..","..1111888888881111..","...11118888881111...","....111111111111....",".....1111111111.....",".....1111111111.....","....111111111111....","...111..1111..111...","...111..1111..111...","..1111..1111..1111..","..1111..1111..1111..",".AAAA....AAAA....AA.","....................","...................."};
    for(int r=0;r<20;++r)for(int c=0;c<20;++c){char v=body[r][c];if(v=='1')pixel(x+c,y+r,1);else if(v=='8')pixel(x+c,y+r,8);else if(v=='A')pixel(x+c,y+r,10);}
    pixel(x+12,y+6,0);pixel(x+15,y+6,0); // olhos
    rect(x+16,y+9,5,2,3);rect(x+4,y+13,13,2,3);rect(x+2,y+14,5,2,2); // bico e cachecol
    if(raised){line(x+2,y+12,x-5,y+5,9);line(x+3,y+13,x-4,y+5,14);}
    else{line(x+3,y+14,x-3,y+17,10);}
    rect(x+5,y+18,4,2,10);rect(x+13,y+18,4,2,10);
    if(hat==1){rect(x+3,y+1,15,2,11);rect(x+5,y+3,11,2,10);}
    else if(hat==2){rect(x+10,y+6,8,2,0);pixel(x+12,y+6,14);}
    else if(hat==3){rect(x+5,y-5,12,6,12);rect(x+3,y,16,2,9);}
    else if(hat==4){rect(x+5,y-2,13,3,9);line(x+6,y-2,x+7,y-7,9);line(x+7,y-7,x+10,y-2,9);line(x+10,y-2,x+12,y-8,9);line(x+12,y-8,x+15,y-2,9);line(x+15,y-2,x+17,y-7,9);}
    else if(hat==5){rect(x+3,y-2,16,7,13);rect(x+5,y-1,12,5,3);pixel(x+9,y+1,15);}
  }
  void landscape(const Engine& e){
    rect(0,0,320,110,1);for(int y=0;y<110;y+=11)rect(0,y,320,1,0);
    for(int i=0;i<42;++i){uint32_t h=(static_cast<uint32_t>(i)*2654435761u+static_cast<uint32_t>(e.stage+1)*97u);int x=static_cast<int>(h%320),y=static_cast<int>((h>>9)%88);pixel(x,y,(h&3)?8:15);}
    // Aurora em faixas irregulares, sem buffer extra nem operações de ponto flutuante por pixel.
    for(int band=0;band<3;++band){int base=24+band*14;for(int x=0;x<320;x+=5){int y=base+static_cast<int>(std::sin((x+e.world*.6f+band*44)*.025f)*6);rect(x,y,4,band==1?2:1,band==1?6:5);}}
    for(int x=0;x<320;x+=22){int peak=86+static_cast<int>((x*17+e.stage*11)%22);line(x,108,x+11,peak,3);line(x+11,peak,x+22,108,4);}
    for(int x=8;x<320;x+=47){int y=91+static_cast<int>((x*13+e.stage*19)%15);rect(x,y,8,3,7);rect(x-3,y+3,14,2,4);}
  }
  void track(const Engine& e){
    rect(0,109,320,115,3);
    for(int y=111;y<224;++y){float q=(y-110)/114.0f;int half=static_cast<int>(18+q*116);int center=160+static_cast<int>(std::sin((e.progress+e.world)*.0022f)*13*(1-q));
      rect(center-half,y,half*2,1,1);pixel(center-half,y,7);pixel(center+half-1,y,7);
      if((static_cast<int>(e.progress/12)+y/12)%2==0){pixel(center-half/3,y,4);pixel(center+half/3,y,4);}
    }
  }
  void object(const Engine& e,const Object& o){
    int32_t distance=o.p-static_cast<int32_t>(e.progress);if(distance<0||distance>310)return;
    float q=1.0f-distance/330.0f;int y=115+static_cast<int>(q*95),scale=std::max(1,static_cast<int>(q*8));int x=160;
    if(o.kind==Kind::Fish||o.kind==Kind::AirFish||o.kind==Kind::Gold||o.kind==Kind::WaterFish){uint8_t c=o.kind==Kind::Gold?9:6;rect(x-3*scale,y-2*scale,6*scale,4*scale,c);pixel(x+3*scale,y-3*scale,10);}
    else if(o.kind==Kind::Gate){rect(x-8*scale,y-12*scale,3*scale,18*scale,10);rect(x+5*scale,y-12*scale,3*scale,18*scale,10);rect(x-8*scale,y-12*scale,16*scale,3*scale,9);}
    else if(o.kind==Kind::Puff||o.kind==Kind::Walrus){rect(x-6*scale,y-5*scale,12*scale,10*scale,11);rect(x-3*scale,y-7*scale,6*scale,4*scale,8);}
    else if(o.kind==Kind::Ramp){line(x-10*scale,y+5*scale,x,y-9*scale,9);line(x,y-9*scale,x+10*scale,y+5*scale,15);}
    else if(o.kind==Kind::Gull){line(x-8*scale,y,x,y-6*scale,15);line(x,y-6*scale,x+8*scale,y,15);}
    else if(o.kind==Kind::Long){rect(x-5*scale,y-8*scale,10*scale,16*scale,12+o.flags);rect(x-2*scale,y-5*scale,4*scale,4*scale,8);}
    else if(o.kind==Kind::Canal){int width=std::max(12,static_cast<int>(o.len*q*.5f));rect(x-width/2,y,width,4*scale,o.wet?4:6);}
  }
  void generate(const Engine& e){
    clear();landscape(e);track(e);
    if(e.phase==Phase::Menu){rect(53,52,214,52,0);text("PIPO DELIVERY",69,61,3,2);text("RAISE TO FLY",88,91,2,1);}
    for(unsigned i=0;i<e.objectCount;++i)if(!e.objects[i].done)object(e,e.objects[i]);
    int py=164-static_cast<int>(e.height);penguin(150,py,e.legUp,e.hat);
    rect(0,0,320,18,0);text("PIPO",5,5,2);text("SCORE",70,5,2);char n[16];std::snprintf(n,sizeof n,"%d",e.score);text(n,108,5,3);text("FISH",166,5,2);std::snprintf(n,sizeof n,"%d",e.fish);text(n,194,5,3);
    text(e.stage==0?"SUNSET":e.stage==1?"AURORA":"STARS",232,5,2);
    if(e.phase==Phase::Fly){rect(34,30,252,18,0);text("HOLD TO FLY",94,35,3);int w=static_cast<int>(std::min(220.0f,220*e.flightGot/std::max(1.0f,e.flightNeed)));rect(50,54,220,7,1);rect(50,54,w,7,3);}
    if(e.phase==Phase::Rest||e.phase==Phase::ForceRest){rect(49,35,222,24,0);text("REST TIME",116,43,2);}
    if(e.phase==Phase::Paused){rect(70,82,180,38,0);text("PAUSED",128,91,3);}
    if(e.phase==Phase::Lost){rect(41,80,238,40,0);text("SENSOR WAIT",106,89,3);text("MOVE LEG TO RESUME",82,104,2);}
    if(e.phase==Phase::End){rect(44,69,232,58,0);text("DELIVERY DONE",87,78,3);text("GREAT JOB PIPO",95,101,2);}
    rect(0,211,320,13,0);text(e.sensorValid?(e.legUp?"LEG UP - FLY":"LEG DOWN - REST"):"SENSOR SIGNAL LOST",64,214,e.sensorValid?2:3);
  }
};
}
