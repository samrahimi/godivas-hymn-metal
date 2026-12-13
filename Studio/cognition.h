#pragma once
namespace House {
namespace Chip {
const M board(0x052638,.18,.51),resin(0x0b3c43,.2,.32),solder(0x98a5b0,.82,.28),
 conductor(0xc08636,.82,.23),diffuse(0x172335,.41,.41),led(0xff9e26,.12,.28,2.4);
void wire(V p,V q,float r,M m){rod(p,q,r,m);ball(q,r,m);}
void traces(){
 box({0,0,-.18},{120,120,.37},board,.1);
 for(int side=0;side<4;side++){
  push();rz(side*TAU/4);
  for(int j=0;j<16;j++){
   float x=(j-7.5)*.25,at=4.13+.515*(7.5-fabsf(j-7.5f));
   int k=side*16+j;
   V source(x,2.45,.039),bend(x,at-1.25,.039),terminal(x*1.91,at+.59,.039);
   V via(terminal.x,terminal.y+1.55+rand1(k)*3.2,.039);
   M track(0x407276,.7,.35);
   wire(source,bend,.032,track);wire(bend,terminal,.032,track);wire(terminal,via,.032,track);
   disk(via,.122,.047,gold);disk(via+V(0,0,.026),.065,.026,iron);
   float phase=fract(.72*t+rand1(561+k));float d=phase*3;
   V v=d<1?mix(via,terminal,d):d<2?mix(terminal,bend,d-1):mix(bend,source,d-2);
   if(k%3!=0){
    M hue=k%4==2?glow:ice;
    ball(v,.047,hue);rod(v,v+V(0,.166,0),.024,hue);
   }
   box({x,2.518,.063},{.174,.58,.09},solder,.039);
   box({x,2.256,.328},{.147,.289,.375},gold,.055);
   box({x,2.504,.156},{.141,.425,.126},gold,.044);
   box({x,2.13,.426},{.146,.358,.172},gold,.048);
  }
  for(int j=-4;j<=4;j++){
   push();move(3.22*(j<0?-1:1)+j*.451,2.53+.33*(j%2),0);
   disk({0,0,.31},.274,.612,gun);
   disk({0,0,.44},.282,.334,resin);
   disk({0,0,.631},.264,.062,silver);
   ring({0,0,.645},.244,.025,gun);
   for(int h:{-1,1})slat({0,0,.67},{.358,.013,.016},.785*h,iron);
   pop();
  }
  for(int i=0;i<11;i++){
   float x=4.471+i*.253,y=3.86-i*.23;
   wire(V(x,y,.018),V(x,11.442-i*.23,.018),.029,resin);
   wire(V(x,11.442-i*.23,.018),V(x+5.1,16.542-i*.23,.018),.029,resin);
   disk(V(x,y,.036),.092,.041,brass);
  }
  for(int j=0;j<40;j++){
   push();move((rand1(725+j+60*side)-.5)*24,5.28+rand1(659+j*13+side)*7,.05);
   if(j%2)rz(.5*PI);
   box({0,0,.109},{.458,.284,.23},j%3?gun:brass,.047);
   for(int k:{-1,1}) box({k*.224f,0,.116},{.102,.284,.238},silver,.039);
   pop();
  }
  for(int j=0;j<5;j++){
   push();move(j*1.65-3.3,10.38,.16);
   box({},{1.327,1.21,.265},piano,.083);
   for(int i=0;i<8;i++)for(int s:{-1,1})box(V((i-3.5)*.151,.72*s,0),V(.083,.323,.16),brass,.026);
   pop();
  }
  pop();
 }
}
void brightIdea(float power){
 push();move(0,1.99,.66);
 rod({},{0,.481,0},.234,brass);
 for(int i=0;i<4;i++)rod(V(0,.157+i*.101,0),V(0,.214+i*.101,0),.274,silver);
 M bulb(0xffbd36,.21,.23,power*3.14);
 cone({0,.487,0},{0,1.021,0},.251,.55,bulb);
 ball({0,1.29,0},.604,bulb);
 for(int i:{-1,1}){
  rod(V(.109*i,.52,.271),V(.201*i,1.18,.618),.029,wine);
  rod(V(.209*i,1.18,.619),V(0,1.06,.611),.027,wine);
 }
 ball({-.22,1.53,.456},{.128,.17,.099},ivory);
 for(int i=-4;i<=4;i++){
  push();move(0,1.298,0);rz(.52*i);
  float r=.806+.068*cos(t*10+i*.57);
  rod(V(0,r,0),V(0,r+.29*power+.002,0),.035,emit(0xffc353,power*4));
  pop();
 }
 pop();
}
void kernelFace(){
 float boot=ease(43.95,44.69),think=ease(44.81,45.21),aha=out(45.52,45.71);
 float act=popin(45.25,45.8);
 box({0,0,.443},{4.09,4.09,.712},iron,.196);
 box({0,0,.799},{3.949,3.949,.142},gold,.067);
 box({0,0,.867},{3.813,3.813,.185},diffuse,.087);
 box({0,.12,.942},{3.38,2.93,.155},gun,.074);
 box({0,.12,1.031},{3.224,2.793,.158},M(0x05101b,.41,.15),.078);
 for(int i:{-1,1})for(int j:{-1,1}){
  disk(V(1.752*i,j*1.745,.961),.091,.041,gold);
  slat(V(1.752*i,j*1.745,.984),V(.094,.023,.013),.721,iron);
 }
 for(int j=0;j<18;j++){
  M light=j<18*boot?ice:resin;
  box(V((j-8.5)*.147,1.753,.969),V(.106,.074,.023),light,.01);
 }
 label("Si  /  001",{0,-1.569,.979},1.46,.23,cream,2);
 for(int i:{-1,1}){
  push();move(i*.685,.46,1.126);
  float f=.055+.945*boot*(1-.933*Satire::hop((t-45.415)/.171));
  scale(1,f,1);
  disk({},.426,.088,emit(0x2dfbfa,boot*.93));
  V iris(.15*beat(.56)*(1-think)+.128*aha,.141*think-.107*aha,.064);
  disk(iris,.261,.055,piano);disk(iris+V(-.077,.113,.04),.07,.012,ivory);
  pop();
  slat(V(i*.706,1.063+i*.079*think,1.134),V(.58,.077,.044),.41*think-.48*aha,ice);
 }
 if(aha<.067){
  for(int i=-1;i<=1;i++)ball(V(.22*i,-.526,1.131),.069,(t-44.56f)>.22f*i?ice:blue);
 }else for(int i=-11;i<=11;i++){
  float x=i*.064;
  box(V(x,-.678+x*x*.66*aha,1.134),V(.063,.125,.05),ice,.009);
 }
 if(act>.02){push();move(0,1.96,0);scale(act);move(0,-1.96,0);brightIdea(aha);pop();}
}
void thought(){
 float g=ramp(43.82,47.718),idea=ease(44.97,45.96),f=ease(45.79,46.77);
 concertColors(3);cam.exposure=.71;cam.haze=.027;cam.dof=1.84;
 V focus(.984*f,.03+.77*idea,1);
 camera(mix(V(-7.53,-3.27,8.759),V(1.91,-1.21,11.55),out(43.82,46.86)),focus,37+.67*thud(),-.16+.193*g);
 cam.flash=.109*punch(45.54,9.);
 traces();kernelFace();
 // The very first idea in silicon.
 for(int i=0;i<3;i++){
  float a=45.93+.095*i;
  float r=popin(a,a+.16);
  if(r>.01)ball(V(1.75+i*.418,.676+.237*i,1.79),r*(.115f+.039*i),emit(0xffedcc,.694));
 }
 float u=popin(46.201,46.71);
 if(u>.01){
  push();move(3.707,2.32,1.49);scale(u);rz(-.09+.051*beat(.5));
  for(int j=0;j<12;j++){
   float a=j*TAU/12;
   ball(V(cos(a)*1.03,.964*sin(a),0),.461,cream);
  }
  disk({},1.18,.72,cream);
  disk({0,0,.387},1.161,.111,blue);
  push();move(-.077,-.956,.604);scale(.935);rz(-.083);stein();pop();pop();
 }
}
}
}
