#pragma once
namespace House {
const unsigned prideColors[]={0xff2144,0xff7022,0xffdb3a,0x15cc80,0x00aeff,0x873fd5,0xfa4fd2};
void riotPup(float contact){
 // A clockwork bulldog on roller skates. The ear springs recoil against the hit.
 M cobalt(0x005ec1,.28,.24),navy(0x121b49,.37,.35),tmuGold(0xffcd16,.24,.285),
   fur(0xe0e7fb,.202,.28),mint(0x00d5c5,.18,.26),plum(0x6a327d,.21,.35);
 float coast=ease(contact-.04,contact+.5),dt=max(0.f,t-contact);
 float rebound=sinf(dt*23)*expf(-5*dt),speed=1-coast;
 float jerk=sin(PI*ease(contact-.03,contact+.2));
 float sway=.058*beat(.5);
 push();ry(-.97*speed-.07+.055*beat(.5));
 // Two-tone wheels, axles, shock absorbers and tiny skates.
 for(int i:{-1,1})for(int j:{-1,1}){
  V p(i*.392,.17,j*.476);
  M paint=j==1?cobalt:navy;
  push();move(p);ry(-.17*i);
  box({0,.092,0},{.34,.118,.54},gold,.05);
  box({0,.192,.005},{.378,.208,.525},paint,.076);
  for(int l:{-1,1})for(int m:{-1,1}){
   V c(l*.167,-.045,m*.141);
   rod(c-V(.048,0,0),c+V(.048,0,0),.126,piano);
   rod(c+V(l*.048,0,0),c+V(l*.055,0,0),.081,mint);
   ball(c+V(l*.055,0,0),.044,silver);
  }
  for(int k=-1;k<=1;k++)ball(V(.107*k,.206,.194),V(.093,.119,.113),cream);
  pop();
  V pivot=V(.368*i,.878+.054*beat()+rebound*.12,j*.463);
  V knee=mix(pivot,p,.5)+V(i*.109,.047,-.127+.123*beat(1,j*i));
  ball(pivot,.193,cobalt);
  cone(pivot,knee,.152,.125,tmuGold);ball(knee,.142,silver);
  rod(knee,p+V(0,.13,0),.082,navy);
 }
 push();move(0,.98+.043*beat()+rebound*.109,0);rz(.28*rebound-.11*speed+sway);
 ball({},{.573,.512,.866},cobalt);
 ball({0,.054,.318},{.55,.472,.599},navy);
 for(int i=0;i<7;i++){
  push();move(0,.275,-.693+.13*i);rx(PI/2);
  ring({},.47,.077,M(prideColors[i],.15,.27,.11));pop();
 }
 V wag(0,.06,-.72);
 for(int i=0;i<7;i++){
  V q=wag+V(-.11*sin(.45*i+1.1)+.044*beat(.88),.165,.064*sin(i*.95)-.057);
  tube(wag,q,.132-i*.006,M(prideColors[i],.33,.28));wag=q;
 }
 // Heavy yellow-and-blue nameplate, clear of the muzzle.
 rod({0,.04,.37},{0,.33,.37},.47,tmuGold);
 for(int j:{-1,1})rod(V(.42*j,.051,.66),V(.37*j,-.18,.984),.048,gold);
 push();move(0,-.131,1.041);rz(-.07*beat(.5));
 box({},{1.04,.493,.106},gold,.052);
 box({0,0,.059},{.986,.438,.036},cobalt,.018);
 label("TMU",{0,.003,.083},.88,.295,emit(0xfff7dc,.6),6);
 pop();
 // Protest pennant flips into reading position as the brakes lock.
 float flag=popin(contact+.17,contact+.56);
 if(flag>.04){
  push();move(.46,.013,-.02);rz(-.72+.07*flag+.024*beat());
  rod({},{0,2.32f*flag,0},.033,brass);
  move(0,2.34*flag,0);rz(.53);scale(flag*1.07);
  box({},{1.257,.921,.117},plum,.047);
  box({0,0,.066},{1.174,.841,.034},cream,.016);
  label("CANCEL",{0,.16,.09},1.04,.221,red,6);
  label("FETCH",{0,-.145,.09},1,.223,navy,6);
  pop();
 }
 push();move(0,1.031+.063*beat(.5),.485);rz(.096-.35*rebound+.087*beat(.5,.17));ry(.064*beat(.5)+coast*.05);rx(-.098*jerk+.039*beat(.25));
 ball({},{.834,.677,.687},fur);
 ball({-.27,.028,.205},{.523,.541,.53},plum);
 for(int i:{-1,1}){
  push();move(.646*i,.246,.056);rz(-i*(.43+.48*rebound+.14*beat(.5,i)));
  ball({0,.09,0},{.282,.373,.182},navy);
  ball({0,.219,.055},{.244,.393,.136},cobalt);
  ball({0,.237,.134},{.181,.267,.092},M(0xf076bc,.07,.43));
  if(i>0)for(int j=0;j<3;j++)ring(V(.18+j*.014,.25-j*.112,.127),.063,.025,gold);
  pop();
  // Independently wandering pupils under round tortoiseshell frames.
  push();move(.335*i,.109+i*.039,.548);
  ball({},{.332,.317,.213},navy);
  ball({0,.007,.045},{.302,.284,.229},cream);
  ring({0,.009,.223},.312,.036,gold);
  V p(.09+.047*beat(.5,i),.091*i+.031*beat(.5),.255);
  ball(p,V(.142,.141,.072),piano);
  ball(p+V(-.046,.049,.052),.044,ivory);
  ball(p+V(.044,-.043,.06),.022,cream);
  slat(V(.025*i,.372,-.018),V(.283,.058,.081),i*.34-.21,navy);
  pop();
  ball(V(.523*i,-.134,.52),V(.141,.082,.06),M(0xfd6ea6));
 }
 // Jagged rainbow mohawk, undercut and purple eyebrow.
 for(int k=0;k<7;k++){
  float x=(k-3)*.13, y=.56-.36*x*x;
  float h=.243+.143*cos(x*6.1)+.053*beat(.5,k);
  V start(x,y,.09),end(x+.244+h*.5,y+h,.262);
  M rubber(prideColors[k],.26,.24,.15);
  cone(start,end,.136,.035,rubber);ball(start,.134,rubber);ball(end,.041,rubber);
 }
 ball({0,-.374,.613},{.406,.235,.185},navy);
 ball({0,-.368,.677},{.356,.214,.193},M(0x5b102c));
 push();move(.106,-.463,.862);rz(.34+.23*beat(.5));
 ball({0,-.076,0},{.142,.211,.06},M(0xff4294));
 tube({0,-.133,.06},{0,.05,.06},.012,wine);pop();
 box({-.143,-.331,.872},{.163,.138,.062},cream,.028);
 for(int i:{-1,1}){
  ball(V(i*.15,-.178,.714),{.249,.164,.147},cream);
  for(int j=-1;j<=1;j++)ball(V(i*(.208+.058*j),-.184+.041*(j==0),.861-.02*j),.018,brass);
 }
 ball({0,-.056,.838},{.178,.103,.122},navy);ball({-.064,-.024,.934},.029,cream);
 ring({0,-.147,.971},.097,.025,gold);
 pop();pop();pop();
}
void swapDogs(){
 // Hit the hard consonant in "up" at 151.92.
 constexpr float hit=151.92f;
 float d=t-hit;
 float run=ramp(hit-.55,hit),drive=out(hit,hit+.53);
 float contactX=1.865;
 float x=contactX+1.89*(1-drive)+3.58*(1-run)-.221*sinf(16*max(0.f,d))*punch(hit,5.3);
 float dy=.374*sin(PI*smooth(-.248,.149,d))+.128*sin(PI*smooth(.19,.434,d));
 float oldX=contactX-2.51*drive;
 float pu=.745+.114*smooth(-.26,.007,d)+.079*smooth(.015,.433,d);
 push();move(oldX,.323*sin(PI*smooth(0,.41,d)),6.68-.108*drive);
 ry(.23*(1-drive));Satire::pup(pu);pop();
 push();move(x,dy,6.813);riotPup(hit);pop();
 if(d>0&&d<.51){
  for(int k=0;k<26;k++){
   float a=k*2.399,r=sqrtf(d)*(.92+rand1(573+k)*3.83);
   V p=V(2.66,1.52,7.382)+V(cos(a)*r,sin(a)*r-d*d*4.9,rand1(k)*.364);
   float size=.071*(1-d/.51)*(1+rand1(k+54));
   slat(p,V(size,3*size,size),a+1.57,ivory);
  }
 }
}
}
