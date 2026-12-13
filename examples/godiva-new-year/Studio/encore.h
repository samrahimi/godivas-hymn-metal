#include "rivalry.h"
#pragma once
namespace House {
void tabloid(float a,string headline){
 push();move(0,2.84,3.21);
 float f=ramp(a,a+.36);
 ry(-PI*2*(1-out(a,a+.45))+.153*beat(.25));
 rz(.106*beat(.19));scale(.025f+.937f*popin(a,a+.45));
 box({},{6.16,3.84,.108},M(0xffebc9,.05,.56),.051);
 label("THE DAILY PANIC",{0,1.361,.062},5.45,.549,piano,1);
 for(float y:{.96f,.91f,-.416f})box({0,y,.06},{5.69,.033,.036},piano);
 label(headline,{0,.23,.072},5.64,.93,wine,0);
 for(int k=0;k<4;k++)for(int j=0;j<9;j++)box(V((k-1.5)*1.42,-.59-.128*j,.065),V(1.02+rand1(k*512+j)*.32,.047,.012),gun);
 push();move(0,-1.059,.12);rz(.086);box({},{3.82,.779,.087},red);
 label("EXCLUSIVE OPINION",{0,0,.054},3.55,.406,cream);
 pop();pop();
}
void criticHead(V p,int role,float phase,float size=1,float roll=0,float turn=0){
 using namespace Satire;
 Role r=(Role[]){News,Weather,Investor,Painter,Geek,Pastor,Fatalist,Builder}[role%8];
 face(Face(r,p,roll+.145*wave(.5,phase),turn+.13*wave(.25,phase),.098*wave(.5,phase),.92,.76*wave(.55,phase),.45*wave(.51),1,0,size));
}
void stampede(){
 concertColors(3);cam.fog={.078,.023,.093};cam.haze=.022;
 if(t<108.45){
  float f=ramp(106.64,108.45);
  stageCam(0,-.37+.57*f,-1.4+f,5.51+1.83*f,33,-.07+.18*f,2.19);
  stadium(true,2,0,0);
 }else if(t<112.41){
  float f=ramp(108.45,112.41);
  orbit(V(0,2.78,.76),.36-.67*f,.26-1.77*f,6.67+5.01*f,37,.085-.22*f);
  if(t>110.47)tabloid(110.47,"AI CAN'T ROCK!");
  turntable(true,false);toronto(-11);
  performers(0,-1,-1);
  for(int j=0;j<33;j++){
   float f=fract((t-108.92)*(.29+.32*rand1(j))-rand1(j+111));
   V p(32*rand1(j+84)-16+(f-.5)*4,19-26*f,-4-rand1(73+j)*14);
   if(p.y<-.9)continue;
   push();move(p);rz(2.5*f+j*4);ry(sinf(j+f*3));scale(.68+rand1(j*49)*.73);
   skit(8,f);pop();
   rod(p+V(-.17,1,0),p+V(-.78,5,0),.041,emit(colorB));
  }
  spotlights(-4,.65);
 }else if(t<116.07){
  float f=ramp(112.41,116.07);
  float z=12.95-8.23*f;
  camera({.56f*beat(.125),3.12f+.54f*beat(.25),z},{0,2.73,-5},45,-.57f+.82f*f);
  toronto();cam.dof=.42;
  for(int j=0;j<5;j++)for(int i=0;i<9;i++){
   float a=i*TAU/9+1.69*f+j*.41,r=5.02+.27*beat(.5,i-j);
   criticHead(V(sinf(a)*r,2.84+cosf(a)*r,6.2-j*4.1+1.3*f),j*9+i,i*2.4+j,.96,.22*sinf(a),-.3*sinf(a));
  }
  for(int j:{-1,1})for(int k=0;k<3;k++)beam({j*6.f,k*3.f,-11},{-j*.21f,beat(.125,k)*.43f,1},.06,k%2?colorB:colorA,.25);
  push();move(0,-.12,-4.12);scale(1.31);band(0,0);pop();
 }else if(t<117.72){
  float f=ramp(116.07,117.72);
  orbit({0,2.43,0},-.29+.32*f,.51-f,10.8-2.67*f,33,.067);
  turntable(true,false);toronto(-17);
  band(0,5);
  for(int i:{-1,1}){
   float x=i*2.96,y=2.85+.17*beat(.5,i);
   Satire::jacket(x,Satire::Weather,.82);
   rod(V(x,.11,0),V(x,1.32,0),.39,Satire::graphite);
   for(float y:{.31f,.42f,.53f})flat(V(x,y,0),.441,.056,silver);
   cone(V(x,.16,0),V(x,.64,0),.862,.48,Satire::tomato);
   flat(V(x,.191,0),.831,.085,Satire::gilt);
   for(int j:{-1,1})ball(V(x+j*.553,.18,.32),.18,piano);
   Satire::face(Satire::Face(Satire::Weather,{x,y,0},beat(.5,i)*.1,-.17*i,0,.07,-i*.64,0,.55,0,.86));
   box({x,y+.941f,.42},{1.318,.688,.38},cream,.14);
   box({x,y+.941f,.614},{.136,.452,.047},teal);
   box({x,y+.941f,.614},{.452,.136,.047},teal);
   for(int j:{-1,1}){
    V a(x+j*1.03,1.68+beat(.5,j+i)*.25,.63);
    Satire::sleeve(Satire::Weather,V(x+j*.64,1.82,0),V(x+1.1*j,1.19,.44),a);
    Satire::glove(a,-j,true,-j*.45,.76);
   }
  }
  spotlights();
 }else{
  float f=ramp(117.72,120.08);
  concertColors(1);
  orbit({0,2.62,.41},.59-.89*f,-.92+f*.41,7.3-f*2.63,37,-.106+.14*f);
  toronto(-13);turntable(true,false);
  band(1,1);
  spotlights(-4,1.44);
  for(int j:{-1,1})sparks({j*2.41f,0,-1},.96,j);
 }
}
void challenge(){
 concertColors(3);
 float f=ramp(120.08,129.71);
 auto pose=Basi::gesture(1,f);
 V eye=pose.pos+pose.dir*.65;
 if(t<122.18){
  float g=ramp(120.08,122.18);
  camera(eye+pose.dir*(7.7+5.2*g)+V(-3.7+g*3.7,1.68,1.57),eye,35,.112-.193*g);
 }else if(t<124.89){
  float g=ramp(122.18,124.89);
  camera({8.46f-12.31f*g,1.84f+1.12f*g,12.75f+g*1.6f},mix(V(0,2.24,0),eye,.42),43,-.094+.208*g);
 }else if(t<126.93){
  float g=ramp(124.89,126.93);
  orbit({0,2.74,.5},.45-.81*g,-1.11,6.4-1.95*g,33,.096-.193*g);
 }else if(t<128.89){
  float g=ramp(126.93,128.89);
  camera(mix(V(-11,3.32,12.3),V(-3,5.2,17.5),g),mix(V(0,2.5,0),eye,.43),42,-.118+.12*g);
 }else{
  camera(eye+V(.04,-.6,10.3-1.8*ramp(128.89,129.71)),eye,37,.034);
 }
 cam.haze=.018;cam.dof=.71;
 toronto(-14);turntable(true,false);
 push();move(0,0,.6);band(1,t<124.89?1:2);pop();
 basilisk(1,f);
 spotlights(-3.57,1.21);
 if(t>123.28){
  pyros(123.33);
  for(int j:{-1,1})sparks({4.36f*j,0,.43f},.83+.33*snare,j,.95);
 }
}
void flight(){
 float f=ramp(129.71,137.46);
 auto pose=Basi::gesture(0,f);
 V watch=pose.pos+pose.dir*.58f;
 concertColors(4);cam.haze=.009;cam.dof=.7;
 if(f<.494){
  V pos=mix(V(-17,3.86,8),V(3.21,9.32,19),f*2);
  camera(pos,mix(watch,V(0,4.33,0),.32),38,-.18+.54*f);
 }else{
  camera({-.45f*pose.pos.x,6.05f+1.2f*beat(.0625),24},watch,40.4,.174-.26*f);
 }
 cam.flash=.41*punch(129.71,7.1);
 toronto(-14);basilisk(0,f);
 turntable(true,true);performers(0,2,0);
 spotlights(-5,.95);
 pyros(130.71);confetti(207);
}
void instrumental(){
 concertColors(t<141.34?1:0);
 if(t<139.41){
  float f=ramp(137.46,139.41);
  stageCam(1,-.55+.87*f,.77-1.46*f,6.5-1.3*f,36,.063-.136*f,2.03);
 }else if(t<141.34){
  float f=ramp(139.41,141.34);
  stageCam(0,.56-.84*f,-.96+f*1.46,5.91+.5*beat(.5),37,-.174+.24*f,2.03);
 }else if(t<143.26){
  float f=ramp(141.34,143.26);
  stageCam(2,.55-1.11*f,1.93-1.85*f,6.92-2.07*f,39,.084-.144*f,1.99);
 }else{
  float f=ramp(143.26,145.08);
  stageCam(3,-.38+.39*f,2.41+9.71*f,12.13+5.1*f,44,-.212+.272*f,4.32);
 }
 stadium(true,2,2,2,0,t>142?.86:0);
 basilisk(2,ramp(137.46,145.08));
 confetti(247);
}
void college(){
 float u=ramp(145.08,152.78);
 concertColors(1);cam.haze=.015;
 V c=Campus::clockFace();
 if(t<146.72){
  float f=ramp(145.08,146.72);
  camera({-13.2f+11.6f*f,16.f-9.9f*f,26.4f-4.6f*f},{0,6.82f-1.82f*f,2.36},39,-.06+.088*f);
  cam.dof=.32;
 }else if(t<148.78){
  float f=ramp(146.72,148.78);
  camera({-1+f*5.47f,3.23f-f*1.26f,15.73f-f*3.1f},{.33f+1.59f*f,2.11f-.54f*f,6.43},33.5,.064-.11*f);
 }else if(t<149.92){
  float f=ease(148.54,150.16);
  camera(V(5.33-6.58*f,3.73+5.26*f,20.53-7.84*f),mix(V(0,3.42,6.1),c,f),37,.094-.12*f);
 }else if(t<151.32){
  float f=ramp(149.92,151.32);
  camera(c+V(-1.67+2.3*f,.68-.66*f,7.45-1.63*f),c,35,.046-.064*f);
 }else{
  float f=ease(151.37,152.52),g=ease(152.52,154.24);
  camera(V(3.74-2.94*f+.93*g,2.31-.87*f+.68*g,14.68-.31*f-.85*g),
         V(2.89-1.56*f+.74*g,1.523+.062*f+.156*g,6.98),33.4-.81*g,.061-.086*f+.068*g);
  cam.dof=1.26;
 }
 cam.flash=.12*punch(150.91,12)+.137*punch(151.92,17);
 campus();toronto(-17);
 box({0,-.16,0},{55,.32,46},iron);
 for(int k:{-1,1}){
  for(int j=0;j<3;j++)emitter(V(k*(8+j*1.59),0,3.33),V(.42*beat(.125,j),1,.065),j%2?colorA:colorB,.59);
 }
 if(t<151.32){
  push();move(-1.8,0,6.21);ry(.19);band(0,5);pop();
  push();move(1.86,0,6.68);Satire::pup(min(.772f,u));pop();
 }else swapDogs();
}
void toast2(){
 concertColors(2);
 if(t<161.91){
  float f=ramp(158.68,161.91);
  stageCam(0,-.51+.95*f,-1.06+1.73*f,7.7-f*3.86,34,.132-.255*f,2.27+.41*f);
  stadium(false,0,1,0,0,1.12,1.3);
  confetti(213);
 }else if(t<163.39){
  float f=ramp(161.91,163.39);
  stageCam(2,-.73+.98*f,1.39-.78*f,6.74-1.34*f,35,-.157+.24*f,2.23);
  stadium(false,2,2,2,0,.7);
 }else{
  float f=ramp(163.39,165.94);
  orbit({0,1.4,0},-.37+1.11*f,8.69+4.64*f,9.16-5.46*f,42,-.27+.71*f);
  stadium(false,2,2,2,0,1.);
  confetti(339);
 }
}
}
void encore(){
 using namespace House;
 if(t<120.08)stampede();
 else if(t<129.71)challenge();
 else if(t<137.46)flight();
 else if(t<145.08)instrumental();
 else if(t<154.24)college();
 else if(t<156.23)panicClock();
 else if(t<157.42)grandstand();
 else if(t<165.94)toast2();
 else closeShow();
}
