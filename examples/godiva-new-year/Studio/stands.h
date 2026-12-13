#pragma once
namespace House {
void panicClock(){
 concertColors(0);cam.haze=.033;cam.dof=1.16;
 float f=ramp(154.24,156.23),e=out(154.24,156.17);
 orbit({0,2.51,.6},-.331+.488*e,1.36-1.89*f,10.1-2.83*e,36.5,-.133+.189*e);
 int tick=t<154.81?3:t<155.28?2:t<155.782?1:0;
 float shock=punch(154.81,12)+punch(155.28,12)+punch(155.782,12);
 cam.flash=.19*shock;
 theater(0);turntable(false,false);
 for(int j:{-1,1}){
  push();move(j*3.31,0,-1.19);
  wheel(2.21,21,.51,brass,1.24*t*j);
  rod({0,0,0},{0,2.89,0},.235,iron);
  rod({0,2.276,0},{0,2.408,0},.485,gun);
  ball({0,2.54,0},{.399,.54,.399},M(0xff140d,.23,.17,2.49+2.45*beat(1)));
  emitter({0,2.66,.39},V(-j*.9,1,.02),0xff3522,.8);
  sparks(V(0,0,.44),.31+.67*shock,32*j,.68);
  pop();
 }
 push();move(.111*beat(1.75),.209*shock,0);
 Satire::jacket(0,Satire::Fatalist);
 Satire::face(Satire::Face(Satire::Fatalist,V(0,3.06,0),.144*beat(1),.19*beat(.75),.075*beat(.5),1,.76*beat(1),-.12,1,0,1));
 for(int i:{-1,1}){
  V hand(i*(1.57+.173*beat(2,i)),3.33+.283*beat(1.5,i)+.38*shock,.72);
  Satire::sleeve(Satire::Fatalist,V(.79*i,1.99,0),V(1.62*i,2.08,.24),hand);
  Satire::glove(hand,-i,true,-.23*i+.35*beat(1,i),.98);
 }
 pop();
 push();move(0,1.22,.946);
 box({},{4.06,1.589,.596},wine,.2);
 box({0,0,.209},{3.99,1.482,.304},gold,.15);
 box({0,0,.297},{3.84,1.34,.211},piano,.103);
 label("END  OF  2026",{0,.421,.412},2.54,.22,ivory,6);
 label(string("00:0")+char('0'+tick),{0,-.181,.413},2.74,.627,emit(0xff2b1c,1.81+shock),2);
 for(int i:{-1,1})for(int j=-1;j<2;j++)disk(V(1.635*i,.288*j,.406),.065,.061,tick<=j+1?ruby:brass);
 pop();
}
namespace Bleachers {
const M purple(0x4c2390,.16,.39),varsity(0x142966,.21,.397),scarlet(0xb11b40,.18,.41),leather(0xffe5b1,.15,.35),safety(0xffac03,.35,.22),
 scarletCup(0xf90c1b,.21,.252,.147),lid(0xfff8e8,.12,.248,.223),iceBlue(0x16b4f1,.24,.23);
void cup(float spill,int id){
 cone({0,-.323,0},{0,.502,0},.255,.372,scarletCup);
 rod({0,-.36,0},{0,-.29,0},.262,scarletCup);
 for(int k=0;k<4;k++)flat(V(0,.212+.051*k,0),.333+.007*k,.016,scarletCup);
 flat({0,.512,0},.369,.031,lid);
 rod({0,.454,0},{0,.516,0},.35,lid);
 rod({0,.496,0},{0,.521,0},.337,M(0xffbd50));
 ball({0,.497,0},{.289,.08,.29},cream);
 for(int k=0;k<6;k++){
  float a=k*2.399+id;
  float dx=cosf(a),dz=sinf(a);
  ball(V(dx*.26,.54+.023*beat(1,a),dz*.26),.055+.04*rand1(id*13+k),lid);
  float s=spill-.11*rand1(87*k+id);
  if(s<=0||s>=.6)continue;
  float x=.163+s*(.72+rand1(id+k));
  float y=.52+s*(3.41+rand1(73*k+id)*2.66)-s*s*10.13;
  ball(V(dx*x,y,dz*x),V(.044,.076,.044)*(1.126-s),k%2?lid:glow);
 }
}
void helmet(int id,M shell,M coat){
 bool knit=(id%5==0||id%5==2);
 if(knit){
  ball({0,.483,0},{.839,.566,.672},coat);
  ball({0,1.07,0},.216,shell);
  box({0,.608,0},{1.762,.329,1.39},coat,.154);
  box({0,.691,0},{1.779,.055,1.399},leather,.026);
  box({0,.598,0},{1.779,.078,1.4},shell,.035);
  box({0,.639,.686},{.468,.378,.099},varsity,.049);
  varsityT({0,.636,.743},.334);
 }else{
  ball({0,.405,-.021},{.809,.55,.717},shell);
  ball({0,.481,-.011},{.131,.527,.744},shell);
  ball({0,.474,.129},{.95,.089,.913},shell);
  for(int s:{-1,1})ball(V(.447*s,.407,0),V(.078,.481,.669),shell);
  box({0,.698,.662},{.55,.422,.144},varsity,.072);
  varsityT({0,.696,.742},.376);
 }
}
void fan(int id,float delay,bool encore){
 M coats[]={purple,varsity,scarlet,purple,varsity,teal};
 M shells[]={safety,cream,safety,leather,safety,cream};
 M lamps[]={ice,glow,emit(0x7effac,1.66),emit(0xff6bb3,1.73)};
 M coat=coats[id%6],shell=shells[(id/3)%6],light=lamps[id%4];
 float phase=rand1(17*id)*TAU;
 float s=t-(encore?204.772:156.414)-delay;
 float raise=smooth(0,.441,s),jump=smooth(.12,.39,s)-smooth(.39,.748,s),whoop=beat(.5,phase);
 float hop=.27*jump+.047*whoop;
 push();move(0,hop,0);rz(.047*whoop-.026*jump);
 // Two tone varsity jacket, ribbed waist, dropped shoulders and SKULE applique.
 box({0,.179,0},{1.185,.247,.799},iron,.123);
 for(int k:{-1,1}){
  V hip(.371*k,.15,0),knee(.414*k,-.186-hop,.115+.24*hop);
  rod(hip,knee,.217,varsity);
  cone(mix(hip,knee,.541),knee,.227,.192,gun);
  ball(knee,.211,shell);
  rod(knee,knee-V(0,.56,.09),.164,iron);
  disk(knee+V(0,0,.167),.104,.109,gold);
 }
 box({0,.97,0},{1.594,1.55,1.015},coat,.293);
 for(int i=0;i<3;i++)box(V(0,.244+i*.068,0),V(1.474,.076,.969),i%2?leather:safety,.037);
 for(int i:{-1,1}){
  slat(V(i*.255,1.615,.456),V(.136,.683,.165),.961*i,leather,.061);
  slat(V(i*.545,.592,.486),V(.343,.067,.077),.718*i,safety);
 }
 for(int k=0;k<2;k++)disk(V(0,.526+.164*k,.507),.044,.051,gold);
 skule({0,1.111,.518},1.372);
 rod({0,1.65,0},{0,2.18,0},.37,brass);
 // Lacquered housings and independently animated LED expressions.
 push();move(0,2.404+.065*beat(1,phase),0);rz(.112*whoop);rx(-.067*raise+.057*beat(1,phase));
 box({},{1.736,1.343,1.297},shell,.298);
 box({0,-.035,.456},{1.634,1.141,.51},gold,.234);
 box({0,-.04,.487},{1.587,1.092,.498},M(0x071222,.41,.181),.228);
 for(int i:{-1,1}){
  rod(V(i*.812,0,0),V(i*.958,0,0),.29,iron);
  rod(V(i*.91,0,0),V(i*.99,0,0),.232,gold);
  if(id%3==1||id%5==3){
   for(int j:{-1,1})slat(V(i*.351+.077*j,.115,.745),V(.093,.236,.044),.751*j,light,.022);
  }else{
   box(V(i*.348,.104,.744),V(.151,.289+.066*whoop,.042),light,.021);
  }
  for(int k=0;k<3;k++)slat(V(i*(.433+k*.063),-.128,.731),V(.031,.079,.037),-.31,glow);
 }
 for(int k=-7;k<=7;k++){
  float x=k/7.f,open=(.05+.136*(1-x*x)*(.21+.69*raise+.12*whoop));
  box(V(x*.335,-.236+.159*x*x-.3*open,.747),V(.046,open,.043),light,.011);
 }
 helmet(id,shell,coat);pop();
 for(int j:{-1,1}){
  bool toast=j>0;
  V root(j*.746,1.453,.044);
  float up=toast?raise:.39+.39*raise+.21*beat(1,.2*id);
  V hand=toast?V(1.098+.205*up+.088*whoop,1.56+1.837*up+.082*whoop,.986-.33*up):V(-.956-.136*up,1.337+1.36*up,.975);
  V elbow=toast?V(1.317+.096*up,1.013+1.446*up,.37):V(-1.25,.887+.811*up,.372);
  M sleeve=id%3?leather:coat;
  ball(root,.268,sleeve);cone(root,elbow,.269,.224,sleeve);
  for(int k=0;k<3;k++)rod(mix(root,elbow,.209+.079*k),mix(root,elbow,.268+.079*k),.269,k%2?safety:coat);
  ball(elbow,.217,iron);cone(elbow,hand,.189,.158,sleeve);
  rod(mix(elbow,hand,.742),mix(elbow,hand,.88),.194,coat);
  rod(mix(elbow,hand,.873),hand,.177,gold);
  push();move(hand);rz(.128*whoop-.063*jump);
  if(toast){
   move(.035,0,.218);cup(s-.36,id);
   for(int k=0;k<3;k++){
    float y=.081-k*.102;
    tube(V(-.273,y,.123),V(-.048,y,.285),.061,cream);
   }
   tube({.249,.089,.072},{.196,-.031,.217},.066,cream);
  }else{
   box({},{.341,.34,.283},iron,.11);
   for(int k=0;k<4;k++){
    float x=(k-1.5)*.092;
    bool horn=id%4&& (k==0||k==3);
    tube(V(x,-.078,.139),V(x*(horn?1.44:1),horn?.464:.082,.114),.051,cream);
   }
   tube({.16,-.128,.115},{.024,-.057,.193},.065,cream);
  }
  pop();
 }
 pop();
}
}
void frontRow(float cue){
 // Look over the fans' shoulders during the final hit.
 for(int i=-3;i<=2;i++){
  if(abs(i+.5)<1)continue;
  push();move((i+.5)*1.566,-.711+.442*cue,7.256);ry(PI+(i+.5)*.16);scale(.629);Bleachers::fan(27+i,.047*rand1(31+i),true);pop();
 }
}
void grandstand(){
 concertColors(1);
 float u=ramp(156.23,157.42),a=ease(156.27,157.38);
 cam.haze=.033;cam.dof=1.46;cam.glow=.076;
 camera(V(-3.38+4.96*u,4.34-2.89*a,11.987-4.64*a),V(.01+.31*u,3.29-.873*a,-1.231+1.842*a),37.77,-.089+.155*a);
  cam.flash=.204*punch(156.23,9)+.074*punch(156.852,11);
 toronto(-11);spotlights(-13,1.21);
 for(int row=0;row<5;row++){
  float y=1.974*row,z=-2.196*row;
  box(V(0,y-2.124,z),V(52,4,2.187),iron);
  for(int k=0;k<3;k++)box(V(0,y-.426-.159*k,z+1.08),V(49,.046,.054),k%2?gold:ice);
  for(int x=-4-row/2;x<=4+row/2;x++){
   int id=24+x+row*13;
   push();move(x*3.266+(row%2)*1.633-.202,y,z);
   ry(-x*.058+.084*beat(.5,id));
   Bleachers::fan(id,.167*rand1(id+113)-.04,false);pop();
  }
 }
 for(int k=0;k<2;k++)rod(V(-15,-.04-.32*k,1.51),V(15,-.04-.32*k,1.51),.094,gold);
 confetti(458,11);
}
}
