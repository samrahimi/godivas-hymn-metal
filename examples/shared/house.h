#pragma once
#include "band.h"
namespace House {
using namespace StageKit;
inline const M iron(0x141428,.57,.32),piano(0x0d0d18,.28,.23),gun(0x33304a,.69,.31),brass(0xb67338,.78,.28),gold(0xffbf57,.76,.195),cream(0xffedc1,.3,.23),silver(0xcdd1db,.84,.23),
 wine(0x570a21,.25,.34),red(0xd01531,.4,.23),blue(0x183657,.45,.38),teal(0x008280,.45,.27);
inline M emit(unsigned c,float k=2.5){return M(c,.09,.28,k);}
inline const M glow=emit(0xffb640,2.65),ivory=emit(0xffe3a0,2),ruby=emit(0xff251b,1.95),ice=emit(0x4beaff,2.35);
inline float beat(float freq=1,float phase=0){return sinf(b*TAU*freq+phase);}
inline float ramp(float a,float z){return sat((t-a)/(z-a));}
inline float ease(float a,float z){return smooth(a,z,t);}
inline float out(float a,float z){return 1-powf(1-ramp(a,z),3);}
inline float punch(float a,float rate=5){return t<a?0:expf((a-t)*rate);}
inline float popin(float a,float z){float f=ramp(a,z);return 1-powf(1-f,3)*cosf(6.4f*f);}
inline float thud(){return expf(-5*fract(b));}
inline void disk(V p,float r,float d,M m){rod(p-V(0,0,d*.5),p+V(0,0,d*.5),r,m);}
inline void flat(V p,float r,float w,M m){push();move(p);rx(PI*.5);ring({},r,w,m);pop();}
inline void slat(V p,V size,float angle,M m,float bevel=.02){push();move(p);rz(angle);box({},size,m,bevel);pop();}
inline void emblem(float r,M mat){
 for(int k:{-1,1})slat(V(-.31*r,.275*k*r,0),V(.954*r,.251*r,.14*r),-.73*k,mat,.039*r);
 box({.528f*r,-.502f*r,0},{.872f*r,.228f*r,.14f*r},mat,.039*r);
}
inline void sign(string s,V p,float w,float h,M face,M side,int font=0,float depth=.07){
 for(int i=0;i<8;i++)label(s,p-V(0,0,depth*(8-i)/8),w,h,side,font);
 label(s,p,w,h,face,font);
}
inline void wheel(float r,int count,float width,M m,float angle){
 push();rz(angle);
 ring({},r*.89,r*.106,m);
 for(int i=0;i<count;i++){
  rz(TAU/count);
  box({0,r,0},{r*2.92f/count,r*.21f,width},m,.035*r);
 }
 for(int i=0;i<8;i++){
  rz(TAU/8);
  box({0,.47f*r,0},{.104f*r,.81f*r,width*.78f},m,.025*r);
  disk({0,.718f*r,width*.4f},.024*r,width*.09,iron);
 }
 disk({},r*.21,width*1.08,m);
 disk({0,0,width*.58f},r*.106,width*.28,iron);
 pop();
}
inline void palette(int mode){
 cam.dof=1.25;
 cam.exposure=.79+.025f*thud()+.015*kick;
 cam.haze=.039;cam.flare=.096;cam.glow=.088;
 cam.sky={.002,.003,.015};cam.fog={.019,.018,.072};
 cam.sun={-.55,.78,.58};cam.sunColor={2.44,1.89,1.49};
 cam.fill={.17,.43,.72};cam.rim={2.4,.16,.18};
 if(mode==1){
  cam.sunColor={2.25,1.76,1.38};
  cam.fill={.12,.59,.84};cam.rim={1.84,.12,.76};
  cam.fog={.009,.049,.086};cam.sky={.003,.004,.023};
 }else if(mode==2){
  cam.sunColor={2.7,1.72,.89};
  cam.fill={.38,.22,.55}; cam.rim={2.85,.86,.23};
  cam.fog={.074,.014,.041};
 }else if(mode==3){
  cam.sunColor={1.65,1.83,2.26};
  cam.fill={.41,.24,.69};cam.rim={.11,1.53,1.94};
  cam.fog={.017,.018,.074};
 }else if(mode==4){
  cam.sky={.018,.006,.058};cam.fog={.17,.042,.095};cam.haze=.022;
  cam.fill={.15,.61,.79};cam.rim={2.4,.32,.07};
 }
}
inline unsigned colorA=0xff2944,colorB=0x1bddff;
inline void concertColors(int mode){
 palette(mode);
 unsigned a[]={0xff2535,0xfe198b,0xff3a0e,0x6043ff,0xf33064};
 unsigned d[]={0xffb744,0x08deff,0xffb825,0x0effdc,0xffac31};
 colorA=a[mode];colorB=d[mode];
}
inline void tower(V p,float h,float w,int id){
 push();move(p);ry((rand1(661+id)-.5f)*.86);
 M stone(0x0c1023,.44,.6);
 box(V(0,h/2,0),V(w,h,w),stone);
 // Continue the facade below the roofline and let windows fade into haze.
 box(V(0,-17.5,0),V(w,35,w),stone);
 float cap=rand1(id*51+34)*2+.34;
 box(V(0,h+cap*.5,0),V(w*.73,cap,w*.73),iron);
 if(id%3==0){
  rod(V(0,h,0),V(0,h+cap+1.9,0),.07,iron);
  ball(V(0,h+cap+1.9,0),.086,ruby);
 }
 for(int k=0;k<2;k++){
  push();ry(k==0?0:(p.x>0?-PI*.5:PI*.5));
  unsigned col=(id+k)%4==0?0xff934d:((id+k)%2==0?0x555dff:0xf0bd7a);
  if(id%4==0)box(V(w*.41,h*.5,w*.504),V(.084,h,.043),emit(k?0xf03241:0x19deec,1.6));
  for(int j=0;j<int(h/.68)+5;j++){
   float y=h-.44-j*.68;
   int n=id%3==1?1:4;
   for(int u=0;u<n;u++){
    float l=rand1(id*4531+j*13+u+k*7);
    if(l<.42&&n>1)continue;
    box(V(((u+.5)/n-.5)*w*.94,y,w*.502),V(w*.68/n,.18,.033),emit(col,.25+1.1*l));
   }
  }
  pop();
 }
 pop();
}
inline void toronto(float towerX=-13,float shift=0){
 cam.stars=1.32;
 push();move(shift,-12,-28);
 for(int j=-13;j<=13;j++){
  float h=rand1(j+516)*9;
  box(V(6.17*j,-14,-58),V(6.32,41.+h,10),M(0x130f26,.21,.64));
 }
 for(int row=0;row<2;row++)for(int i=-14;i<=14;i++){
  int n=i+14+row*235;
  float x=i*(row?5.6:4.6)+(row?2.1:0);
  float h=7+rand1(n*7+9)*(row?14:8);
  if(fabsf(towerX-x)<4)h*=.72;
  tower(V(x,0,-row*12+rand1(n+123)*5),h,2.15+rand1(n+4)*2.27,n);
 }
 push();move(towerX,0,-2);
 M cement(0x424060,.25,.48);
 cone({0,0,0},{0,24,0},1.52,.48,cement);
 for(int j=0;j<3;j++){
  push();ry(TAU*j/3);
  cone({0,0,1.45},{0,21,.52},.51,.14,cement);
  rod({0,7,1.54},{0,20,.756},.045,emit(0xff2254,1.3));
  pop();
 }
 cone({0,18,0},{0,20,0},.65,1.76,cement);
 cone({0,20,0},{0,21.38,0},1.76,1.21,blue);
 for(float y:{19.8f,20.13f,20.83f,21.27f})flat({0,y,0},1.8-.36*max(0.f,y-20),.084,y<20.5?ruby:ice);
 cone({0,21,0},{0,26.5,0},.55,.31,cement);
 rod({0,24.38,0},{0,24.84,0},.62,blue);flat({0,24.81,0},.62,.075,ruby);
 cone({0,26.5,0},{0,31.92,0},.2,.09,silver);
 for(int j=0;j<6;j++)rod({0,26.55f+j*.886f,0},{0,26.92f+j*.886f,0},.2-j*.018,ruby);
 ball({0,32,0},.143,emit(0xff3318,3+beat()*.7));
 pop();
 pop();
}
inline void emitter(V p,V dir,unsigned c,float power,float angularWidth=.07){
 V n=norm(dir);
 rod(p,p+n*.49,.216,iron);rod(p+n*.38,p+n*.56,.238,brass);
 rod(p+n*.56,p+n*.585,.19,emit(c,4*power));
 beam(p+n*.59,dir,angularWidth,c,power);
}
inline void spotlights(float z=-5.6f,float power=1,int count=6){
 for(int k:{-1,1})for(int j=0;j<count;j++){
  float a=.4+.5*beat(.0625,j*.58)+.12*beat(.25,j);
  V pos(k*(2.2+j*1.42),.15,z+.23*j);
  V aim(k*(a-.45+j*.12),1,.29*beat(.125,j*.65));
  emitter(pos,aim,j%2?colorA:colorB,power*(.20+.22*thud()+.083*beat(.5,j)),.046+.022*beat(.125,j));
 }
}
inline void sparks(V p,float power,int seed=0,float h=1){
 if(power<.05)return;
 push();move(p);
 for(int i=0;i<86;i++){
  int j=i+seed*276;
  float f=fract(t*(1.04+rand1(j+3)*.85)+rand1(j*7));
  float vx=(rand1(j+13)-.5)*3.3,vy=(7.4+rand1(j)*4.65)*h*power,vz=(rand1(j+108)-.5)*2.89;
  V s(f*vx,f*vy-f*f*5,f*vz);
  if(s.y>0)rod(s,s+V(vx,vy-f*10,vz)*.022,(1-f)*.025+.006,emit(i%4==0?0xff5e11:0xffbd46,3+rand1(j)*6));
 }
 beam({0,.04,0},{0,1,0},.09,0xff6f08,power*.5);
 pop();
}
inline void confetti(int n,float height=16,float drift=0){
 unsigned cols[]={0xffce49,0xf51a47,0x1ce9dc,0xfe629b,0xfff2d6};
 for(int i=1;i<=n;i++){
  float k=t*(.13+.17*rand1(i+57));
  V v(32*rand1(i*32)-16+1.7*beat(.08,i*4.5)+drift,height*(1-fract(k+rand1(17*i))),18*rand1(i*34)-11);
  if(len(v-cam.pos)<2)continue;
  push();move(v);ry(i+5*t);rz(4*i+k*23);rx(6*k+i);
  box({},V(.078,.204,.013),M(cols[i%5],.54,.21,.15));
  pop();
 }
}
inline void fireworks(V p,float dt,int seed,unsigned col,float scl=1){
 if(dt<-.72||dt>2.05)return;
 push();move(p);scale(scl);
 if(dt<0){rod(V(0,dt*40,0),V(0,dt*40-3.5,0),.09,ivory);pop();return;}
 float f=1-expf(-dt*2.45),brightness=9*powf(1-sat(dt*.5),1.55);
 for(int i=0;i<104;i++){
  float a=i*2.39996+seed,x=(i+.5)/52.-1,y=sqrtf(1-x*x);
  V d=V(sinf(a)*y,x,cosf(a)*y)*(5+rand1(seed*464+i)*2);
  V v=f*d-V(0,dt*dt*1.66,0);
  M mat=emit(i%4?col:0xffdb86,brightness*(.75+.25*beat(3,i)));
  if(dt<1.35+rand1(i+seed)*.64){
   rod(v,v-d*(1-f)*.15+V(0,.13*dt,0),.06,mat);
   ball(v,.083,mat);
  }
 }
 pop();
}
inline void pyros(float time){
 for(int j=0;j<7;j++)fireworks(V((j%2?1:-1)*(10+rand1(j*31)*16),8+rand1(j+233)*14,-17-j%3*4),t-time-j*.72,j,j%3==1?0x4fffff:j%3==2?0xff2658:0xffab37,1.23);
}
inline void deco(float w,float height){
 for(int k:{-1,1}){
  push();move(k*w,0,0);
  for(int j=0;j<5;j++){
   float x=k*(.36*j),h=height-.75*j;
   box(V(x,0,-j*.155),V(.4,h,.22),j%2?iron:brass,.066);
   box(V(x,0,.118-j*.155),V(.071,h-.25,.08),j%2?glow:gold);
  }
  for(int j=-1;j<=1;j++){
   slat(V(1*k,1.03*j,.08),V(.58,.58,.16),.785,red);
   slat(V(1*k,1.03*j,.17),V(.37,.37,.052),.785,glow);
  }
  pop();
 }
}
inline void marquee(bool end=false){
 push();move(0,6,0);
 M bulb=emit(0xffcf65,3.1);
 disk({0,0,-1.13},6,.75,wine);
 for(int i=0;i<3;i++)ring({0,0,-.69},5.43+.25*i,.087,i==1?glow:gold);
 for(int i=0;i<56;i++){
  push();rz(i*TAU/56);
  box({0,4.39,-.71},{.17,1.75,.21},brass,.071);
  ball({0,5.42,-.54},.09,bulb);
  pop();
 }
 wheel(3.75,29,.42,gold,b*.076);
 for(int s:{-1,1}){
  push();move(8.52*s,0,-1.42);wheel(3.64,27,.75,brass,-b*.076);pop();
 }
 box({0,0,-.25},{19.9,6.21,.85},gold,.4);
 box({0,0,.13},{19.45,5.78,.58},wine,.26);
 box({0,0,.42},{19.1,5.36,.24},piano,.12);
 for(int i:{-1,1}){
  box({0,2.54f*i,.56},{18.95,.07,.1},ruby);
  for(int j=-22;j<=22;j++)ball({j*.405f,i*2.92f,.241},.096,(j+int(b*2))%3?bulb:brass);
 }
 deco(9.75,7.46);
 for(int s:{-1,1})for(int i=0;i<3;i++){
  slat(V(s*(5.84+i*.44),1.70,.62),V(.15,.54,.12),s*-.37,glow);
  slat(V(s*(6.92+i*.44),-1.73,.62),V(.15,.54,.12),s*.37,glow);
 }
 disk({0,3.78,.335},1.65,.34,gold);disk({0,3.78,.525},1.5,.09,wine);
 ring({0,3.78,.588},1.375,.055,glow);
 push();move(0,4.14,.66);emblem(.72,ivory);pop();
 // A flip-clock ticks into the new year.
 label("202",{-.213,3.27,.665},1.02,.405,cream,2);
 float flip=end?ease(206.69f,207.12f):0;
 push();move(.567,3.27,.682);rx(flip*PI);
 box({},{.453,.53,.093},piano,.046);
 for(int k=0;k<2;k++){label(k?"7":"6",{0,0,.057},.305,.401,ivory,2);rx(PI);}
 pop();
 sign(end?"HAPPY NEW YEAR!":"GODIVA'S HYMN",{0,.11,.83},17.41,1.71,emit(0xffe9b6,.58),brass,5,.22);
 label(end?"FROM CODEX & THE BAND":"THE ENGINEER'S DRINKING SONG",{0,1.688,.606},end?8.81:10.64,.489,cream,6);
 label(end?"2027 SAYS \"HOLD MY BEER!\"":"FT. ROKO & THE BASILISK",{0,-1.65,.61},11.76,.652,emit(0x78eeff,1.05),6);
 for(int i:{-1,1}){
  for(int j=0;j<3;j++)box(V(i*7.64,j*.12+1.57,.61),V(1.2+.28*j,.05,.09),gold);
  for(int j=0;j<4;j++)box(V(i*7.5,-4.64,-.6-j*.31),V(.65+j*.39,4.2,.55),j%2?gold:iron);
 }
 for(int i=-3;i<4;i++)box(V(0,-3.28-(3-abs(i))*.26,-.33),V(16.0-3.6*(3-abs(i)),.21,.33),i%2?glow:brass);
 pop();
}
inline void soundCab(float h,float w){
 box(V(0,h/2,0),V(w,h,1.58),iron,.12);
 box(V(0,h/2,.79),V(w-.17,h-.17,.07),piano);
 for(int i=0;i<2;i++){
  float y=(h-w)*i+w*.5;
  disk(V(0,y,.85),w*.422,.13,gun);
  ring(V(0,y,.95),w*.396,.038,gold);
  disk(V(0,y,.948),w*.35,.084,iron);
  ring(V(0,y,.979),w*.31,.074,piano);
  disk(V(0,y,1),w*.23,.05,gun);
  ball(V(0,y,1),V(w*.142,w*.142,.108+.24*kick),brass);
  ring(V(0,y,1),w*.163,.03,emit(colorA,kick*2));
 }
 for(int i:{-1,1})for(int j:{0,1})disk(V(i*(w*.5-.18),j?h-.16:.16,.859),.056,.062,silver);
}
inline void turntable(bool roof,bool riser=true){
 float R=roof?8.8f:11.f;
 rod(V(0,-1.27,0),V(0,-.19,0),R,iron);
 rod(V(0,-.21,0),V(0,-.066,0),R-.05,brass);
 rod(V(0,-.07,0),V(0,0,0),R-.12,M(0x191727,.46,.23));
 for(int i=0;i<6;i++)flat(V(0,-.009,0),R-1.2+i*.18,.034,i==0||i==4?emit(colorA,1.37):brass);
 flat(V(0,-.32,0),R,.067,emit(colorB,1.25));
 flat(V(0,-1,0),R,.079,gold);
 for(int j=0;j<84;j++){
  push();ry(TAU*j/84);
  float r=R-1.56;
  box(V(0,.004,r),V(.088,.01,j%7?.21:.47),gold);
  box(V(0,-.713,R-.014),V(.35,.21,.11),j%6==int(b*2)%6?ivory:brass,.038);
  pop();
 }
 for(int i:{-1,0,1}){
  flat({0,.01,0},5.78+.085*i,.021,i?brass:gold);
  if(!i)continue;
  push();move(i*3.07,0,.01);
  flat({0,0,0},2.21,.029,brass);
  pop();
 }
 if(riser){
  rod({0,0,-2.41},{0,.56,-2.41},2.866,iron);
  for(int i=0;i<4;i++)flat({0,.11f+i*.122f,-2.41},2.87,.031,i==1?emit(colorA):gold);
 }
}
inline void theater(int code=0){
 box({0,6,-12.3},{65,26,1},piano);
 for(int i=-43;i<=43;i++){
  float x=i*.57;
  rod(V(x,-2,-11.47),V(x,19,-11.47),.378,M(i%2?0x31051b:0x4c0817,.09,.57));
 }
 push();move(0,5.29,-9.42);
 wheel(6.44,41,.84,brass,b*-.042);
 disk({0,0,-.05},5.75,1.,iron);
 for(int i=0;i<4;i++)ring({0,0,.46},5.69-i*.231,.075,i==1?glow:brass);
 for(int j=0;j<72;j++){
  push();rz(j*TAU/72);
  box({0,4.53,.51},{.072,.63,.12},j%6?brass:glow);
  ball({0,5.237,.593},.073,((j+int(b*2))%4<3)?ivory:brass);
  pop();
 }
 disk({0,0,.48},4.06,.32,wine);
 ring({0,0,.69},4.04,.066,gold);
 disk({0,0,.602},3.76,.12,piano);
 if(code==0){
  push();move(0,.56,.99);emblem(2.36,emit(colorB,1.1+.32*kick));pop();
 }else{
  string name=code==1?"CODEX":code==2?"WE ARE":code==3?"WE CAN":code==4?"RUM":code==5?"HEY!":"U OF T";
  sign(name,V(0,code==1?1.06:.64,.991),6.36,1.42,ivory,brass,6,.18);
  if(code==1)label("AI DEBUT",{0,2.36,.90},3.95,.473,ice,2);
 }
 pop();
 for(int s:{-1,1}){
  push();move(10.92*s,0,-6.01);ry(-s*.29);
  for(int j=0;j<14;j++){
   float h=6.15+(1+cosf(j*.56+.8))*3.21;
   float x=(j-5.93)*.586*s;
   rod(V(x,0,0),V(x,h,0),.266,j%2?brass:gun);
   for(float y:{h-.33f,h-1.25f,4.766f})rod(V(x,y,0),V(x,y+.087,0),.288,gold);
   box(V(x,h-1,.265),V(.29,.35,.031),piano);
   box(V(x,3.76,.282),V(.062,h*.39,.063),emit(j%2?colorA:colorB,.58));
  }
  pop();
  push();move(7.33*s,0,-2.68);ry(-s*.46);
  for(int j=0;j<2;j++){push();move(j*2.75*s,0,0);soundCab(5.3,2.59);pop();}
  pop();
  push();move(s*17.12,0,2.23);ry(-s*.95);
  for(int j=-3;j<=3;j++){
   box(V(j*2.12,6,0),V(1.99,18,.51),wine);
   box(V(j*2.12+.91,6,.33),V(.08,18,.22),brass);
   for(int i=0;i<7;i++)ball(V(j*2.12,1+i*1.68,.38),.13,glow);
  }
  pop();
 }
}
inline void performers(int a,int f,int d,float spacing=3.17,float front=.93){
 if(d>=0){push();move(0,.56,-2.41);band(2,d);pop();}
 if(a>=0){push();move(f<0?0:-spacing,0,front);ry(f<0?0:.126);band(0,a);pop();}
 if(f>=0){push();move(a<0?0:spacing,0,front-.35f);ry(a<0?0:-.186);band(1,f);pop();}
}
inline void stadium(bool roof,int a=0,int f=0,int d=0,int code=0,float pyro=0,float brightness=1){
 if(roof){toronto();cam.haze=.023;cam.stars=1.6;}
 else theater(code);
 turntable(roof,d>=0);
 performers(a,f,d);
 spotlights(-5.9,brightness);
 if(pyro>.05)for(int s:{-1,1})for(int j:{0,1})sparks(V(s*(5.76+j*1.19),.01,1.71-j*2.83),pyro,7*s+j,.93);
}
}
