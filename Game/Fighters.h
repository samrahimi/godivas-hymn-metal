#pragma once
// The concert robots share one rig. The heel pistons, back lights and tool
// poses are for the game camera. All positions are in local musician space.
namespace Fighters {
using namespace houseband;
const M aqua(0x22ffc8,.13,.17,2.1), lemon(0xffcf1a,.14,.28,.17), duckOrange(0xff5010,.13,.28,.18),
        fizz(0xfff5d9,.14,.36,.29), beamBlue(0x43cfff,.17,.26,1.3), cobalt(0x1554bf,.34,.22),
        cherry(0xf92329,.34,.2,.12), heat(0xff3f16,.09,.26,2.2), beer(0xff8a05,.28,.21,.28);
V mouth(int gear){
 switch(gear){
  case 0: return V(1.59,2.96,1.03);
  case 1: return V(1.52,2.54,1.15);
  case 2: return V(2.143,2.114,1.053);
  case 3: return V(2.273,1.863,.941);
  case 4: return V(1.64,2.59,1.13);
  default:return V(1.57,2.61,.94);
 }
}
void torque(bool mini){
 // Open jaws, a lit ratchet and a socket ring at the opposite end.
 ring({0,-.822,0},.179,.07,silver);
 ring({0,-.822,0},.129,.025,honey);
 box({0,.151,0},{.239,1.62,.178},silver,.047);
 box({0,-.137,0},{.293,.717,.223},wine,.061);
 for(int i:{-1,1}){
  V heel(.289*i,1.124,0),toe(.294*i,1.509,0);
  crossbar({0,.839,0},heel,.278,.251,silver,.037);
  crossbar(heel-V(0,.084,0),toe,.227,.261,silver,.036);
  box({.288f*i,1.376,0},{.245,.162,.272},brass,.022);
  crossbar(heel+V(-.012*i,.075,.132),toe+V(-.012*i,-.028,.132),.058,.029,honey,.011);
  push();ry(i>0?0:PI);
  box({0,.536,.097},{.11,.554,.027},cobalt,.011);
  box({0,.536,.116},{.041,.39,.012},ice);
  House::disk({0,.864,.101},.189,.104,brass);
  House::disk({0,.864,.15},.136,.048,carbon);
  House::disk({0,.864,.179},.086,.024,ice);
  pop();
 }
 if(!mini)for(int i=0;i<6;i++)
   box(V(0,-.454+.117*i,0),V(.299,.058,.231),i%2?red:cherry,.026);
}
void bit(){
 box({},{.601,.601,.601},aqua,.065);
 for(int k=0;k<3;k++){
  push();if(k==1)ry(PI*.5);if(k==2)rx(PI*.5);
  for(int i:{-1,1}){
   box(V(0,0,.298*i),V(.386,.386,.029),cobalt,.014);
   box(V(0,0,.319*i),V(.217,.217,.016),ice,.008);
  }
  pop();
 }
}
void printer(float fire){
 // A tiny open-frame printer extrudes a translucent-looking data cube.
 for(int i:{-1,1}){
  box(V(0,.517*i,0),V(1.114,.218,.894),cobalt,.085);
  box(V(0,.414*i,0),V(1.05,.092,.831),carbon,.043);
  box(V(0,.371*i,0),V(.709,.041,.612),aqua,.018);
  for(int j:{-1,1}){
   V x(.433*i,0,.307*j);
   rod(x-V(0,.386,0),x+V(0,.386,0),.063,silver);
   rod(x-V(0,.414,0),x+V(0,.347,0),.072,brass);
   rod(x-V(0,.296,0),x+V(0,.296,0),.074,beamBlue);
   ball(x+V(0,.613,0),.069,brass);
  }
  push();ry(i>0?0:PI);
  box({0,-.518,.439},{.64,.174,.044},black,.022);
  label("CAD",{0,-.519,.467},.364,.136,ice,2);
  pop();
 }
 push();move(0,-.109+.111*fire,0);ry(.711+t*2);scale(.73-.33*fire);bit();pop();
 float nozzle=.16*sinf(12*t);
 box(V(nozzle,.706,0),V(.316,.206,.297),carbon,.044);
 cone(V(nozzle,.408,0),V(nozzle,.192,0),.191,.026,brass);
 rod(V(nozzle,.219,0),V(nozzle,.075,0),.026,ice);
}
void duck(bool small){
 // Rubbery bill, raised tail, painted eyes and a blue varsity cap.
 ball({0,-.091,0},{.467,.348,.537},lemon);
 ball({0,.312,.196},.379,lemon);
 cone({0,-.091,-.28},{0,.217,-.652},.262,.048,lemon);
 ball({0,.183,.553},{.266,.064,.176},duckOrange);
 ball({0,.241,.539},{.272,.081,.195},duckOrange);
 for(int s:{-1,1}){
  V q(.255*s,.373,.443);
  ball(q,.068,black);
  if(!small)ball(q+V(.029*s,.03,.042),.019,pearl);
  push();move(.392*s,-.03,-.084);rx(.28+.099*sinf(t*7));
  ball({},{.107,.189,.35},M(0xffaf11,.1,.26,.13));
  pop();
 }
 push();move(.013,.568,.132);rz(-.18);rx(-.167);
 ball({},{.291,.139,.286},cobalt);
 ball({0,.007,.203},{.306,.037,.189},cobalt);
 rod({0,.071,0},{0,.098,0},.232,brass);
 ball({0,.121,0},.069,heat);
 if(!small)varsityT({0,.102,.246},.129);
 pop();
}
void keg(bool small){
 // A ribbed brass tankard. Bubbles roll off the head on each lift.
 cone({0,-.434,0},{0,.429,0},.398,.441,beer);
 for(int i=0;i<10;i++){
  push();ry(i*TAU/10);
  box({0,0,.407},{.045,.754,.066},M(0xffca4b,.49,.2),.022);
  pop();
 }
 for(int i:{-1,1})House::flat(V(0,i*.399,0),i>0?.43:.415,.061,silver);
 ring({.428,-.03,0},.291,.076,brass);
 ball({0,.489,0},{.429,.139,.43},fizz);
 for(int i=0;i<9;i++){
  float a=i*TAU/9;
  ball(V(.331*sinf(a),.478+.048*sinf(t*6+i),.342*cosf(a)),.152-.025*(i%3),fizz);
 }
 if(!small)for(int i:{-1,1}){
  push();ry(i<0?PI:0);
  House::disk({0,0,.422},.267,.072,brass);
  House::disk({0,0,.466},.227,.044,wine);
  varsityT({0,0,.496},.351);
  for(int j=0;j<3;j++){
   float u=fract(t*1.16+j*.319+.104*i);
   ball(V(.344*i,.522+u*.628,.142*cosf(j*3.66)),.081*(1-u),honey);
  }
  pop();
 }
}
void note(M ink){
 ball({-.114,-.181,0},{.142,.106,.085},ink);
 ball({.178,-.126,0},{.142,.106,.085},ink);
 rod({-.012,-.17,0},{-.012,.203,0},.037,ink);
 rod({.277,-.13,0},{.277,.258,0},.037,ink);
 crossbar({-.04,.18,0},{.311,.24,0},.115,.079,ink,.022);
}
void projectile(int gear,float age,float size){
 push();scale(size);
 switch(gear){
  case 0: rz(16*age);ry(.49);scale(.292);move(0,-.231,0);torque(true);break;
  case 1: ry(9*age);rz(5*age);scale(.798);bit();break;
  case 2: rz(.326+.236*sinf(13*age));note(honey);ring({},.413,.024,heat);break;
  case 3:
   rz(15*age);
   for(int i=0;i<3;i++){
    rz(TAU/3);crossbar({-.372,0,0},{.372,0,0},.062,.071,rose);
   }
   ball({},.118,ice);ring({},.315,.031,rose);break;
  case 4: ry(PI+.644*sinf(9*age));rz(.337*cosf(15*age));scale(.899);duck(true);break;
  default: rx(7*age);rz(.51);scale(.85);keg(true);break;
 }
 pop();
}
void footwork(const Motion &k,const Paint &p,float run,float stride,float dash,float win){
 for(int s:{-1,1}){
  // The planted half of the stride travels back, recovering with a lifted toe.
  float gait=s*sinf(stride),lift=max(0.f,s*cosf(stride));
  float rise=run*.327*lift*lift+.054*win*(1+s*sinf(k.phase));
  V boot((.603-.234*run+.112*win)*s,rise,run*.515*gait+(1-run)*.156*s-.236*dash);
  V hip=k.world(V(s*.258,-.032,.007));
  V ankle=boot+V(0,.276,-.042);
  V knee=mix(hip,ankle,.524)+V(.091*s,.021+.094*run*lift,.14+.076*k.knees+.248*run*lift+.16*dash);
  ball(hip,.191,rubber);
  piston(hip,knee,lead,.168);
  rod(knee,ankle,.149,carbon);
  cone(mix(knee,ankle,.205f),ankle,.166,.206,p.accent);
  rod(mix(knee,ankle,.3),mix(knee,ankle,.458),.191,brass);
  ball(knee,.174,rubber);
  rod(knee-V(.186,0,0),knee+V(.186,0,0),.116,brass);
  box(knee+V(0,0,.13),{.292,.281,.19},p.shell,.072);
  box(knee+V(0,.017,.22),{.161,.045,.033},p.low,.015);
  push();move(boot);ry(s*(.306-.173*run));rx(.513*run*lift);
  box({0,.074,.086},{.515,.148,.81},rubber,.067);
  box({0,.126,.095},{.506,.08,.802},brass,.034);
  box({0,.206,.084},{.48,.235,.752},p.accent,.106);
  box({0,.219,.36},{.477,.201,.28},p.shell,.091);
  for(int i=0;i<2;i++)box(V(0,.29+.023*i,.201-.082*i),V(.417,.082,.049),carbon,.023);
  ball({0,.294,-.021},.211,p.accent);
  box({0,.21,-.289},{.341,.101,.066},carbon,.024);
  box({0,.21,-.323},{.249,.057,.036},p.light,.015);
  if(dash>.03f)cone({0,.21,-.326},V(0,.27,-.338-1.279*dash),.112*dash,.003,p.light);
  pop();
 }
}
void rearHelmet(const Motion &k,const Paint &p,float fire,float hurt){
 // Attach the rear instrument lights to the moving head, even while it nods.
 push();move(0,1.801f+.042f*cosf(k.phase-.92f)+.031f*k.held,.015f);
 float dart=.14f*sinf(k.time*.47f)+.07f*sinf(k.phase*.25f);
 float nod=.10f*cosf(k.phase-.51f)+.112f*k.accent+.03f*sinf(k.phase*2.f);
 ry(dart-k.turnY*.8f-.133f*k.sing*(k.id==0?1:-1));
 rz(-.48f*k.tilt+.089f*sinf(k.phase*.5f-.5f)-.16f*k.solo-.074f*k.held);
 rx(nod-.1f*k.sing-.32f*k.held+.087f*k.solo-.045f);
 if(k.id==1)scale(.96,1.02,.98);
 if(k.id==2)scale(1.025,.94,.975);
 move(0,.008,-.568);ry(PI);
 M led=hurt>.15?heat:p.light;
 box({},{1.077,.573,.151},brass,.074);
 box({0,0,.047},{1.023,.516,.139},p.low,.068);
 box({0,0,.107},{.936,.448,.078},glass,.038);
 if(k.id==0)terminal({0,.02,.155},.218,led);
 else if(k.id==1){
  for(int i:{-1,1}){
   ball(V(.081*i,.067,.164),V(.109,.102,.033),led);
   crossbar(V(.132*i,.021,.158),V(0,-.121,.158),.127,.052,led,.025);
  }
 }else for(int i=-3;i<=3;i++)
  box(V(.084*i,0,.153),V(.059,.086+.23*fabsf(sinf(k.phase+i*.771)),.059),led,.02);
 for(int i:{-1,1}){
  for(int j=-1;j<=1;j++)box(V(.388*i,.101*j,.153),V(.042,.064,.048),fire>.16?led:brass,.014);
  box(V(.568*i,-.066,-.028),V(.062,.266,.12),p.accent,.03);
 }
 pop();
}
// The larger instruments retain the animated finger contacts. Bright inlays
// on their backs let the player read the equipment from the arena camera.
void powerChord(const Motion &k,const Paint &p,float fire,float win){
 const float z=1.284;
 float a=.245f+.069f*sinf(k.phase*.25f)+.032f*cosf(k.phase)+.14f*fire+.213f*win;
 V c(-.133,.275+.079*sinf(k.phase)+.08*fire,.735);
 auto pt=[&](float x,float y,float d){return c+turn(V(x*z,y*z,d*z),a);};
 float low=k.world(pt(-1.04,-.503,.114)).y;
 c.y+=1.126f*max(0.f,.302f-low);
 crossbar(V(.468,.992,.244),pt(.674,.041,-.042),.119,.048,black,.022);
 crossbar(V(-.441,.969,.174),pt(-.72,.398,0),.121,.066,carbon,.034);
 push();move(c);rz(a);scale(z);flyingV();
 for(int i:{-1,1}){
  crossbar(V(-1.033,.496*i,-.099),V(.137,0,-.099),.116,.024,cherry);
  crossbar(V(-1.031,.496*i,-.113),V(.137,0,-.113),.042,.018,honey);
  crossbar(V(1.821,0,-.044),V(2.257,.134*i,-.044),.123,.02,cherry);
 }
 box({1.053,0,-.044},{1.711,.165,.033},wine,.016);
 box({1.053,0,-.058},{1.711,.059,.036},heat,.017);
 pop();
 float fret=.922f+.147f*sinf(k.phase*.25f+1.46f)+.084f*sinf(k.phase*.5f+.31f)+.087f*fire;
 V chords=pt(fret,-.121,.08);
 arm(1,chords,.31,k,p);
 hand(chords,1,a,0,.531,FRETS,k,p);
 for(int j=0;j<4;j++){
  float x=fret+(j-1.5f)*.053;
  V pad=pt(x,.059+.014*sinf(k.phase*2+j*1.21),.214);
  rod(pt(x,-.069,.17),pad,.033,ivory);ball(pad,.037,brass);
 }
 float sweep=sinf(k.phase+.13f);
 V strike=pt(-.267f+.057f*sinf(k.phase-.6f),.214f*sweep+.053f*sinf(k.phase*2.f),.372);
 V salute(-1.134,2.029+.111*sweep,.313);
 V target=mix(strike,salute,win)+V(-.472,.096,.23)*sinf(PI*win);
 V elbow=c+(pickingElbow(k,c,a,strike,0)-c)*z;
 elbow=mix(elbow,relaxedElbow(-1,target,0,k),smooth(.31,.96,win));
 linkedArm(-1,elbow,target,p);
 hand(target,-1,mix(a-1.15f-.33f*sweep,.135f,win),.185,.055-.185*win,win>.45?HORNS:PICK,k,p);
 if(win<.45){
  V heel=target+turn(V(.076,-.017,-.041),a);
  V tip=target+turn(V(.157,-.032,-.214),a);
  cone(heel,tip,.072,.009,jade);
 }
 if(fire>.06f)for(int i=0;i<2;i++){
  push();move(1.987+i*.244,.982+.301*i+(1-fire)*.717,.68);
  rz(.33*cosf(k.phase+i));scale(fire*(i?.373:.536));note(i?heat:honey);pop();
 }
}
void volt(const Motion &k,const Paint &p,float fire,float win){
 const float z=1.387;
 float a=-.311f-.098f*sinf(k.phase*.25f-.8f)+.184f*fire+.211*win;
 V c(.597,1.016+.038*sinf(k.phase),.758);
 auto pt=[&](float x,float y,float d){return c+turn(V(x*z,y*z,d*z),a);};
 push();move(c);rz(a);scale(z);fiddle();
 rod({.25,0,-.011},{1.411,0,.011},.064,violet);
 rod({.342,0,-.048},{1.42,0,-.014},.029,rose);
 ring({1.414,0,-.035},.087,.029,rose);
 pop();
 float fret=.676f+.067f*sinf(k.phase-.5f)+.045f*sinf(k.phase*2.f+.34f);
 V chords=pt(fret,-.093,.071);
 arm(1,chords,.31,k,p);hand(chords,1,a,-.187,.565,FRETS,k,p);
 for(int i=0;i<4;i++){
  float x=fret+(i-1.5f)*.052f;
  V pad=pt(x,.036+.024*sinf(k.phase*2+i*1.21),.191);
  rod(pt(x,-.075,.145),pad,.03,ivory);ball(pad,.033,brass);
 }
 float arc=a+PI*.5f-.335f+.046f*sinf(k.phase);
 float speed=.471f*sinf(k.phase-.48f)+.173f*sinf(k.phase*2.f+.122f);
 V dir(cosf(arc),sinf(arc),0);
 V handle=pt(.068,0,.227)-dir*(1.082f+speed);
 handle=mix(handle,V(-1.222,1.225+.14*sinf(k.phase*.25),.603),win);
 arc=mix(arc,1.942f+.201f*sinf(k.phase*.5f),win);
 arm(-1,handle,.15,k,p);
 hand(handle,-1,arc-1.44f,-.056,.041,BOW,k,p);
 push();move(handle);rz(arc);
 box({1.093,0,0},{2.626,.042,.047},bone,.019);
 crossbar({-.211,0,.107},{2.352,0,.067},.067,.062,violet,.029);
 rod({-.191,0,.163},{2.345,0,.109},.033+.017*fire,rose);
 for(int i=0;i<2;i++){
  V edge(i?2.356:-.166,0,.053);
  box(edge,{.169,.081,.164},brass,.034);
  ball(edge+V(0,0,.082),.065,i?ice:rose);
 }
 box({-.12,0,.05},{.28,.092,.111},black,.035);
 pop();
}
void kit(const Motion &k,const Paint &p,int gear,float fire,float run,float stride,float win){
 if(gear==2){powerChord(k,p,fire,win);return;}
 if(gear==3){volt(k,p,fire,win);return;}
 V swing(-.915-.139*fire,.407+.199*fire+.09*sinf(k.phase),.461+.173*run*sinf(stride));
 V up(-1.031,1.951+.109*sinf(k.phase),.38);
 V other=mix(swing,up,win);
 arm(-1,other,.17,k,p);
 hand(other,-1,.39,.19,.133,win>.37?HORNS:fire>.573?POINT:CLOSED,k,p);
 float thrust=fire*fire;
 V wrist(1.283+.16*win-.079*thrust,.743+.073*sinf(k.phase)+.68*win+.102*fire,.393+.421*thrust);
 arm(1,wrist,.119,k,p);
 hand(wrist,1,-.16,.028,.071,CLOSED,k,p);
 push();move(wrist);rz(-.167-.052*sinf(k.phase)-.174*fire);rx(.074+.282*thrust);
 if(gear==0){
  ry(.098+.193*sinf(k.time));move(0,0,.068);torque(false);
 }else{
  rod({0,-.188,.071},{0,.299,.071},.089,rubber);
  rod({0,-.227,.071},{0,-.164,.071},.107,brass);
  rod({0,.17,.071},{0,.292,.071},.129,brass);
  if(gear==1){move(0,.771,.071);ry(.32);scale(.85);printer(fire);}
  else if(gear==4){move(0,.665,.085);ry(.46+.247*sinf(k.phase));rx(-.3);duck(false);}
  else {move(0,.672,.069);rx(-.221);keg(false);}
 }
 pop();
}
void draw(int hero,int gear,float run,float stride,float fire,float dash,float hurt,float win){
 run=sat(run);fire=sat(fire);dash=sat(dash);hurt=sat(hurt);win=sat(win);
 Motion k(hero,win>.56?1:3);
 Paint p(hero);
 float bounce=.039f*cosf(k.phase-.62f),power=hero==2?.76f:1.f;
 k.intro=0;k.solo=0;
 k.knees=.5f+.5f*cosf(k.phase);
 k.held=win;
 k.opening=.544f*fire+win*.391;
 k.sing=k.opening;
 k.phase+=.294f*fire;
 k.accent=.205f*k.accent+.318f*fire;
 k.tilt=power*(.058f*k.swagger-.051f*run*sinf(stride)-.097f*fire+.167f*hurt);
 k.turnY=.16f+.079f*cosf(k.phase*.25f)-.113f*fire+.118f*run*cosf(stride);
 k.lean=.051f+.237f*run+.285f*dash-.128f*fire-.187f*win-.207f*hurt;
 k.base=V(.078*power*k.swagger+.069*run*sinf(stride),
          1.142+bounce*power-.087*run*cosf(2*stride)-.153*dash-.194*hurt+.137*win,.014);
 push();
 if(dash>.035)move(0,.129*dash,0);
 footwork(k,p,run,stride,dash,win);
 push();move(k.base);rz(k.tilt);ry(k.turnY);rx(k.lean);
 jacket(k,p);helm(k,p);rearHelmet(k,p,fire,hurt);
 kit(k,p,gear,fire,run,stride,win);
 pop();pop();
}
} // namespace Fighters
