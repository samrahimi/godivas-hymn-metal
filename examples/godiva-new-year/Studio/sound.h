#pragma once
// The FOH engineer. Panels, console and headphones are built from the same
// mechanical components as the band, in a separate enamel colour scheme.
namespace Mixer {
using houseband::crossbar,houseband::starscrew,houseband::piston;
using House::beat,House::disk,House::flat,House::emit,House::ease,House::ramp;
const M ink(0x090b18,.17,.33),rubber(0x1a1624,.08,.64),steel(0x39364c,.75,.3),
 chrome(0xd1d9e1,.82,.18),gold(0xf4b552,.77,.21),copper(0x9b4423,.68,.24),
 saffron(0xff9812,.27,.215),poppy(0xed411b,.3,.23),dark(0x182039,.4,.27),
 ivory(0xffeac3,.24,.28),port(0x6e1123,.39,.26),rose(0xf51c38,.22,.23,.26),
 petrol(0x13384a,.41,.31),jade(0x0cc5ab,.39,.24),sky(0x3e92ed,.39,.24);
const M hot=emit(0xff2112,2.01),amber=emit(0xff9c1c,1.82),cool=emit(0x35e2ff,1.74),
 mint=emit(0x5dffb4,1.89),blush=emit(0xff4074,1.96);
void cable(V a,V p,V q,V z,float thickness,M material,int segments=18){
 V old=a;
 for(int i=1;i<=segments;i++){
  float f=float(i)/segments,g=1-f;
  V pt=a*(g*g*g)+p*(3*g*g*f)+q*(3*g*f*f)+z*(f*f*f);
  rod(pt,old,thickness,material);ball(pt,thickness,material);old=pt;
 }
}
// Seven scan lines per glyph. Individual lenses are inset in a red broadcast
// lightbox; the two readouts use different diode pitches.
void screen(bool back,float power){
 const int letters[][7]={
  {14,17,17,17,17,17,14}, // O
  {17,25,25,21,19,19,17}, // N
  {14,17,17,31,17,17,17}, // A
  {31,4,4,4,4,4,31},       // I
  {30,17,17,30,20,18,17}, // R
  {17,18,20,24,20,18,17}, // K
  {15,16,16,14,1,1,30},   // S
  {17,17,17,31,17,17,17}, // H
  {31,16,16,30,16,16,31}  // E
 };
 int message[8]={0,1,2,3,4};
 if(back){int g[8]={5,3,6,6,7,8,4,8};std::copy(g,g+8,message);}
 int n=back?8:5,cols=n*6+2;
 float W=back?1.878:1.691,H=back?.59:.625;
 box({},V(W+.104,H+.109,.151),ink,.075);
 box(V(0,0,.066),V(W+.063,H+.058,.092),gold,.042);
 box(V(0,0,.116),V(W,H,.059),port,.025);
 box(V(0,0,.141),V(W-.056,H-.058,.041),M(0xb70716,.17,.31,.41*power),.02);
 for(int s:{-1,1}){
  for(int j:{-1,1})starscrew(V(s*(W*.5-.036),j*(H*.5-.045),.159),.019);
  box(V(0,s*(H*.5-.061),.163),V(W-.152,.019,.014),hot,.006);
 }
 float dx=(W-.192f)/cols,dy=(H-.214f)/7;
 for(int k=0;k<n;k++)for(int j=0;j<7;j++)for(int i=0;i<5;i++){
  int pos=k*6+(k>=(back?4:2)?3:0)+i;
  V p((pos-(cols-1)*.5f)*dx,(3-j)*dy,.172);
  bool lit=letters[message[k]][j]&(16>>i);
  M lamp=lit?emit(0xfff3d2,power*(1.92+.16*beat(.5,k))):port;
  box(p,V(dx*(lit?.919:.694),dy*(lit?.922:.69),.016),lamp,.006);
 }
}
struct Pose{
 bool rear;
 float pivot,bow,nod,listen,throb,gesture;
 V pelvis;
 Pose(bool r):rear(r){
  throb=.5+.5*beat(1,-.74);
  pivot=r?ease(157.498,157.973):0;
  bow=r?ease(157.734,158.126):0;
  gesture=r?ease(157.48,157.71):0;
  nod=.071*beat(1)+.038*beat(2)+.05*kick;
  listen=r?1-gesture:ease(104.896,105.45);
  pelvis=V((.079+.073*bow)*beat(.5),1.207+.056*throb-.107*bow+.145*sin(PI*pivot),-.046+.242*bow);
 }
};
float fader(int i){
 if(abs(i)==5)return .247+.221*beat(.5,.12*i)+.031*beat(1,1.3*i);
 return .189+.224*beat(.5,i*.26)+.06*sin(i*2.41);
}
void neonHeart(float size,M color){
 push();scale(size);
 for(int j:{-1,1})
  cable(V(0,.287,0),V(.485*j,1.51,0),V(1.769*j,.343,0),V(0,-.91,0),.114,color,17);
 pop();
}
void helmet(const Pose& z){
 push();move(0,1.927+.029*beat(),.035);
 rz(-.069*beat(.5,.91)-.103*z.listen);
 ry(-.16*beat(.25,.9)-.125*z.listen);
 rx(z.nod+.242*(1-z.listen)-.059*z.listen-.515*z.bow);
 // A glossy green oscilloscope face, under a backwards crew cap.
 box(V(),V(1.69,1.17,1.217),dark,.38);
 box(V(0,-.026,.27),V(1.637,1.066,.81),saffron,.286);
 box(V(0,-.013,.416),V(1.546,.988,.582),gold,.263);
 box(V(0,-.033,.5),V(1.443,.894,.526),ink,.218);
 box(V(0,-.023,.605),V(1.373,.799,.357),M(0x062028,.36,.172),.173);
 for(int j:{-1,1}){
  push();move(j*.303,.048,.778);rz(-j*(.247+.081*beat(.5)));
  float wink=j<0?houseband::window(105.717,105.92,.061):0;
  box(V(),V(.174,.263-.192*wink,.079),mint,.038);
  box(V(0,.206,.016),V(.354,.074,.063),mint,.031);
  pop();
  for(int i=0;i<3;i++){
   box(V(j*(.409+.056*i),-.131,.784),V(.028,.053,.018),amber,.008);
  }
 }
 for(int i=-5;i<=5;i++){
  float m=i*.2,y=-.265+.108*m*m+.041*z.listen*m;
  box(V(.053*i,y,.786),V(.045,.047,.029),mint,.013);
 }
 box(V(0,-.512,.31),V(.854,.205,.616),steel,.095);
 for(int j=-4;j<=4;j++)box(V(.062*j,-.532,.61),V(.023,.066,.04),ink,.012);
 // Cap seam, visor and snap adjusters.
 ball(V(0,.499,-.017),V(.887,.346,.659),saffron);
 box(V(0,.429,-.405),V(1.634,.131,1.45),ink,.061);
 box(V(0,.467,-.437),V(1.692,.114,1.4),saffron,.055);
 ball(V(0,.392,.558),V(.292,.227,.073),ink);
 box(V(0,.386,.641),V(.874,.106,.083),saffron,.043);
 for(int j=-3;j<=3;j++)disk(V(.083*j,.386,.689),.027,.021,ink);
 for(int j:{-1,1}){
  box(V(.677*j,.361,.364),V(.262,.105,.322),saffron,.049);
  box(V(.6*j,.42,.451),V(.058,.156,.187),saffron,.027);
 }
 for(int i=0;i<18;i++){
  float a=PI*i/18,beta=PI*(i+1)/18;
  V a1(.954*cosf(a),.935*sinf(a),.07),a2(.954*cosf(beta),.935*sinf(beta),.07);
  crossbar(a1,a2,.163,.259,ink,.038);
  crossbar(a1+V(0,0,.139),a2+V(0,0,.139),.059,.033,gold,.013);
 }
 for(int j:{-1,1}){
  push();move(j*.793,.023,.025);ry(j*PI*.5f);
  disk(V(),.481,.29,rubber);
  disk(V(0,0,.087),.478,.19,steel);
  disk(V(0,0,.191),.446,.123,saffron);
  disk(V(0,0,.275),.345,.108,ink);
  ring(V(0,0,.304),.368,.039,gold);
  ring(V(0,0,.327),.304,.019,mint);
  for(int k=-3;k<=3;k++)box(V(k*.064,0,.344),V(.043,.086+(.269-.044*abs(k))*(.5+.5*beat(2,k*.7)),.034),amber,.014);
  pop();
  box(V(j*.931,.131,.423),V(.182,.593,.127),dark,.052);
  box(V(j*.931,.205,.493),V(.109,.184,.036),gold,.017);
  starscrew(V(j*.931,-.034,.496),.063);
 }
 // Flexible talkback stalk and foam capsule.
 cable(V(.99,-.112,.433),V(1.11,-.255,.784),V(.709,-.34,.846),V(.489,-.291,.91),.034,steel,13);
 ball(V(.456,-.29,.913),V(.138,.086,.083),rubber);
 ball(V(.467,-.267,.987),.025,hot);
 cable(V(.986,-.31,-.141),V(1.581,-1.29,-.23),V(1.333,-1.023,-.801),V(.638,-1.12,-.464),.034,rubber,22);
 cable(V(.986,-.313,-.141),V(1.496,-1.269,-.212),V(1.194,-1.11,-.827),V(.638,-1.117,-.464),.015,amber,22);
 pop();
}
void technician(const Pose& z){
 push();move(z.pelvis);
 float swivel=z.pivot*PI+.111*beat(.5)*z.bow+.109*(1-z.pivot);
 float lean=.052*beat(.5)+.064*z.bow*beat();
 ry(swivel);
 // The belt remains level when the torso folds at the powered hinge.
 for(int j:{-1,1}){
  float lift=(.109+.088*j)*sinf(PI*z.pivot);
  V hip(.384*j,-.064,0),boot(.678*j,lift-z.pelvis.y,-z.bow*.054),ankle=boot+V(0,.32,-.025);
  V knee=mix(hip,ankle,.49)+V(j*.048,.098*lift,.137+.123*z.bow+.061*z.throb);
  piston(hip,knee,saffron,.215);
  piston(knee,ankle,steel,.197);
  ball(knee,.226,rubber);
  rod(knee+V(-.242,0,0),knee+V(.242,0,0),.155,gold);
  box(knee+V(0,0,.126),V(.351,.33,.195),poppy,.077);
  push();move(boot);ry(j*.232);
  box(V(0,.115,.031),V(.656,.215,.984),rubber,.092);
  box(V(0,.207,.051),V(.634,.094,.964),gold,.045);
  box(V(0,.292,.045),V(.594,.239,.947),steel,.115);
  box(V(0,.279,.297),V(.601,.25,.488),saffron,.122);
  for(int k=0;k<3;k++)box(V(0,.399,.077+k*.084),V(.518,.056,.038),rubber,.016);
  for(int k=0;k<5;k++)box(V(0,.089,k*.18-.332),V(.675,.079,.123),ink,.028);
  pop();
 }
 push();rz(lean);
 box(V(0,-.006,-.055),V(1.738,.662,1.001),dark,.19);
 box(V(0,.151,.005),V(1.81,.163,1.009),ink,.066);
 box(V(0,.132,.492),V(.382,.221,.074),gold,.028);
 box(V(0,.132,.531),V(.268,.124,.019),steel,.011);
 for(int j:{-1,1}){
  ball(V(.791*j,.021,-.115),V(.196,.262,.368),saffron);
  box(V(.56*j,.152,.499),V(.169,.202,.106),gold,.029);
  for(int k=0;k<3;k++)box(V(.565*j,.102+k*.051,.557),V(.098,.021,.014),ink,.006);
 }
 push();move(0,.012,-.562);ry(PI);rx(-.178*z.bow);screen(true,ease(157.743,157.924));pop();
 // Guard and logo on the back of the hip servo.
 push();move(0,.316,-.431);ry(PI);rx(-.101);
 disk({},.381,.134,steel);disk(V(0,0,.082),.327,.121,copper);
 disk(V(0,0,.137),.255,.061,ink);
 ring(V(0,0,.134),.297,.024,gold);
 for(int j=-2;j<=2;j++)starscrew(V(.297*sin(j*.646),.297*cos(j*.646),.159),.021);
 push();move(0,.096,.197);neonHeart(.115,blush);pop();pop();
 // Rotating backplate, accordion spine and utility jacket.
 float bend=1.31*z.bow+.073*(1-z.pivot)+.03*beat();
 move(0,.229,0);rx(bend);move(0,-.229,0);
 rod(V(0,.106,0),V(0,.658,0),.421,steel);
 for(int i=0;i<4;i++)rod(V(0,.182+i*.101,0),V(0,.24+i*.101,0),.463,i==2?gold:ink);
 box(V(0,.799,0),V(1.65,.927,.856),saffron,.216);
 box(V(0,.835,-.24),V(1.532,.726,.597),dark,.155);
 box(V(0,.809,-.482),V(1.03,.506,.213),ink,.097);
 for(int i=-2;i<=2;i++)box(V(0,.821+.078*i,-.592),V(.832,.033,.039),i==0?amber:steel,.015);
 for(int j:{-1,1}){
  crossbar(V(j*.67,1.228,.243),V(j*.46,.423,.35),.211,.177,dark,.059);
  ball(V(j*.851,1.008,0),.264,rubber);
  box(V(j*.627,1.131,.405),V(.133,.11,.085),ivory,.029);
  for(int k=0;k<3;k++)box(V(.891*j,.641+.119*k,.051),V(.229,.063,.396),k==1?ivory:steel,.023);
 }
 rod(V(0,1.092,0),V(0,1.622,0),.283,ink);
 rod(V(0,1.225,0),V(0,1.291,0),.414,gold);
 push();move(0,.786,.426);screen(false,1);pop();
 helmet(z);
 for(int j:{-1,1}){
  V shoulder(j*.937,.968,.038);
  V elbow(j*1.357,.518+.07*beat(1,j),.511);
  float touch=j<0?z.listen:0;
  // Lock the fingertips to the slider in board space while the body dances.
  V grip=V(0,1.083,1.61)+houseband::pitch(V(j*1.255,.361,fader(j*5)-.319),.142);
  V hinge(0,.229,0);
  V target=hinge+houseband::pitch(houseband::turn(houseband::yaw(grip-z.pelvis,-swivel),-lean)-hinge,-bend);
  V ear(-1.222,1.819,.414);
  target=mix(target,ear,touch);
  elbow=mix(elbow,V(-1.622,1.081,.482),touch);
  if(z.rear){
    target=mix(V(1.141,.418,.618),ear,j<0?1.f:0.f);
    target=mix(target,V(j*(1.467+.31*z.bow),.327+.111*beat(1,j),1.189+.062*beat(1,j)-.315*z.bow),z.gesture);
    elbow=mix(elbow,V(j*1.532,.661,.456),z.gesture);
  }
  piston(shoulder,elbow,saffron,.16);
  ball(shoulder,.232,saffron);starscrew(shoulder+V(0,0,.214),.067);
  ball(elbow,.187,rubber);
  rod(elbow-V(.17,0,0),elbow+V(.17,0,0),.132,gold);
  rod(elbow,target,.124,chrome);
  cone(mix(elbow,target,.127),mix(elbow,target,.764),.163,.207,steel);
  rod(mix(elbow,target,.627),mix(elbow,target,.714),.201,poppy);
  rod(mix(elbow,target,.752),mix(elbow,target,.801),.207,gold);
  push();move(target);
  if(!z.rear){
   rx(-bend*(1-touch));rz(-lean*(1-touch));ry(-swivel*(1-touch));
   rx(.142*(1-touch));
  }else{
   rz((.052*beat(.5)-.079*j)*(1-touch));rx(.323*(1-touch));ry(.185*j*(1-touch));
  }
  ry(1.889*touch);rx(-1.401*touch);
  box(V(),V(.391,.231,.394),rubber,.099);
  box(V(0,.088,0),V(.329,.121,.316),saffron,.051);
  for(int i=0;i<4;i++){
    float x=(i-1.5)*.084;
    V p(x,-.027,.148),q(x,-.043,.277),e(x,-.197+.007*beat(2,i),.319);
    rod(p,q,.043,ivory);ball(q,.043,gold);rod(q,e,.042,ivory);ball(e,.042,steel);
  }
  ball(V(-.185*j,.021,.127),V(.084,.087,.139),ivory);
  pop();
 }
 pop();pop();
}
// Real needles, motorized faders, cue buttons and multichannel level bars.
void meter(int j){
 push();move(j*2.299,0,-.758);rx(-.31);
 box(V(0,.182,0),V(1.127,.636,.301),steel,.075);
 box(V(0,.19,.122),V(1.031,.536,.124),gold,.058);
 box(V(0,.19,.171),V(.954,.46,.089),M(0xffd992,.08,.33,.596),.042);
 for(int k=-7;k<=7;k++){
  float a=k*.133;
  V dir(sinf(a),cosf(a),0);
  rod(V(0,-.066,.226)+dir*(.413-.036*(k%3==0)),V(0,-.066,.226)+dir*.453,.009,k>3?rose:dark);
 }
 float a=.11+.61*kick+.196*beat(1,j*.51);
 V start(0,.021,.236);
 rod(start,start+V(.335*sinf(a),.335*cosf(a),0),.013,port);
 disk(start,.067,.068,ink);
 pop();
}
void console(){
 for(int j:{-1,1}){
  box(V(j*2.682,.523,1.57),V(.54,1.046,1.516),petrol,.081);
  for(int k=0;k<3;k++)box(V(j*2.682,.23+k*.231,1.57),V(.567,.056,1.55),gold,.026);
 }
 push();move(0,1.083,1.61);rx(.142);
 box(V(0,-.168,0),V(6.53,.338,1.971),steel,.107);
 box(V(0,-.046,0),V(6.21,.098,1.83),ink,.048);
 box(V(0,-.141,.988),V(6.342,.062,.048),gold,.021);
 for(int j:{-1,1}){
  box(V(j*3.173,-.062,0),V(.213,.426,2.016),M(0x86372a,.129,.33),.079);
  box(V(j*3.039,.022,.036),V(.052,.051,1.898),gold,.019);
  meter(j);
 }
 for(int i=-11;i<=11;i++){
  float x=i*.251;
  M active=(abs(i)>8?rose:(abs(i)>5?saffron:(abs(i)>2?jade:sky)));
  box(V(x,.012,.183),V(.239,.027,1.421),steel,.013);
  for(int j=0;j<2;j++){
   float z=-.411+.186*j;
   rod(V(x,.018,z),V(x,.119,z),.075,rubber);
   rod(V(x,.089,z),V(x,.157,z),.074,j?active:ivory);
   rod(V(x,.157,z),V(x+.044*sin(i*2+j),.157,z+.044*cos(i*2+j)),.01,ink);
  }
  box(V(x,.037,.221),V(.043,.023,.626),ink,.009);
  for(int n=0;n<8;n++)box(V(x-.067,.034,-.09+n*.086),V(n%3?.044:.072,.015,.014),chrome);
  float y=fader(i);
  box(V(x,.073,y),V(.189,.108,.139),active,.033);
  box(V(x,.123,y),V(.18,.018,.036),ivory,.007);
  for(int n=0;n<2;n++)box(V(x,.047,.677+.136*n),V(.177,.071,.102),beat(1,i*(n+1))>-.08?(n?cool:hot):ink,.029);
 }
 box(V(0,.107,-.72),V(3.36,.294,.338),petrol,.068);
 box(V(0,.139,-.552),V(3.258,.241,.096),ink,.023);
 for(int i=0;i<55;i++){
  float x=(i-27)*.057;
  float h=.029+(.5+.5*beat(2,i*.896))*(.121+.053*kick);
  box(V(x,.14,-.498),V(.036,h,.019),i%11<9?mint:amber,.009);
 }
 for(int j:{-1,1}){
  for(int n=0;n<3;n++){
   float x=j*(2.16+.27*n);
   disk(V(x,-.145,1.025),.088,.1,rubber);
   disk(V(x,-.145,1.093),.067,.067,gold);
   cable(V(x,-.145,1.121),V(x+j*.12,-.13+.076*n,1.55),V(x+j*(1.14+.22*n),-1.693,1.459),V(j*3.556,-.454,-.539),.025,n==0?poppy:n==1?ink:jade,20);
  }
 }
 pop();
}
void booth(){
 House::turntable(false,false);
 box(V(0,3.48,-6.06),V(37,21,.55),petrol);
 for(int i=-19;i<=19;i++){
  push();move(i*.826,0,-5.73);
  box(V(0,3.9,0),V(.81,16,.63),dark,.19);
  for(int k=0;k<12;k++){
    float y=.399+.326*k;
    float on=.5+.5*beat(.73,i*.47);
    bool lit=k<2+6*on+3*kick;
    box(V(0,y,.319),V(.657,.177,.063),lit?emit(k<6?0x01d5c9:(k<8?0xf59f1a:0xf42141),.42):ink,.029);
  }
  pop();
 }
 for(int j:{-1,1}){
  push();move(j*3.853,.02,-1.903);ry(-j*.245);House::soundCab(4.26,2.09);pop();
  House::emitter(V(j*2.049,.012,-2.614),V(j*(.063+.215*beat(.143)),1,.094),0xfa2061,.542,.084);
  House::emitter(V(j*5.16,.012,-4.063),V(-j*(.54+.134*beat(.328)),1,.126),0x03e1ff,.683,.104);
  for(int i=0;i<3;i++)box(V(j*(6.28+i*.39),3.1,-3.92),V(.142,9,.181),i==1?cool:gold,.061);
 }
}
void burst(const Pose& z){
 if(t<157.89)return;
 for(int i=0;i<6;i++){
  float f=(t-157.89)-.117*(i/2);
  if(f<0||f>.84)continue;
  int s=i%2?1:-1;
  float size=i<2?.116f:(i<4?.171f:.096f);
  float x=.763f+(i/2)*.067f+f*(i<2?.48f:(i<4?1.127f:1.877f));
  V p(s*x,1.389+.05*rand1(i)+(2.415-.53*(i/2)+.127*rand1(i+34))*f-1.68*f*f,.549-.129*rand1(i));
  push();move(p);rz(-.39*s+.196*beat(.75,i));
  neonHeart(size*sin(PI*f/.84),i%3==0?hot:blush);
  pop();
 }
}
}
void soundGuy(bool reveal){
 using namespace Mixer;
 Pose z(reveal);
 House::concertColors(1);
 cam.haze=.042;cam.glow=.075;cam.dof=1.22;
 if(!reveal){
  float f=ramp(104.76,106.64),lift=ease(104.67,105.72);
  camera(V(-2.425+f*3.694,5.51-2.06*lift,6.539+.91*lift-.722*f),V(0,1.654+.748*lift,.981-.669*lift),33.62,-.095+.149*f);
 }else{
  float f=ease(157.675,158.193);
  camera(V(1.172-1.858*ease(157.42,158.68),2.726-1.173*f,7.12-3.67*f),V(0,2.041-.852*f,.46*f),34.74-.57*f,-.046+.122*f);
  cam.dof=1.42;
 }
 booth();
 technician(z);
 if(!reveal)console();else burst(z);
}
