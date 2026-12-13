#pragma once
#include "../../StageKit/Scene.h"
// The three house musicians. Positions below are in local puppet space,
// with the soles on Y=0. Articulation follows the live beat/voice tracks.
namespace houseband {
using namespace StageKit;
inline const M black(0x141627,.42,.30), glass(0x061325,.29,.20), rubber(0x11101d,.05,.59),
        ivory(0xffedd3,.18,.26), pearl(0xfffbef,.16,.23), brass(0xf8b953,.72,.21),
        copper(0xc36930,.64,.27), silver(0xdce6ee,.82,.21), lead(0x454259,.68,.26),
        carbon(0x211f2c,.58,.25), red(0xe6222e,.35,.23), wine(0x791329,.42,.27),
        jade(0x03b9b3,.35,.24), plum(0x702488,.36,.27), violet(0xc3368a,.22,.26),
        amber(0xea6120,.34,.23), bone(0xffecb1,.15,.29,.22), ice(0x85faff,.12,.16,2.4),
        rose(0xff7193,.12,.17,2.2), honey(0xffb944,.1,.19,2.15);
struct Paint {
  int id;
  M shell,accent,low,light;
  Paint(int i):id(i),shell(i==0?ivory:(i==1?jade:carbon)),
   accent(i==0?red:(i==1?plum:amber)),low(i==0?wine:(i==1?violet:copper)),
   light(i==0?ice:(i==1?rose:honey)){}
};
inline V turn(V a,float angle) { float c=cosf(angle), s=sinf(angle);return V(c*a.x-s*a.y,s*a.x+c*a.y,a.z); }
inline V yaw(V a,float angle) { float c=cosf(angle), s=sinf(angle);return V(c*a.x+s*a.z,a.y,-s*a.x+c*a.z); }
inline V pitch(V a,float angle) { float c=cosf(angle), s=sinf(angle);return V(a.x,c*a.y-s*a.z,s*a.y+c*a.z); }
inline void crossbar(V a,V c,float w,float depth,M mat,float rad=.01f) {
 V v=c-a;
 push();move((a+c)*.5f);rz(atan2f(v.y,v.x));ry(-atan2f(v.z,hypotf(v.x,v.y)));
 box(V(),V(len(v)+.006,w,depth),mat,rad);
 pop();
}
inline float window(float a,float z,float edge=.12f) {
 return smooth(a-edge,a,t)*(1-smooth(z,z+edge,t));
}
struct Motion {
 int id,act;
 float phase,syllable,ensemble,sing,opening,held,time,accent,swagger,intro,solo,tilt,turnY,lean,knees,stomp;
 V base;
 Motion(int i,int a):id(i),act(a) {
   phase=b*TAU+i*.32f;
   time=t*3.3f+i;
   accent=.62f*kick+.38f*snare;
   float chorus=max(max(window(15.09,16.68),window(17.08,20.52)),max(window(20.98,24.39),window(24.81,28.07)));
   chorus=max(chorus,max(window(28.74,32.86),window(35.94,36.72)));
   chorus=max(chorus,max(window(88.78,104.95),window(128.96,129.59)));
   chorus=max(chorus,max(window(144.57,148.25),window(148.72,152.07)));
   chorus=max(chorus,max(window(156.56,162.2),window(187.3,189.13)));
   chorus=max(chorus,max(window(169.68,173.24),window(180.17,186.76)));
   float male=max(max(window(40.04,55.36),window(71.21,88.47)),max(window(108.18,117.47),window(152.59,156.49)));
   male=max(male,max(window(165.72,169.41),window(173.72,179.82)));
   float female=max(window(55.50,70.62),window(117.53,126.89));
   female=max(female,window(87.6,88.22));
   ensemble=max(chorus,max(male,female));
   sing=max(chorus,i==0?male:(i==1?female:0.f));
   held=max(max(window(15.12,16.64),window(84.59,88.02)),max(window(159.18,162.11),window(183.24,186.72)));
   held=max(held,max(window(187.37,189.14),window(129.05,129.55)));
   if(i==1) held=max(held,window(123.5,126.86));
   syllable=.5f-.5f*cosf(2*phase-.6f);
   // Leave the rests between the unaccompanied chants visible.
   opening=sing*max(held*.89f,sat(.025f+.78f*powf(voice,.63f)+.295f*syllable*sat(4.f*voice)));
   solo= a==2 ? 1.f:0.f;
   intro= a>=3 ? 1.f:0.f;
   swagger= sinf(phase*.25f-.42f)*.75f+.25f*sinf(phase*.5f-.32f);
   knees= .5f+.5f*cosf(phase-.31f);
   stomp= smooth(.32f,.98f,sinf(phase*.25f+.24f))*(1-intro)*(i==2?0.f:1.f);
   float drum=(i==2? .62f:1.f);
   float loud=(.7f+.38f*energy)*(1-.46f*intro);
   tilt=drum*((.097f+.065f*solo)*swagger+.033f*sinf(phase-.58f)-.065f*sing*(i==0?-1:1));
   turnY=drum*(.18f*sinf(time*.44f-.3f)+.1f*swagger)*(1-.41f*sing)+solo*.12f;
   lean=drum*(.06f+.09f*knees+.062f*accent-.18f*held+.062f*sing-.17f*solo-.16f*intro);
   base=V(drum*(.126f*swagger*loud-.09f*sing*(i==0?1:-1)),
       1.156f+drum*loud*(.032f-.106f*knees-.043f*accent+.065f*held-.07f*solo),.02f+drum*.041f*sinf(time));
 }
 V world(V p)const{return base+turn(yaw(pitch(p,lean),turnY),tilt);}
 V local(V p)const{return pitch(yaw(turn(p-base,-tilt),-turnY),-lean);}
};
inline void terminal(V o,float r,M glow) {
 crossbar(o+V(-.78*r,.65*r,0),o+V(-.09*r,0,0),.28*r,.041,glow,.013);
 crossbar(o+V(-.78*r,-.65*r,0),o+V(-.09*r,0,0),.28*r,.041,glow,.013);
 box(o+V(.59*r,-.63*r,0),V(.83*r,.27*r,.041),glow,.013);
}
inline void starscrew(V o,float r) {
 rod(o-V(0,0,.019),o+V(0,0,.011),r,silver);
 push();move(o+V(0,0,.012));rz(.7);box(V(),V(1.24*r,.36*r,.008),black,.002);pop();
}
inline void dial(V o,float r,M mat) {
 push();move(o);
 rod(V(0,0,-.05),V(0,0,.025),r,carbon);
 ring(V(0,0,.025),r*.85,r*.105,brass);
 rod(V(0,0,.025),V(0,0,.039),r*.64,mat);
 pop();
}
inline void tassels(int s,const Motion& k) {
 // Duplex copper-traced braids, pinned at the headphones.
 V p=V(.76*s,.03,-.17);
 for (int i=0;i<7;i++) {
   float f=i/6.f;
   float w=.206f-.123f*f;
   V q=V(s*(.93f+.32f*f+.18f*f*sinf(k.phase*.5f-f*2.2f+s*.5f)),.10f-.19f*i+.17f*sinf(f*4.9f)+.115f*f*cosf(k.phase-f*3.f),-.24f-.24f*f+.12f*f*sinf(k.time));
   cone(p,q,w,w*.82f,(i%2==1)?plum:violet);
   ball(q,w*.90f,i==0||i==5?brass:plum);
   rod(p+V(0,0,w*.95),q+V(0,0,w*.80),.018f,i==5?rose:brass);
   p=q;
 }
 cone(p,p+V(.08*s,-.26,.06),.11,.015,violet);
}
inline void eyes(const Motion& k,const Paint& p) {
 float blink=fmodf(t+k.id*.82f,3.56f);
 blink=smooth(.014,.092,fabsf(blink-.2f));
 float punch=max(k.held,.92f*window(206.74,207.62));
 float happy=max(punch, k.act==1?.68f:0.f);
 float glare= k.id==2 ? 1.f: (k.act==2?.90f:.23f);
 float aim=sinf(k.time*.75f)*.027f;
 for(int s:{-1,1}) {
   float wink=(s==1&&k.id!=2)?max(max(window(22.62,22.98),window(70.04,70.31)),max(window(117.68,117.94),window(207.02,207.41))):0.f;
   float eyeH=(.048f+.235f*blink)*(1-.42f*glare)*(1-.73f*happy)*(1-.74f*wink);
   push();move(s*.284f+aim,.074f+happy*.023f,.641);
   rz(s*(.086+glare*.29+.11*wink+.049*sinf(k.phase*.5f)));
   if(happy>.20f) {
      float lift=happy*.093f;
      for(int a:{-1,1}) crossbar(V(a*.12,-.03,0),V(0,lift,0),.061,.025,p.light,.012);
      ball(V(0,lift,0),V(.03,.032,.016),p.light);
   } else {
     float width=.124f+.062f*glare+.044f*(1-blink)+.055f*wink;
     box(V(),V(width,eyeH,.067),p.light,min(min(width*.49f,eyeH*.48f),.032f));
     if(eyeH>.167f)ball(V(-.023,eyeH*.27,.032),.018,M(0xfffafa,.05,.18,4.2));
   }
   pop();
   if(k.id==1)for(int j=0;j<2;j++) {
     V at=V(s*.371f+aim,.114f+.046f*j,.644);
     crossbar(at,at+V(s*(.059f-.012f*j),.021f+.027f*j,0),.026,.022,p.light);
   }
   if(k.id==2||k.act==4)crossbar(V(s*.16,.199,.649),V(s*.424,.262,.648),.045,.03,p.light);
   for(int j=0;j<(k.id==1?3:2);j++){
     float x=.408f+j*.058f;
     box(V(s*x,-.128f,.642f-.012f*j),V(.032,.047,.022),k.id==1?rose:brass,.01);
   }
 }
 // The grin becomes a segmented LED level meter when singing.
 float loud=k.opening;
 float chants=max(window(17.0,19.64),window(88.84,91.56));
 float rum=max(window(24.81,26.996),window(96.76,98.86));
 float vowel=max(max(window(23.77,24.44),window(95.81,96.32)),max(window(66.15,66.76),window(176.38,176.81)));
 float shape=max(vowel,max(chants*(.5f+.49f*cosf(k.phase-.34f)),rum*(.5f+.49f*sinf(k.phase))));
 float width=1.f-k.sing*shape*.365f+.087f*k.held;
 for(int j=-5;j<=5;j++) {
   float v=j*.2f, amp=1-v*v;
   float h=.031f+loud*amp*(.191f+.047f*cosf(k.phase*2.f-j*.78f)+.048f*k.held+.035f*shape);
   float y=-.232f+(.083f-.076f*loud)*v*v+.014f*sinf(j*.7f+k.time)*(1-loud);
   box(V(j*.048f*width,y,.646),V(.039f*width,h,.027f),p.light,.011);
 }
}
inline void helm(const Motion& k,const Paint& p) {
 int id=k.id;
 push();
 move(0,1.801f+.042f*cosf(k.phase-.92f)+.031f*k.held,.015f);
 float dart=.14f*sinf(k.time*.47f)+.07f*sinf(k.phase*.25f);
 float headNod=.10f*cosf(k.phase-.51f)+.112f*k.accent+.03f*sinf(k.phase*2.f);
 if(k.act==7) {
   dart+=.194f+.17f*sinf(k.phase*.25f);
   headNod+=.384f-.263f*window(176.4,177.8);
 }
 ry(dart-k.turnY*.80f-.133f*k.sing*(id==0?1:-1)+.22f*(k.act==5));
 rz(-.48f*k.tilt+.089f*sinf(k.phase*.5f-.5f)-.16f*k.solo-.074f*k.held);
 rx(headNod-.10f*k.sing-.32f*k.held+.087f*k.solo-.045f);
 if(id==1)scale(.96,1.02,.98);
 if(id==2)scale(1.025,.94,.975);
 // Helmet gasket, wraparound visor, front seal
 box(V(0,.003,-.024),V(1.56,1.20,1.127),p.shell,.355);
 box(V(0,-.018,.193),V(1.523,1.083,.724),id==1?brass:p.low,.302);
 box(V(0,-.025,.269),V(1.475,1.03,.653),brass,.286);
 box(V(0,-.022,.342),V(1.424,.965,.565),black,.266);
 box(V(0,-.021,.44),V(1.34,.889,.399),glass,.195);
 box(V(0,-.512,.185),V(.79,.213,.568),p.shell,.10);
 for(int j=-2;j<=2;j++) box(V(j*.062,-.549,.461),V(.031,.070,.022),carbon,.01);
 eyes(k,p);
 for(int s:{-1,1}){
   if(id==1)tassels(s,k);
   // Three-stage bakelite and brass earcaps with signal lights.
   push();move(s*.719,-.04,-.013);ry(PI*.5f*s);
   rod(V(0,0,-.10),V(0,0,.104),.349,black);
   rod(V(0,0,.047),V(0,0,.153),.309,brass);
   rod(V(0,0,.115),V(0,0,.224),.277,p.accent);
   ring(V(0,0,.218),.224,.024,p.shell);
   dial(V(0,0,.226),.168,p.light);
   for(int j=0;j<6;j++) {
     float w=j*PI/3;
     ball(V(.251*cosf(w),.251*sinf(w),.22),.025,silver);
   }
   pop();
   // Suspension fork.
   crossbar(V(.835*s,-.031,.307),V(.76*s,.415,.13),.087,.094,p.shell,.023);
   starscrew(V(.837*s,-.024,.352),.042);
 }
 if(k.act==6||k.act==7) {
   // Mortarboard, silk hatband and a pendulous gold tassel.
   M midnight(0x212441,.08,.59),satin(0x494377,.19,.38);
   box(V(0,.534,.011),V(1.549,.315,1.186),midnight,.137);
   box(V(0,.474,.033),V(1.548,.066,1.201),satin,.031);
   box(V(0,.534,.611),V(.444,.222,.056),brass,.026);
   box(V(0,.532,.642),V(.393,.178,.026),black,.012);
   label("'06",V(0,.532,.661),.308,.125,bone,1);
   push();move(0,.679,0);ry(.68);
   box(V(),V(1.732,.087,1.732),brass,.030);
   box(V(0,.029,0),V(1.745,.082,1.745),midnight,.031);
   ball(V(0,.09,0),V(.094,.047,.094),brass);
   rod(V(0,.094,0),V(.883,.092,.777),.014,brass);
   pop();
   V hook(1.175,.77,.051),pend(1.178+.095*sinf(k.phase*.5f-.82f),.364+.049f*sinf(k.phase),.074+.089*sinf(k.phase*.5f+.341f));
   V axis=norm(pend-hook);
   rod(hook,pend,.024,brass);
   ball(hook,.042,brass);
   ball(pend,.059,copper);
   cone(pend,pend+axis*.233,.042,.097,brass);
   rod(pend,pend+axis*.065,.057,violet);
 } else if(!id) {
   // An engineer's hard hat with one racing stripe and the shell prompt.
   ball(V(0,.424,-.028),V(.816,.323,.598),ivory);
   box(V(0,.404,.026),V(1.723,.105,1.30),wine,.052);
   box(V(0,.451,.059),V(1.755,.104,1.339),ivory,.05);
   box(V(0,.457,.678),V(1.146,.074,.107),red,.031);
   ball(V(0,.466,-.011),V(.203,.334,.626),red);
   box(V(0,.607,.601),V(.381,.265,.113),brass,.045);
   box(V(0,.61,.659),V(.341,.225,.060),black,.027);
   terminal(V(0,.61,.692),.120f,ice);
   for(int s:{-1,1})for(int j=0;j<3;j++)
     box(V(s*(.347+.062*j),.546,.472-.031*j),V(.033,.074,.03),carbon,.014);
   V root(-.606,.52,-.20),top(-.842+.056*sinf(k.phase),.923+.053f*sinf(k.phase-.5f),-.362);
   rod(root,top,.024,lead);
   ball(root,.099,brass);
   ball(top,.093,red);
   ball(top+V(0,.022,.044),.053,k.accent>.4f?honey:bone);
 } else if(id==1) {
   // Lacquered asymmetrical bangs and a small five-point tiara.
   ball(V(0,.383,-.044),V(.778,.339,.617),plum);
   for(int j=0;j<4;j++){
     push();move(-.525f+j*.315f,.454f+.04f*sinf(j*1.4f),.394-.075*abs(j-1.4f));rz(-.39+.052*j);
     ball(V(),V(.32,.116,.192),j==1?violet:plum);
     ball(V(.05,.061,.123),V(.156,.018,.032),violet);
     pop();
   }
   for(int j=-2;j<=2;j++){
     V foot(j*.119,.509,.57-.019*j*j);
     V tip(j*.179,.887-.059*abs(j),.358);
     cone(foot,tip,.1,.022,brass);
     ball(tip,.047,j==0?rose:bone);
   }
   push();move(0,.56,.592);rz(PI*.25);
   box(V(),V(.209,.209,.106),brass,.032);
   box(V(0,0,.034),V(.146,.146,.078),rose,.023);
   pop();
   // Wireless microphone.
   rod(V(-.865,-.076,.257),V(-.756,-.308,.637),.025,black);
   rod(V(-.756,-.308,.637),V(-.464,-.26,.704),.024,brass);
   ball(V(-.436,-.26,.719),V(.103,.061,.064),carbon);
   ring(V(-.44,-.256,.734),.048,.008,brass);
 } else {
   // Hot-rod heat fins.
   for(int j=-2;j<=2;j++) {
      V o(j*.227,.427,-.016);
      cone(o,o+V(j*.065,.476-.089*abs(j),-.15),.153,.037,j==0?amber:brass);
   }
   box(V(0,.411,.166),V(1.58,.16,.85),p.accent,.078);
   for(int j=-3;j<=3;j++)starscrew(V(j*.172,.414,.594),.031);
 }
 pop();
}
inline void piston(V a,V z,M coat,float r) {
 rod(a,z,r*.68,silver);
 cone(mix(a,z,.154),mix(a,z,.676),r,r*.89f,coat);
 rod(mix(a,z,.524),mix(a,z,.609),r*.981f,brass);
 rod(mix(a,z,.177),mix(a,z,.241),r*1.017f,black);
}
inline void legs(const Motion& k,const Paint& p) {
 for(int s:{-1,1}) {
   float step= .13f*k.stomp*(s<0?1.f:0.f);
   if(k.act==2&&s==1)step+=.115f*powf(.5f+.5f*sinf(k.phase*.5f),5.f);
   float width=k.act>=6?.464f:(.693f+.134f*k.solo-.08f*k.intro);
   V foot(s*width,step,k.act>=6?-.073f:(.171f*s-.042f));
   V ankle=foot+V(0,.266,0);
   V hip=k.world(V(s*.256,-.019,.01));
   V knee=mix(hip,ankle,.55f)+V(s*(.087+.052*k.knees),-.019,.179+.064*k.knees+.100*k.solo+step);
   if(k.act>=6){knee.x=.343f*s; knee.z=.094f;}
   ball(hip,.193,carbon);
   piston(hip,knee,lead,.17);
   rod(knee,ankle,.15,carbon);
   cone(mix(knee,ankle,.22f),ankle,.173,.217,p.accent);
   rod(mix(knee,ankle,.29f),mix(knee,ankle,.43f),.192,brass);
   ball(knee,.173,rubber);
   rod(knee-V(.177,0,0),knee+V(.177,0,0),.119,brass);
   box(knee+V(0,.004,.1),V(.289,.283,.212),p.shell,.081);
   box(knee+V(0,.014,.205),V(.181,.037,.027),p.low,.011);
   push();move(foot);ry(s*.33f);rx(step*1.29);
   box(V(0,.07,.108),V(.515,.148,.812),rubber,.069);
   box(V(0,.125,.115),V(.505,.088,.798),brass,.044);
   box(V(0,.207,.091),V(.481,.235,.756),p.accent,.108);
   box(V(0,.222,.363),V(.477,.201,.277),p.shell,.092);
   for(int j=0;j<2;j++)box(V(0,.292+j*.02,.20-j*.078),V(.413,.079,.054),carbon,.026);
   ball(V(0,.29,-.009),.214,p.accent);
   pop();
 }
}
inline void jacket(const Motion& k,const Paint& p) {
 int id=k.id;
 // Trouser belt, accordion spine and tunic.
 box(V(0,-.006,0),V(.841,.38,.57),p.low,.15);
 box(V(0,.053,0),V(.93,.163,.626),rubber,.073);
 box(V(0,.064,.314),V(.304,.199,.079),brass,.035);
 box(V(0,.064,.35),V(.212,.123,.052),black,.019);
 for(int i=0;i<3;i++)box(V((i-1)*.052,.064,.376),V(.033,.06,.011),i==0?p.light:p.shell,.005);
 rod(V(0,.061,0),V(0,.68,0),.307,lead);
 for(int j=0;j<3;j++){
   float dy=.178+j*.084;
   rod(V(0,dy,0),V(0,dy+.038,0),.341,carbon);
 }
 box(V(0,.708,0),V(1.03,.722,.676),p.shell,.178);
 box(V(0,.625,.242),V(.863,.522,.212),p.accent,.084);
 box(V(0,.663,.336),V(.573,.224,.079),carbon,.035);
 if(!id)label("CODEX",V(0,.666,.382),.446,.115,bone,2);
 else if(id==1) {
   for(int s:{-1,1})ball(V(s*.068,.679,.371),V(.088,.064,.038),rose);
   crossbar(V(-.113,.687,.375),V(0,.58,.375),.062,.04,rose,.017);
   crossbar(V(.113,.687,.375),V(0,.58,.375),.062,.04,rose,.017);
 } else for(int j=-3;j<=3;j++)
   box(V(.066*j,.66,.38),V(.044,.16*(.5+.5*abs(sinf(k.phase+j*.56))),.023),honey,.009);
 for(int s:{-1,1}) {
   crossbar(V(s*.36,1.018,.204),V(s*.137,.745,.329),.139,.096,p.accent,.042);
   crossbar(V(s*.331,1.004,.243),V(s*.123,.765,.365),.035,.053,brass,.017);
   for(int j=0;j<2;j++)starscrew(V(s*.352,.576f+j*.131f,.348f),.033);
   ball(V(s*.546,.866,0),V(.222,.236,.229),carbon);
   if(id==1) {
     push();move(s*.403,.099,-.083);rz(s*.60);
     box(V(0,-.155,0),V(.291,.412,.484),plum,.086);
     box(V(0,-.312,0),V(.302,.058,.5),brass,.023);
     pop();
   }
 }
 // Cable pack and collar.
 box(V(0,.692,-.329),V(.694,.631,.247),carbon,.097);
 for(int j=-2;j<=2;j++)box(V(0,.69+j*.074,-.458),V(.478,.039,.024),j==0?p.light:silver,.011);
 rod(V(0,.96,0),V(0,1.406,0),.241,carbon);
 rod(V(0,1.013,0),V(0,1.124,0),.357,brass);
 rod(V(0,1.111,0),V(0,1.187,0),.277,p.accent);
 if(!id&&k.act<6) {
   // School scarf trailing from the back buckle.
   V a(-.258,1.078,-.239);
   for(int j=1;j<=7;j++) {
     float w=j/7.f;
     V q(-.267-1.08*w,1.104-.331*w+.125*w*sinf(k.phase-w*3),-.191-.743*w);
     crossbar(a,q,.172,.052,j==6?ivory:red,.021);
     a=q;
   }
 }
}
inline V relaxedElbow(int s,V hand,float twist,const Motion& k) {
 // Choose the outward and down elbow solution for a sliding piston arm.
 V shoulder(s*.629,.843,.024);
 V delta=hand-shoulder;
 float reach=len(delta);
 V u=norm(delta),hint(s*.58,-.93,-.26);
 V bend=norm(hint-u*dot(hint,u));
 float extra=max(.097f,sqrtf(max(.0f,.337f-reach*reach*.25f)));
 return shoulder+.489f*delta+bend*extra+V(0,.024f*sinf(k.phase+twist),-.024);
}
inline void linkedArm(int s,V elbow,V hand,const Paint& p){
 V shoulder(s*.629,.843,.024);
 V wrist=mix(elbow,hand,.856f);
 piston(shoulder,elbow,p.accent,.139);
 ball(shoulder,V(.223,.216,.221),p.shell);
 rod(shoulder+V(s*.127,0,0),shoulder+V(s*.231,0,0),.143,p.accent);
 rod(shoulder+V(s*.214,0,0),shoulder+V(s*.243,0,0),.094,brass);
 ball(elbow,.149,rubber);
 rod(elbow-V(.141,0,0),elbow+V(.141,0,0),.105,lead);
 rod(elbow+V(s*.129,0,0),elbow+V(s*.158,0,0),.073,brass);
 rod(elbow,hand,.091,silver);
 cone(mix(elbow,wrist,.226),mix(elbow,wrist,.943),.121,.17,p.shell);
 rod(mix(elbow,wrist,.714),mix(elbow,wrist,.824),.168,p.accent);
 rod(mix(elbow,wrist,.892),wrist,.177,brass);
 ball(wrist,.113,black);
}
inline void arm(int s,V hand,float twist,const Motion& k,const Paint& p) {
 linkedArm(s,relaxedElbow(s,hand,twist,k),hand,p);
}
enum Grip { CLOSED, HORNS, POINT, OFFER, FRETS, PICK, BOW, STICKS };
inline void hand(V at,int s,float roll,float yrot,float xrot,Grip gesture,const Motion& k,const Paint& p) {
 push();move(at);ry(yrot);rz(roll);rx(xrot);
 if(gesture==FRETS||gesture==PICK||gesture==BOW)scale(.89);
 box(V(),V(.278,.231,.173),carbon,.063);
 box(V(0,-.034,.061),V(.241,.132,.097),p.shell,.043);
 for(int j=0;j<4;j++){
   float x=(j-1.5f)*.073f*s;
   float h=(j==0||j==3)?.205f:.251f;
   if(gesture==POINT)h+=.113f;
   bool extend=(gesture==HORNS&&(j==0||j==3))||(gesture==POINT&&j==0)||gesture==OFFER;
   float tap=gesture==FRETS?.022f*sinf(k.phase*2+j*.81f):0;
   push();move(x,.069,.024);
   if(extend)rz(-x*(gesture==HORNS?2.68f:1.19f));
   if(gesture==FRETS)rx(-.16+tap*4);
   box(V(0,.044,.028),V(.069,.138,.125),p.shell,.029);
   if(extend) {
      rod(V(0,.075,.028),V(0,h-.033,.028),.029,black);
      if(gesture==POINT)box(V(0,.166,.03),V(.067,.087,.097),ivory,.024);
      box(V(0,h-.021,.029),V(.067,.104,.103),ivory,.031);
   } else {
      box(V(0,.101+tap,.087),V(.066,.093,.072),brass,.027);
   }
   pop();
 }
 push();move(-s*.142,.014,.024);rz(s*(gesture==OFFER?.86:.48));
 box(V(),V(.09,.16,.121),p.shell,.04);
 box(V(.01,.051,.063),V(.099,.104,.087),brass,.032);
 pop();pop();
}
inline void guestPose(const Motion& k,const Paint& p) {
 for(int s:{-1,1}) {
   V target(.465*s,.168,.241);
   float roll=s*.38f;
   if(k.act==6&&s==-1){
     float tilt=.183f+.11f*sinf(k.phase*.49f);
     target=V(-.98-.072*sinf(k.phase*.25f),.811+.125*sinf(k.phase*.5f),.564);
     arm(s,target,0,k,p);
     hand(target,s,tilt+1.43f,0,0,CLOSED,k,p);
     push();move(target);rz(tilt);
     M paper(0xffedbf,.054,.54);
     rod(V(0,-.503,0),V(0,.513,0),.102,paper);
     rod(V(0,.508,0),V(0,.516,0),.062,copper);
     rod(V(0,.102,0),V(0,.219,0),.109,red);
     rod(V(0,.143,0),V(0,.17,0),.113,brass);
     for(int q:{-1,1}){
        ball(V(.089*q,.174,.106),V(.094,.063,.044),red);
        crossbar(V(0,.185,.137),V(q*.136,-.032,.193),.066,.027,red,.013);
        rod(V(0,.422*q,0),V(0,.466*q,0),.103,brass);
     }
     ball(V(0,.151,.161),.056,brass);
     pop();
   } else if(k.act==4&&s==-1) {
     target=V(-.601,.933+.065*sinf(k.phase),1.021+.092*sinf(k.phase));
     arm(s,target,0,k,p);
     hand(target,s,0,.825,.831,POINT,k,p);
   } else if((k.act==5||k.act==6)&&s==1) {
     target=V(1.544,.891+.138*sinf(k.phase*.5),.283);
     arm(s,target,0,k,p);
     hand(target,s,-1.33,.3,.304,OFFER,k,p);
   } else {
     arm(s,target,0,k,p);
     hand(target,s,roll,.6*s,0,CLOSED,k,p);
   }
 }
}
inline void microphone(const Motion& k) {
 // A ribbed chrome capsule on a hinged boom, just off the singer's left cheek.
 V anchor(-1.478,.098,1.521);
 V joint(-1.478,2.132,1.521);
 V top(-.668+.074*k.swagger,2.548,1.228);
 V mount=top+V(-.049,-.302,.014);
 rod(anchor-V(0,.102,0),anchor,.307,carbon);
 cone(anchor,anchor+V(0,.183,0),.142,.059,silver);
 rod(anchor,joint,.038,silver);
 rod(anchor+V(0,1.31,0),anchor+V(0,1.474,0),.059,black);
 rod(joint-(mount-joint)*.29,mount,.036,brass);
 ball(joint,.097,carbon);
 starscrew(joint+V(0,0,.087),.053);
 rod(mount,top,.047,silver);
 push();move(top);rz(-.216);ry(-.24);rx(-.08);
 box(V(),V(.314,.48,.261),silver,.112);
 box(V(0,.002,.019),V(.301,.394,.246),black,.098);
 for(int j=-3;j<=3;j++)
   box(V(0,.048*j,.057),V(.315-.005*j*j,.022,.19),silver,.011);
 box(V(0,0,.136),V(.051,.412,.041),brass,.018);
 dial(V(0,-.054,.164),.048,k.sing>.39f?red:black);
 for(int s:{-1,1}) {
   box(V(s*.182,-.143,0),V(.043,.265,.071),silver,.021);
   ball(V(s*.17,-.027,0),.052,brass);
 }
 box(V(0,-.255,0),V(.41,.064,.068),silver,.031);
 pop();
}
inline void flyingV() {
 // Layered enamel, bound edges and polar star insets.
 for(int s:{-1,1}) {
   V wing(s>0?-.973:-1.04,.503*s,0),root(.195,0,0);
   crossbar(wing,root,.388,.182,brass,.053);
   crossbar(wing+V(0,0,.028),root+V(0,0,.028),.356,.18,red,.049);
   crossbar(wing+V(-.009,0,.118),root+V(0,0,.118),.202,.024,wine,.011);
   V an=wing+V(.093,-s*.01,.133),az=root+V(-.064,0,.133);
   crossbar(an,az,.106,.025,ivory,.012);
   crossbar(an+V(.106,.007,.014),az,.063,.018,red,.008);
   starscrew(wing+V(0,0,.128),.041);
   V burst=wing+V(.19,-s*.045,.151);
   crossbar(burst-V(.084,0,0),burst+V(.084,0,0),.021,.015,bone);
   crossbar(burst-V(0,.075,0),burst+V(0,.075,0),.021,.015,bone);
   ball(burst,.038,brass);
 }
 box(V(-.087,0,.048),V(.782,.429,.179),red,.061);
 box(V(-.097,0,.122),V(.668,.368,.066),ivory,.028);
 // Fingerboard and inlaid position markers.
 box(V(1.021,0,.036),V(1.741,.192,.154),copper,.037);
 box(V(1.021,0,.11),V(1.717,.187,.076),brass,.022);
 box(V(1.02,0,.13),V(1.7,.164,.058),carbon,.013);
 for(int j=0;j<17;j++) {
   float x=.229+j*.056+j*j*.00272;
   box(V(x,0,.161),V(.011,.176,.014),silver,.004);
   if(j==3||j==7||j==10||j==13||j==15){
     push();move(x-.045,0,.161);rz(.785);
     box(V(),V(.049,.049,.014),bone,.005);pop();
   }
 }
 // The headstock echoes the two horns of the body.
 for(int s:{-1,1}) {
    crossbar(V(1.813,0,.064),V(2.283,s*.135,.064),.158,.161,red,.032);
    crossbar(V(1.821,0,.143),V(2.257,s*.134,.143),.034,.019,brass,.008);
    for(int j=0;j<3;j++) {
      V pin(1.953+.104*j,s*(.051+.031*j),.142);
      rod(pin-V(0,0,.04),pin+V(0,0,.051),.031,silver);
      V lever=pin+V(0,.155*s,-.085);
      rod(pin-V(0,0,.077),lever,.021,brass);
      box(lever,V(.072,.069,.036),silver,.017);
    }
 }
 for(int j=0;j<2;j++) {
   V c(.073-j*.269,0,.161);
   box(c,V(.104,.269,.046),carbon,.018);
   box(c+V(0,0,.016),V(.078,.227,.037),brass,.01);
   for(int row=-1;row<=1;row++)ball(c+V(0,row*.066,.031),.015,black);
 }
 for(int j=0;j<3;j++) {
    V c(-.427-j*.095,-.271-j*.044,.13);
    rod(c,c+V(0,0,.065),.045,black);
    rod(c+V(0,0,.058),c+V(0,0,.071),.041,brass);
 }
 box(V(-.356,0,.165),V(.063,.207,.071),brass,.015);
 box(V(1.841,0,.169),V(.037,.179,.047),ivory,.01);
 for(int j=0;j<6;j++){
   float y=(j-2.5f)*.023f;
   rod(V(-.363,y,.203),V(1.854,y*.86,.194),.0058,j%2==0?ivory:silver);
 }
}
inline V pickingElbow(const Motion& k,V center,float ang,V hand,float salute){
 // The guitar's upper wing is a hard obstacle between shoulder and strings.
 // Route the upper piston above its binding, then sweep the lower one in
 // front of the pickups. Both offsets follow the guitar in instrument space.
 V n=norm(V(.503,1.168,0));
 float x=-.582f+.058f*cosf(k.phase+.8f)+.077f*k.solo;
 float y=(.442f+.061f*sinf(k.phase+.23f)-n.x*(x-.195f))/n.y;
 float z=.405f+.012f*cosf(k.phase+.5f);
 V guide=center+turn(V(x,y,z),ang);
 // Only release the elbow after the pick has cleared the upper horn.
 return mix(guide,relaxedElbow(-1,hand,0,k),smooth(.31f,.96f,salute));
}
inline void guitarist(const Motion& k,const Paint& p) {
 float ang=.375f+.113f*sinf(k.phase*.25f+.248f)+.047f*cosf(k.phase)+k.solo*.641f+.104f*k.held;
 V center(-.278+.5*k.solo,.187+.033*sinf(k.phase)+.217*k.solo,.616+.043*k.swagger);
 auto point=[&](float x,float y,float z){return center+turn(V(x,y,z),ang);};
 // Shift the body of the instrument up as the low wing nears the floor.
 float floorClearance=k.world(point(-1.04,-.503,.114)).y;
 center.y+=1.081f*max(0.f,.227f-floorClearance);
 V jack=point(-.718,.399,0),neck=point(.674,.041,-.042);
 crossbar(V(.468,.992,.244),neck,.116,.048,black,.022);
 crossbar(V(.468,.992,.269),neck+V(0,0,.024),.021,.017,brass,.007);
 crossbar(V(-.441,.969,.174),jack,.121,.066,carbon,.032);
 push(); move(center); rz(ang); flyingV(); pop();
 float riff=.24f*sinf(k.phase*.25f+1.46f)+.127f*sinf(k.phase*.5f+.31f)+.051f*sinf(k.phase);
 float fret=.971f+riff-.19f*k.solo+.13f*k.held;
 V chords=point(fret,-.131,.075);
 arm(1,chords,.31,k,p);
 hand(chords,1,ang,0,.531,FRETS,k,p);
 for(int j=0;j<4;j++) {
   float x=fret+(j-1.5f)*.068f;
   float shift=.014f*sinf(k.phase*2+j*1.21f);
   V pad=point(x,.059+shift,.214);
   rod(point(x,-.057,.17),pad,.031,ivory);
   ball(pad,.034,brass);
 }
 // Throw the horns in one continuous sweep at the sustained vocal accents.
 float raise=max(max(window(15.14,16.56,.24),window(84.78,87.84,.27)),
                 max(window(159.29,162.06,.23),window(187.41,188.82,.22)));
 if(k.act!=0)raise=k.act==1?1.f:0.f;
 float sweep=sinf(k.phase+.13f);
 float strum=.205f*sweep+.071f*sinf(k.phase*2.f+.315f)+k.solo*.089f*sinf(k.phase*2.f);
 V pick=point(-.267f+.057f*sinf(k.phase-.6f),strum,.401);
 V horns(-1.283-.135*sinf(k.phase*.5f),2.126+.115*sinf(k.phase-.41f),.282);
 V strike=mix(pick,horns,raise)+V(-.452,.087,.205)*sinf(PI*raise);
 float roll=mix(ang-1.153f-.39f*sweep,.212f+.15f*sinf(k.phase*.5f),raise);
 linkedArm(-1,pickingElbow(k,center,ang,strike,raise),strike,p);
 hand(strike,-1,roll,.185,.055-.185*raise,raise>.45f?HORNS:PICK,k,p);
 if(raise<.45f){
    V heel=strike+turn(V(.088,-.019,-.041),ang);
    V tip=strike+turn(V(.151,-.032,-.198),ang);
    cone(heel,tip,.06,.009,jade);
 }
}
inline void fiddle() {
 // A gilded violin with a split waist, curled sound holes and a flamed tailpiece.
 M wood(0xda5e21,.20,.228), trim(0x642336,.37,.29);
 for(int i=0;i<2;i++) {
   float a=i?.243f:-.139f, w=i?.202f:.251f, h=i?.215f:.265f;
   ball(V(a,0,0),V(w,h,.120),trim);
   ball(V(a,0,.024),V(w*.976,h*.981,.117),brass);
   ball(V(a,0,.053),V(w*.914,h*.919,.099),wood);
 }
 box(V(.071,0,.037),V(.354,.296,.178),wood,.067);
 ball(V(-.291,-.103,.133),V(.147,.092,.035),black);
 crossbar(V(-.354,0,.121),V(-.076,0,.135),.092,.061,black,.021);
 box(V(.776,0,.067),V(1.132,.121,.098),wood,.033);
 box(V(.71,0,.132),V(1.19,.106,.044),carbon,.011);
 box(V(.03,0,.148),V(.038,.205,.069),bone,.01);
 for(int s:{-1,1}) {
    V a(-.076,.129*s,.157);
    V z(.099,.076*s,.148);
    crossbar(a,z,.021,.023,trim,.01);
    ball(a,.031,trim);
    ball(z,.029,trim);
    for(int j=0;j<2;j++) {
       V peg(1.194f+j*.118f,.136f*s,.111);
       rod(peg,peg-V(0,.116*s,0),.015,brass);
       ball(peg,V(.045,.044,.026),black);
    }
 }
 ball(V(1.403,.023,.092),V(.141,.102,.09),wood);
 ring(V(1.423,.029,.144),.066,.019,brass);
 dial(V(1.429,.024,.16),.035,plum);
 for(int j=-1;j<3;j++) {
   float y=(j-.5f)*.024f;
   rod(V(-.28,y,.158),V(.031,y,.181),.006,ivory);
   rod(V(.031,y,.181),V(1.375,y,.151),.006,ivory);
 }
}
inline void fiddler(const Motion& k,const Paint& p) {
 float ang=-.337f-.131f*sinf(k.phase*.25f-.8f)-.22f*k.sing+.216f*k.solo;
 V center(.483,.963-.165*k.sing+.052*sinf(k.phase),.569);
 auto point=[&](float x,float y,float z){return center+turn(V(x,y,z),ang);};
 push();move(center);rz(ang);fiddle();pop();
 float fret=.814f+.106f*sinf(k.phase-.5f)+.056f*sinf(k.phase*2.f+.34f);
 V chords=point(fret,-.105,.041);
 arm(1,chords,.31,k,p);
 hand(chords,1,ang,-.187,.565,FRETS,k,p);
 for(int j=0;j<4;j++) {
   float x=fret+(j-1.5f)*.061f;
   float shift=.024f*sinf(k.phase*2+j*1.21f);
   V pad=point(x,.036+shift,.191);
   rod(point(x,-.057,.145),pad,.028,ivory);
   ball(pad,.031,brass);
 }
 // Each stroke keeps the hair of the bow tangential to the bridge.
 float arc=ang+PI*.5f-.264f+.047f*sinf(k.phase);
 float speed=.416f*sinf(k.phase-.48f)+.137f*sinf(k.phase*2.f+.12f);
 V dir(cosf(arc),sinf(arc),0);
 V handle=point(.068,0,.237)-dir*(1.112f+speed);
 if(k.act==1) {
   handle=V(-1.086+.16*sinf(k.phase*.25),1.881+.131*sinf(k.phase),.326);
   arc=1.914f+.213f*sinf(k.phase*.5f);
 }
 arm(-1,handle,.15,k,p);
 hand(handle,-1,arc-1.44f,-.056,.041,BOW,k,p);
 push();move(handle);rz(arc);
 box(V(1.046,0,0),V(2.529,.031,.034),bone,.015);
 crossbar(V(-.211,.0,.107),V(2.281,.0,.067),.037,.042,wine,.017);
 for(int j=0;j<2;j++) {
   V o(j?2.276f:-.166f,0,.033);
   box(o,V(.128,.062,.139),brass,.022);
   ball(o+V(0,0,.071),.028,j?rose:plum);
 }
 box(V(-.116,0,.05),V(.27,.082,.096),black,.029);
 pop();
}
// Drums are in stage space. The stick tips meet the skins independently
// of the drummer's body sway.
struct Tom {
 V at;
 float r, h, angle;
 V skin()const{return at+pitch(V(0,h*.5,0),angle);}
 void draw(int col)const{
   push();move(at);rx(angle);
   float a=h*.5;
   rod(V(0,-a,0),V(0,a,0),r,col==1?jade:wine);
   rod(V(0,-a*.44,0),V(0,a*.44,0),r+.004,col==1?plum:red);
   for(int s:{-1,1}){
     rod(V(0,s*(a-.062),0),V(0,s*(a+.018),0),r+.031,silver);
     rod(V(0,s*(a-.094),0),V(0,s*(a-.067),0),r+.009,brass);
   }
   rod(V(0,a,0),V(0,a+.02,0),r-.012,ivory);
   for(int j=0;j<8;j++) {
      float w=j*TAU/8;
      V v((r+.021)*cosf(w),0,(r+.021)*sinf(w));
      rod(v-V(0,a+.02,0),v+V(0,a+.02,0),.018,brass);
      rod(v-V(0,a*.39,0),v+V(0,a*.39,0),.035,silver);
   }
   pop();
 }
};
inline void stand(V foot,float height) {
 rod(foot,foot+V(0,height,0),.029,silver);
 rod(foot+V(0,height*.54,0),foot+V(0,height*.61,0),.046,black);
 V base=foot+V(0,.399,0);
 for(int j=0;j<3;j++) {
   V toe=foot+V(.386*cosf(j*TAU/3),.038,.386*sinf(j*TAU/3));
   rod(toe,base,.024,silver);
   ball(toe,.046,rubber);
 }
}
inline void cymbal(V c,float r,float angle,int s,const Motion& k) {
 push();move(c);
 rz(angle+.068*sinf(t*52+s)*(.4+.6*k.accent));rx(-.194);
 cone(V(0,-.017,0),V(0,.089,0),r,.198,brass);
 ball(V(0,.077,0),V(.209,.103,.209),brass);
 rod(V(0,.12,0),V(0,.202,0),.058,black);
 rod(V(0,.17,0),V(0,.266,0),.021,silver);
 box(V(0,.233,0),V(.143,.052,.038),silver,.017);
 push();rx(PI*.5f);ring(V(0,0,.016),r,.018,copper);ring(V(0,0,-.019),r*.8,.009,copper);pop();
 pop();
}
inline void bassDrum(const Motion& k) {
 V c(0,.842,1.207);
 push();move(c);
 rod(V(0,0,-.533),V(0,0,.492),.795,red);
 rod(V(0,0,-.218),V(0,0,.253),.801,wine);
 for(int s:{-1,1}){
    rod(V(0,0,s*.449),V(0,0,s*.526),.832,silver);
    ring(V(0,0,.518*s),.791,.038,brass);
    ring(V(0,0,.369*s),.802,.014,ivory);
    rod(V(s*.76,-.104,.18),V(s*1.01,-.791,.353),.032,silver);
    ball(V(s*1.01,-.791,.353),.057,black);
 }
 float advance=.563f+.021f*kick;
 rod(V(0,0,.479),V(0,0,advance-.018),.766,black);
 ring(V(0,0,advance),.666+.022*kick,.012,kick>.53f?honey:brass);
 for(int j=0;j<12;j++){
    float angle=j*TAU/12;
    V lug(.825*cosf(angle),.825*sinf(angle),0);
    rod(lug-V(0,0,.549),lug+V(0,0,.551),.023,silver);
    rod(lug-V(0,0,.27),lug+V(0,0,.27),.041,brass);
 }
 move(0,0,advance+.01);
 for(int s:{-1,1}){
   V a(-.444*s,-.444,0),z(.407*s,.41,0);
   rod(a,z,.035,copper);
   ball(z,V(.061,.063,.043),brass);
 }
 ball(V(0,.089,.011),V(.35,.294,.043),ivory);
 box(V(0,-.112,.021),V(.462,.273,.071),ivory,.035);
 for(int s:{-1,1}) {
   ball(V(.128*s,.081,.051),V(.101,.096,.019),carbon);
   box(V(.128*s,.081,.069),V(.037,.096,.012),honey,.006);
   crossbar(V(.075*s,.152,.079),V(.201*s,.207,.079),.042,.023,red,.011);
 }
 for(int j=-1;j<=1;j++)box(V(j*.097,-.205,.061),V(.028,.129,.017),carbon,.008);
 terminal(V(0,-.466,.024),.11,ice);
 pop();
}
inline void percussion(const Motion& k,const Paint& p) {
 bassDrum(k);
 stand(V(0,0,-.16),.81);
 rod(V(0,.78,-.16),V(0,.93,-.16),.434,black);
 float rapid=max(max(window(12.6,16.8),window(124,129.44)),max(window(140.5,144.36),window(186.38,187.46)));
 if(k.act==2)rapid=1;
 if(k.act>=3)return;
 for(int s:{-1,1}) {
   Tom high={V(.457*s,1.659,1.231),.391f,.416f,-.378f};
   Tom low={V(1.157*s,s==1?.919:1.173,.581),s==1?.528f:.452f,s==1?.732f:.362f,-.11f};
   high.draw(0);low.draw(1);
   stand(V(low.at.x,0,low.at.z),low.at.y);
   rod(high.at,high.at-V(0,.487,0),.04,silver);
   V crash(s*1.751,s==1?2.63:2.294,.584);
   stand(V(crash.x,0,crash.z),crash.y);
   cymbal(crash,s>0?.739:.622,.112*s,s,k);
   if(s<0){
     V h(-1.831,1.691,.071);
     stand(V(h.x,0,h.z),h.y);
     cymbal(h,.417,.016,s,k);
     cone(h-V(0,.051,0),h-V(0,.013,0),.146,.417,brass);
   }
   // On a fill, redirect the stick tips to the two center toms.
   float phase=b*TAU+(s<0?PI:0);
   float lift=mix(.5f-.5f*cosf(phase),.5f-.5f*cosf(phase*2+(s<0?PI:0)),rapid);
   float measure=b+(s<0?.5f:0.f);
   int note=int(floorf(measure));
   float switchOver=smooth(.15f,.84f,fract(measure));
   auto strike=[&](int n) {
     int beat=(n+16)%8;
     if(s==1)return beat==0||beat==4?2:(beat==2||beat==6?1:0);
     return beat==3||beat==7?0:(beat==5?2:1);
   };
   int start=strike(note),next=strike(note+1);
   float outer=mix(float(start==1),float(next==1),switchOver)*(1-rapid);
   float clang=mix(float(start==2),float(next==2),switchOver)*(1-rapid);
   float inner=1-outer-clang;
   V contact=high.skin()*inner+low.skin()*outer+(crash+V(-.314*s,.024,.239))*clang;
   V dir=norm(V((.56*clang+.217*outer-.42*inner*(1-.97*lift))*s,-.42+1.74*lift+.195*clang,.67-.43*outer-.18*clang));
   V tip=contact+V((.472*inner+.086)*lift*s,.058+(1.23-.23*clang)*lift,.064*lift);
   V grip=tip-dir*.815f;
   if(k.act==1){
      grip=k.world(V(s*1.039,1.99+.11*sinf(phase),.31));
      dir=norm(V(.36*s,1,.097));
      tip=grip+dir*.87;
   }
   V local=pitch(yaw(turn(grip-k.base,-k.tilt),-k.turnY),-k.lean);
   push();move(k.base);rz(k.tilt);ry(k.turnY);rx(k.lean);
   arm(s,local,.15,k,p);
   hand(local,s,-s*.28,.37*s,.34,STICKS,k,p);
   pop();
   cone(grip-dir*.211,tip,.031,.019,bone);
   rod(grip-dir*.208,grip+dir*.167,.038,red);
   ball(tip,.043,ivory);
 }
}
inline void gown(const Motion& k) {
 M navy(0x24233f,.053,.54),velvet(0x522561,.14,.47);
 // Bell-shaped academic gown, pleated all around.
 push();scale(1,.989,.716);
 cone(V(0,-.568,0),V(0,.931,0),.749,.546,navy);
 cone(V(0,-.583,0),V(0,-.533,0),.756,.75,brass);
 for(int i=0;i<14;i++){
   float a=i*TAU/14;
   V axis(cosf(a),0,sinf(a));
   cone(axis*.71+V(0,-.528,0),axis*.504+V(0,.969,0),.054,.041,navy);
 }
 pop();
 box(V(0,.713,0),V(1.17,.708,.734),navy,.153);
 for(int s:{-1,1}){
    crossbar(V(s*.464,.991,.358),V(s*.229,.564,.411),.238,.109,ivory,.051);
    crossbar(V(s*.247,.604,.426),V(s*.312,-.466,.545),.177,.069,velvet,.032);
    crossbar(V(s*.308,.608,.472),V(s*.367,-.466,.589),.033,.018,brass,.009);
    crossbar(V(s*.241,-.361,.572),V(s*.392,-.349,.572),.026,.033,brass,.012);
    crossbar(V(s*.544,.978,.383),V(0,.414,.508),.108,.042,brass,.019);
 }
 dial(V(0,.407,.546),.154,brass);
 starscrew(V(0,.407,.585),.031);
}
inline void keyboard(const Motion& k,const Paint& p) {
 M bezel(0xf4dfb2,.12,.39), key(0xf5e8d2,.14,.4);
 V c(0,1.2,.872);
 push();move(c);
 box(V(0,.061,0),V(1.884,.116,.673),bezel,.046);
 box(V(0,.115,-.021),V(1.812,.056,.584),carbon,.015);
 for(int column=0;column<15;column++)for(int row=0;row<5;row++){
   if(row==0&&column>=3&&column<=10)continue;
   bool action=column==0||column==14;
   float press=.008f*cosf(k.phase*3.f+column*.9f+row*1.7f);
   box(V((column-7)*.118,.153+press,(row-2)*.109-.011),V(.103,.065,.094),action?(column==14?jade:red):key,.017);
 }
 box(V(-.059,.154,-.229),V(.923,.062,.093),key,.019);
 for(int j=0;j<3;j++)box(V(.762-.047*j,.077,.335),V(.029,.029,.011),j==1?red:ice,.005);
 pop();
 for(int s:{-1,1}){
   float x=s*(.362f+.11f*sinf(k.phase-s*.731f)), y=1.581f+.048f*(1.f+s*sinf(k.phase*2.f));
   V wrist(x,y,.627+.102*sinf(k.phase*.5f-s*.244f));
   push();move(k.base);rz(k.tilt);ry(k.turnY);rx(k.lean);
   arm(s,k.local(wrist),.04,k,p);
   pop();
   push();move(wrist);ry(-s*.16);
   box(V(),V(.306,.174,.272),carbon,.068);
   box(V(0,.052,0),V(.289,.113,.254),ivory,.048);
   for(int j=0;j<4;j++) {
     float hit=.5f+.5f*sinf(k.phase*2.71f+s*j*1.822f);
     V knuckle(s*(j-1.5f)*.074,.012,.093);
     V middle=knuckle+V(0,-.061f,.102f+.047f*cosf(k.phase+j*1.03f));
     V tip=middle+V(0,1.415f+.084f*hit-wrist.y-middle.y,.068f);
     rod(knuckle,middle,.032,black);
     rod(middle,tip,.033,ivory);
     ball(middle,.038,brass);ball(tip,.035,brass);
   }
   ball(V(-s*.147,-.049,.104),V(.064,.071,.104),ivory);
   pop();
 }
}
inline void musician(int id,int action) {
 Motion k(id,action);
 Paint p(id);
 legs(k,p);
 push();move(k.base);rz(k.tilt);ry(k.turnY);rx(k.lean);
 jacket(k,p);
 helm(k,p);
 if(action==6||action==7){
   gown(k);
   p.shell=M(0x23213b,.12,.46);
   p.accent=plum;
 }
 if(action==7) { /* typing in stage space below */ }
 else if(action>=3)guestPose(k,p);
 else if(id==0)guitarist(k,p);
 else if(id==1)fiddler(k,p);
 pop();
 if(action==7)keyboard(k,p);
 if(id==0&&action<2)microphone(k);
 if(id==2&&action<3)percussion(k,p);
}
} // namespace houseband
inline void band(int id,int action=0) { houseband::musician(id,action); }
