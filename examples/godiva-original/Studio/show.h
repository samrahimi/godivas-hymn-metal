#include "band.h"
#include "basilisk.h"
#include "satire.h"
#include "campus.h"
#include "house.h"
#include "cabaret.h"
namespace House {
void orbit(V p,float a,float h,float radius,float fov,float roll=0){
 camera(p+V(radius*sinf(a),h,radius*cosf(a)),p,fov,roll);
}
void stageCam(int who,float az,float height,float z,float fv,float roll=0,float up=2.4){
 V targets[]={V(-3.17,up,1.33),V(3.17,up,.95),V(0,up+.56,-1.76),V(0,up,0)};
 orbit(targets[who],az,height,z,fv,roll);
}
void dawn(){
 concertColors(0);
 cam.haze=.011;cam.stars=2.33;
 if(t<1.87){
  float f=ease(-.7,2.2);
  camera(mix(V(-12,15,6),V(-6,7,17),f),mix(V(-9,12,-24),V(0,7,-5),f),46-6*f,.126-.157*f);
  cam.fade=ease(0,.51);
  cam.dof=.72;
  toronto(-11);campus();
  spotlights(-4,1.4);
 }else{
  float f=ramp(1.87,7.68),g=out(1.87,4.33);
  float whip=powf(ramp(7.03,7.67),3);
  V p=mix(V(0,6.19,0),V(0,10.14,.66),whip);
  camera(mix(V(-11+7*g+10*f,14-5*g-6*f,32-4*g-2*f),V(0,10.14,2.08),whip),p,36-2*g,.088*(1-g)-.033*f+.13*whip);
  cam.flash=.32*punch(1.87,10);
  cam.dof=.82;cam.haze=.009;
  marquee();toronto(-18);spotlights(-5,1.4);pyros(1.85);
 }
}
void debut(){
 concertColors(0);
 float enter=out(7.67,8.77),a=ramp(7.67,11.58);
 float y=-4.7f*(1-enter);
 V subject=V(0,3.08,1);
 camera(mix(V(3.37,5.37,15.5),V(-1.45,2.01,9.71),a),mix(V(0,2.36,0),subject,enter),39.2,-.048+.118*a);
 cam.flash=.6*punch(7.675,8);
 cam.dof=.35;
 theater(1);
 turntable(false,false);
 push();move(0,y,.86);ry(.24-.52*a);band(0,a<.69?3:4);pop();
 for(int j:{-1,1}){
  sparks(V(4.18*j,.06,.24),enter*(1-.44*a),j);
  emitter({j*2.82f,.14,-2},{-.315f*j,1,0},0xffa12f,.48,.148);
 }
 spotlights(-4.36,1.15);
}
void bandOpener(){
 concertColors(t<13.5?1:0);
 if(t<13.50){
  float f=ease(11.36,13.79);
  stageCam(0,-.39+.79*f,.89-1.48*f,4.67+f*.9,26+7*f,.18-.33*f,1.53+.55*f);
 }else if(t<15.04){
  float f=ramp(13.5,15.04);
  stageCam(2,-.79+.69*f,3.27-2.36*f,5.95-f,42,-.14+.148*f,2.14);
 }else{
  float f=ramp(15.04,17.02);
  stageCam(0,.48-.54*f,-1.45+1.65*f,6.47-2.55*f,34+3*thud(),-.096+.152*f,2.42+.48*f);
 }
 stadium(false,0,0,0,0,0,1.34);
}
void chant(float start,bool reprise){
 float dt=t-start;
 bool roof=reprise;
 int tone=roof?1:0;
 concertColors(tone);
 float stageFX=0;
 if(dt<1.927){
  int n=int(dt/.482);
  float f=fract(dt/.482);
  // Four mechanical call-and-response hits.
  if(!reprise){
   if(n==0)stageCam(0,.29-.14*f,-.38,4.13-.35*f,36,-.047,2.72);
   if(n==1)stageCam(1,-.22+.18*f,.31,4.29-.41*f,36,.055,2.69);
   if(n==2)stageCam(2,.24-.22*f,-.12,4.95-.42*f,39,-.089,2.23);
   if(n==3)stageCam(0,-.21+.18*f,.14,3.28-.3*f,33,.03,2.84);
  }else{
   stageCam(3,-.81+.87*dt/1.927,3.68-dt*1.94,13.57-1.02*n,35+.93*thud(),.17-.15*dt,2.24);
  }
  stadium(roof,0,0,0,0,stageFX,1.28);
 }else if(dt<3.84){
  float f=(dt-1.927)/1.913;
  stageCam(3,(.31-.58*f)*(roof?-1:1),-.53+2.16*f,13.27+4.3*out(start+1.927,start+2.712),35,-.066+.14*f,2.93);
  stadium(roof,1,1,1,2,1.17-.36*f);
  if(roof){pyros(start+1.7);confetti(326);}
 }else if(dt<5.61){
  float f=(dt-3.84)/1.77;
  if(!roof)stageCam(1,.35-.73*f,1.16-f*2,8.2-f*3.05,36,.097-.15*f,2.19+.47*f);
  else stageCam(0,-.49+.85*f,-.87+f*2,7.26-f*2.31,37,-.124+.19*f,2.21+.38*f);
  stadium(roof,0,0,0,0,0,1.23);
 }else if(dt<7.69){
  concertColors(2);
  float f=(dt-5.61)/2.08;
  if(!roof)orbit({0,2.63,-1.55},-.273+.551*f,3.88-2.47*f,14.21-1.27*f,33,.036-.068*f);
  else orbit({0,2.86,-1.45},.64-1.31*f,6.74-5.97*f,14.22-1.84*f,38,.129-f*.25);
  beers(start+5.61,roof?1:0);turntable(roof,false);
  if(!roof)theater();else toronto();
  spotlights(-7.9);
 }else if(dt<9.62){
  concertColors(2);
  float f=(dt-7.69)/1.93;
  if(roof){
   orbit({0,3.14,0},.27-.539*f,1.13-1.08*f,9.59-.39*f,38,-.047);
   toast(start+7.69,1.98);
   push();move(0,3.16,-6);barSign("DRINK RUM","THE ENGINEERS",9);pop();
   toronto();
  }else{
   float a=dt-7.69;
   camera({-4.1f+7.65f*f,3.59f-1.36f*f,9.f+2.9f*f},{-3.36f+6.6f*f-3.24f*ease(start+8.83,start+9.55),1.97,-.33},34,.065f*beat(.5));
   rum(start+7.69);theater();
  }
  turntable(roof,false);spotlights(-6.32);
 }else if(dt<11.58){
  float f=(dt-9.62)/1.96;
  if(roof)stageCam(1,-.33+.58*f,.69-1.37*f,5.99+1.16*f,36,-.09+.21*f,2.3);
  else stageCam(0,-.25+.7*f,.21-1.19*f,4.37+3.41*f,37,.08-.16*f,2.69-.46*f);
  stadium(roof,4,1,0,0,0);
 }else if(dt<13.87){
  float f=(dt-11.58)/2.29;
  concertColors(roof?3:1);
  if(!roof){
   stageCam(3,.69-1.14*f,5.42-6.58*f,11.08+1.5*f,40,-.1+.17*f,2.06);
   stadium(false,0,0,0,0,0,1.21);
  }else{
   stageCam(2,.89-1.4*f,1.22-.97*f,7.8-1.67*f,40,.16-.32*f,2.16);
   stadium(true,0,0,2,0,0);
  }
 }else{
  stageCam(3,-.09+.16*(dt-13.87),.97,13.15+3.2*(dt-13.87),34.26,-.018,2.66);
  stadium(roof,1,1,1,5,1.1);
  confetti(430);
  if(roof)pyros(start+13.27);
 }
}
void breakOne(){
 float u=ramp(32.41,40.06);
 concertColors(1);
 if(t<34.34){
  float f=ramp(32.41,34.34);
  stageCam(0,.128+.39*f,-1.16+1.87*f,7.81-3.04*f,37+1.31*thud(),.132-.25*f,2.02);
 }else if(t<36.25){
  float f=ramp(34.34,36.25);
  stageCam(1,-.64+.78*f,1.04-1.91*f,5.62+.57*f,36,.13*f-.06,2.19);
 }else if(t<37.21){
  stageCam(2,.18-.37*ramp(36.25,37.21),1.11,6.56,35,.09,2.42);
 }else if(t<39.12){
  float f=ramp(37.21,39.12);
  camera(V(-6+11.21*f,9.2+4.33*f,5.78-4.1*f),V(0,1.2,-.4),39,-.23+.53*f);
 }else{
  float f=ramp(39.12,40.06);
  camera({2.1f-f*1.9f,4.83f-f*1.46f,8.96f-4.17f*f},{0,3.47,3.21f},36,.089-.157*f);
  push();move(0,3.44,3.07);rz(.29*(1-f));ry(2.15*(1-f));scale(.05+1.263*f);skit(8,f);pop();
 }
 stadium(false,2,2,2,0,max(0.f,1-u*2.9f));
}
void satireShot(int id,float start,float end){
 float u=ramp(start,end),d=t-start;
 concertColors((int[]){3,2,2,1,0,4,3,1}[id]);
 cam.haze=.029;
 cam.dof=1.38;
 cam.exposure=.76;
 cam.glow=.069;
 float k=id%2?-1:1;
 V watch(0,2.39,.68);
 float angle=(-.17+.35*u)*k;
 float roll=.021*beat(.125);
 float radius=11.4-.65*u;
 float alt=1.47-.91*u;
 float fov=30;
 switch(id){
 case 0:
  if(d>1.83&&d<3.69){
   watch={-1.83f+.13f*beat(.5),3.13,.97};angle=.26-d*.094;radius=6.97-.67*(d-1.83);roll=.077;
  }else if(d>=3.69){
   radius=11.18-.24*(d-3.69);alt=.37+.83*beat(.125);angle=.22-.116*(d-3.69);
   if(d>6.3){
    watch={1.81,3.09,.94};angle=-.11;radius=6.12-(d-6.3);roll=-.08;
   }
  }
  break;
 case 1:
  if(d<2.35){
   watch={-1.83,3.05,.83};radius=6.81+.79*d;angle=-.24+.163*d;alt=.4;
  }else if(d>4.84&&d<6.27){
   watch={1.79,2.65,1.04};radius=7.55;alt=.72;roll=-.065;angle=.21-.18*(d-4.84);
  }else{radius=10.96+.44*beat(.125);angle=.135*beat(.07);}
  break;
 case 2:
  if(d<3.62){
   watch={0,2.44,.7};radius=10.45-.264*d;angle=-.35+.18*d;alt=-1.08+.08*d;roll=.02;
  }else{radius=10.78+.29*(d-3.62);alt=1.72;angle=.17-.118*(d-3.62);}
  break;
 case 3:
  if(d<1.37){watch={-2,2.89,.86};angle=.23-.3*d;radius=6.32+.57*d;}
  if(d>4.84){float f=smooth(.63,.865,u);watch={0,2.44,1.26};radius=10.65-4.27*f;angle=.14-.184*f;alt=.72;roll=.042*f;}
  break;
 case 4: angle=-.27+.53*u;radius=10.96+.34*beat(.125);alt=.68;break;
 case 5: angle=.23-.52*u;radius=11.16+1.25*smooth(.66,.92,u);roll=.063-u*.121;break;
 case 6:
  if(d<1.85){watch={-1.992,2.95,.78};angle=.18-.093*d;radius=7.84-.33*d;alt=.41;}
  else if(d<3.68){watch={1.992,2.95,.78};angle=-.123+.093*(d-1.85);radius=7.77-.33*(d-1.85);alt=.42;}
  else {angle=.095-.061*(d-3.68);radius=11.72-.663*smooth(.5,.99,u);alt=.92;}
  break;
 }
 orbit(watch,angle,alt,radius,fov,roll);
 skit(id,u);office(id);
}
void verses(){
 float when[]={40.06,47.718,55.36,63.032,70.704,74.545,78.372,86.06};
 int id=0;while(id<6&&t>=when[id+1])id++;
 satireShot(id,when[id],when[id+1]);
}
void scream(){
 float u=ramp(86.06,88.91);
 concertColors(1);
 stageCam(t<87.57?0:1,t<87.57?-.37+u*1.06:.45-u*.73,-1.23+u*.91,6.78-1.52*u,35,.096-.193*u,2.54);
 stadium(false,0,1,2,0,.71,1.45);
}
}
#include "coda.h"
#include "encore.h"
void scene(){
 using namespace House;
 if(t<7.675)dawn();
 else if(t<11.58)debut();
 else if(t<17.01)bandOpener();
 else if(t<32.41)chant(17.01,false);
 else if(t<40.06)breakOne();
 else if(t<86.06)verses();
 else if(t<88.91)scream();
 else if(t<104.76)chant(88.91,true);
 else encore();
}
