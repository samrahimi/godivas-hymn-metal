#pragma once
// The world renderer knows nothing about AppKit, input bindings or frame timing.
namespace Rooftop {
using namespace Showdown;
using namespace House;
void rig(float x,float z,float width){
 push();move(x,0,z);
 for(int s:{-1,1}){
  rod(V(.367*s,-2,0),V(.367*s,width,0),.065,silver);
  for(int i=0;i<width;i+=2)rod(V(.367*s,i,0),V(-.367*s,i+1,0),.046,brass);
 }
 for(int k=0;k<=width;k++){
  rod(V(-.35,k,0),V(.35,k,0),.042,brass);
  if(k%2==1){
   disk(V(0,k,0),.317,.366,gun);disk(V(0,k,.198),.248,.064,emit(k%4==1?colorA:colorB,1.92+.76*beat(.5,k)));
  }
 }
 pop();
}
void city(bool menu){
 push();move(0,menu?0:-1,menu?0:8);
 toronto(menu?1.15:-16.88);pop();
 for(int i:{-1,1}){
  rig(i*14.56,-6.29,11);
  push();move(12.03*i,-.31,-2.65);ry(-i*.4);soundCab(6,3.15);pop();
  for(int j=0;j<3;j++){
   float r=.24*beat(.062,j*2)+j*.12;
   emitter(V(i*(12.4+j*.74),-.03,1.62+j*2.16),V(i*(.58+r),1,.36*beat(.08,j)),j%2?colorA:colorB,.71,.064);
  }
 }
}
void catwalk(const World &g){
 unsigned rim=g.phase==2?0xff5c39:g.phase==1?0xbc5aff:0x1183ce;
 box({0,-.89,3.6},{21.34,1.1,12.1},iron,.29);
 box({0,-.411,3.6},{21.27,.26,11.9},gold,.12);
 box({0,-.19,3.6},{21.2,.38,11.78},M(0x18172d,.32,.395),.155);
 for(int s:{-1,1}){
  for(int i=0;i<4;i++){
   float x=s*(9.91+.143*i);
   box(V(x,0,3.6),V(.065,.039,10.98),i==1?emit(rim,1.9):i==0?gold:gun);
  }
  for(int i=-2;i<17;i++){
   box(V(10.393*s,0,i*.499),V(.143,.023,.321),i%3==0?gold:emit(rim,.84));
  }
  for(float z:{-1.75f,8.91f}){
   for(int i=0;i<2;i++)box(V(0,.008,z+(z>0?1:-1)*.141*i),V(20+.15*i,.021,.053),i?emit(rim,2):gold);
   for(int k=0;k<8;k++)box(V(s*(5.07+.63*k),.009,z+(z>0?1:-1)*.297),V(.419,.027,.102),k%3?brass:ice);
  }
  for(float h:{-.45f,-.75f,-1.19f})box(V(0,h,9.58),V(20,.048,.094),h<-.7?brass:emit(rim,1.53));
 }
 // Fine etched copper traces mark depth without obscuring the attack tells.
 for(int i=-4;i<5;i++)box(V(i*2,.004,3.57),V(.014,.006,10.49),M(0x42405f,.47,.41));
 for(int j=0;j<=5;j++)box(V(0,.004,j*2-1.35),V(19.7,.006,.014),M(0x444063,.41,.39));
 for(int i=0;i<2;i++)flat({0,.004,3.6},3.62+i*.15,.018,M(0x604462,.56,.38));
 push();move(0,.014,3.62);rx(-PI*.5);
 M seal(0x725256,.63,.38);
 for(int i=0;i<48;i++){
  push();rz(TAU*i/48);box({0,3.44,0},V(.049,i%3?.123:.241,.009),seal);pop();
 }
 for(int i:{-1,1})box(V(i*2.77,0,0),V(.47,.06,.009),seal);
 label("SKULE",{0,.074,0},4.41,1.19,seal,3);
 pop();
}
void menu(const World&g){
 concertColors(1);
 float a=smooth(.0,.59,g.selectAge),sway=sin(t*.57);
 camera(V(.71*sway,3.64+.212*cos(t*.54),15.16+.33*sway),V(0,3.46,.04),31.43,-.016);
 cam.haze=.024;cam.dof=1.24;cam.focus=13.76;cam.glow=.082;cam.flare=.07;
 city(true);
 spotlights(-10,.76,5);
 push();move(2.49,-.40,1.01);turntable(true,false);pop();
 unsigned accent=g.stats.color;
 push();move(2.29,0,1.37);
 rod({0,-.57,0},{0,.19,0},2.62,iron);
 for(int i=0;i<5;i++)flat(V(0,.105-i*.121,0),2.64,.047,i%2?gold:emit(accent,1.76));
 flat({0,.194,0},2.53,.043,gold);flat({0,.194,0},2.11,.032,emit(accent,1.5));
 for(int i=0;i<53;i++){
  push();ry(i*TAU/53+.33*t);box({0,.194,2.34},{.112,.018,.176},i%4==0?ivory:brass);pop();
 }
 push();move(0,.209,.18);ry(-.347+.12*beat(.12)+.66*(1-a));scale(1.38-.123*(1-a));
 Fighters::draw(g.hero,g.gear,0,0,.22*thud(),0,0,.23);pop();pop();
 Dragon::draw(V(7.97+.37*sway,5.92+.397*beat(.092),-7.81),V(.85,2.4,8),0,0,.26+.22*beat(.154),0,0,0);
 for(int j=0;j<3;j++){
  fireworks(V(3.3+j*9,10.22+2.1*(j%2),-18),fmod(t+1.38*j,4.14),12+j,j%2?0x1ce3ff:0xff822c,.61);
 }
 sparks({5.68,-.38,.46},.69,11);
 sparks({-.925,-.37,-1.07},.68,28);
}
void pickup(const Pick& f){
 if(f.life<1&&fmod(f.life,.22)<.08)return;
 auto light=emit(f.repair?bonus:sky,1.93);
 push();move(f.p);
 flat({0,.035,0},.67,.05,light);
 flat({0,.026,0},.856,.013,light);
 move(0,.84+.149*beat(.63),0);ry(.47*sin(t*3));rx(-.36);
 disk({},.558,.188,piano);ring({0,0,.07},.523,.062,gold);
 if(f.repair){
  box({0,0,.115},{.633,.22,.114},light,.031);
  box({0,0,.115},{.22,.633,.114},light,.031);
 }else{
  for(int i:{-1,1})slat(V(.061*i,.153*i,.139),V(.185,.422,.099),-.613,light,.031);
  box({0,0,.146},{.456,.13,.143},light);
 }
 pop();
}
void blast(const Hazard&d,V jaw){
 M alarm=emit(hazard,1.65),sear=emit(0xff8138,2.41);
 M dangerInk(0x97152b,.07,.35,.49);
 float f=d.progress();
 float impact=max(0.f,d.age-d.delay);bool active=d.age>=d.delay;
 if(d.kind==0){
  V p=mix(jaw,d.p+V(0,.65,0),smooth(0,.15,d.age));
  flat(d.p+V(0,.041,0),.56,.041,alarm);
  push();move(p);ry(d.age*4);rz(d.age*6);
  ball({},.452,alarm);ball({0,0,.136},.332,sear);
  ring({},.562,.043,ivory);rx(1.57);ring({},.523,.056,alarm);
  pop();
  for(int i=1;i<=6;i++)ball(p-d.v*(i*.031),.29-i*.038,alarm);
  return;
 }
 if(d.kind==1){
  V p=d.p+V(0,.034,0);
  float r=d.radius;
  rod(p,p+V(0,.025,0),r,dangerInk);
  flat(p+V(0,.055,0),r,.062,alarm);flat(p+V(0,.079,0),max(.06f,r*f),.061,ivory);
  if(!active){
   push();move(p);ry(-t*1.8);
   for(int i=0;i<8;i++){ry(PI/4);box(V(0,.058,r-.18),V(.152,.028,.33),sear);}
   pop();
   push();move(p+V(0,.7,0));rx(-.37);label("!",{},.5,1.06,ivory,6);pop();
   if(f>.67)ball(p+V(0,17.1*(1-f),0),.65,alarm);
  }else{
   float h=1+4*sin(PI*sat(impact/.33f));
   cone(p,p+V(0,h,0),r,.16,alarm);cone(p,p+V(0,h*1.33,0),r*.78,.07,sear);
  }
 }else if(d.kind==2){
  V p=d.p+V(0,.04,0);
  box(p,V(2*d.radius,.038,11.09),dangerInk);
  for(int i:{-1,1}){
   box(p+V(d.radius*i,.04,0),V(.085,.052,11.14),alarm);
   box(p+V(d.radius*i*(1-f),.058,0),V(.041,.048,11.03),ivory);
  }
  if(active){
   rod(jaw,p+V(0,.61,-5.42),.185,alarm);
   for(int j=-1;j<=1;j++)rod(p+V(.54*j,.36,-5.57),p+V(.54*j,.36,5.48),j?.15:.26,j?alarm:sear);
  }else for(int k=-4;k<5;k++){
   push();move(p+V(0,.06,k*1.215));
   for(int j:{-1,1}){
    push();move(.264*j,0,.09);ry(-.769*j);box({},{.699,.057,.109},alarm);pop();
   }pop();
  }
 }else{
  V p=d.p+V(0,.043,0);
  for(int j=0;j<3;j++)box(p+V(0,.02,-.177*j),V(20.5,.067,.085),j?sear:alarm);
  for(int k=-16;k<=16;k++){
   float h=.329+f*(.571+.345*beat(1,.64*k));
   V q=p+V(k*.62,0,0);
   cone(q,q+V(0,h,-.26),.333,.035,k%2?alarm:sear);
  }
 }
}
void projectile(const Shot &s,bool fury){
 V p=s.position(s.aim);
 M light=emit(fury?0xffe14b:kit[s.gear].color,2.49);
 V prev=p;
 for(int j=1;j<=(s.salute?2:9);j++){
  V q=s.position(s.aim,.015*j);
  if(s.gear==3&&j<9)q.x+=.214*beat(5,j*2.7);
  rod(prev,q,.012+.008*(9-j),light);prev=q;
 }
 push();move(p);
 ry(.245*beat(.5));
 if(s.salute){
  rz(.23*sin(s.spread*6+s.age*12));scale(.732);Fighters::keg(true);
 }else Fighters::projectile(s.gear,s.age,(fury?1.23f:1.f));
 pop();
}
void battle(const World&g){
 concertColors(g.phase==2?0:1);
 float x=g.player.x,z=g.player.z;
 float bob=g.shake*.146;
 float victory=g.mode==Won?smooth(1.44,3.19,g.finish):0;
 float loss=g.mode==Lost?smooth(.21,1.57,g.finish):0;
 float zoom=max(victory,loss);
 V eye=V(.149*x,14.35,25.64)+V(bob*beat(8),bob*beat(7),.165*sinf(g.elapsed*1.51));
 V focus(.127*x,2.43,1.61+.052*(z-4));
 camera(mix(eye,V(x+.26,3.36,z+7.41),zoom),mix(focus,V(x-1.48,1.34,z+.42),zoom),40.19-5*zoom,.015*bob);
 cam.dof=.26+.71*zoom;cam.haze=.011;cam.glow=.08;cam.exposure=.808;
 cam.flash=.088*g.healFlash+.132*g.shake+.015*g.bossHurt;
 city(false);spotlights(-9.6,.64,5);catwalk(g);
 if(g.mode==Won) {
  if(g.finish>1.6){confetti(294,9,x*.44);pyros(t-fmod(g.finish,2.f));}
 }else if(g.mode==Lost){cam.exposure-=loss*.27;}
 V jaw=Dragon::mouth(g.head,g.body(),g.tell(),g.roar);
 Dragon::draw(g.head,g.body(),g.phase,g.tell(),g.roar,g.bossHurt,smooth(0,.51,g.stun),g.death());
 if(!g.done()){
  for(auto &l:g.loot)pickup(l);
  for(auto &d:g.dangers)blast(d,jaw);
  if(g.wind>0&&(g.pattern==Salvo||g.pattern==Crossfire)){
   V a=g.pattern==Crossfire?V(0,.055,-2.59):V(g.head.x,.055,-2.59);
   V v=norm(g.target-a);
   for(int i=-2-g.phase;i<=2+g.phase;i++){
    float phi=atan2f(v.x,v.z)+i*.325f;
    for(int j=0;j<12;j++){
     V p=a+V(sin(phi),0,cos(phi))*(1.112*j+.6+fract(g.clock*3));
     if(!g.stage.outside(p,.16))rod(p,p+V(sin(phi),0,cos(phi))*.456,.035,emit(hazard,.55+g.tell()*1.33));
    }
   }
  }
  for(auto &s:g.shots)projectile(s,g.fury>0);
  if(g.electric>0){
   V p=g.arcStart;
   for(int k=1;k<=9;k++){
    V n=mix(g.arcStart,g.arcEnd,k/9.f);
    if(k!=9)n+=V(.262*beat(3,k*1.42),.21*beat(2,k),.083);
    rod(p,n,.076,emit(0xe79bff,4));p=n;
   }
  }
 }
 for(auto &p:g.effects.bits){
  float r=p.radius*(1-p.age/p.life);
  rod(p.p,p.p-p.v*.023,r,emit(p.color,2.34));
 }
 push();move(g.player);
 M beacon=emit(g.fury>0?0xffba26:g.stats.color,1.93);
 if(!g.done()){
  flat({0,.067,0},.978,.056,beacon);
  flat({0,.036,0},.90,.022,ivory);
  if(g.immune>0||g.fury>0){
   for(int i=0;i<3;i++)flat(V(0,.11+fract(t*2+.333*i)*1.62,0),.96,.018,beacon);
  }
  if(g.shield>0){
   push();ry(2.67*t);for(int k=0;k<9;k++){
    ry(TAU/9);box({0,.97,1.18},{.59,.096,.085},ice);
    box({0,1.07,1.17},{.34,.082,.07},M(0x2affbc,.3,.12,2.1));
    box({0,.87,1.17},{.34,.082,.07},M(0x2affbc,.3,.12,2.1));
   }pop();
  }
  if(g.dashing())for(int i:{-1,1}){
   V p=V(-g.dashDir.z*.41*i,.6,g.dashDir.x*.41*i);rod(p,p-g.dashDir*2.7,.07,beacon);
  }
 }
 float yaw=g.yaw();
 if(yaw<0)yaw+=TAU;
 ry(mix(yaw,.015f,zoom));scale(.64);rx(.493*loss);
 Fighters::draw(g.hero,g.gear,g.done()?0:g.speed,g.stride,g.done()?0:g.fire,g.done()?0:sat(g.dash*7),g.hurt,victory);
 pop();
}
void draw(const World&g){
 Godiva::begin(fmodf(g.mode==Select?g.menuTime+11:g.audioTime,209.16f));
 if(g.mode==Select)menu(g);else battle(g);
 if(nstack)abort();
}
}
