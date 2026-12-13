#pragma once
// Two stunts from the Skule foundry and two passes through a barrel-organ pub.
namespace House {
namespace Brewhouse {
const M polished(0xf2e3cf,.82,.195),copper(0xbe5435,.65,.24),nickel(0xb4c8de,.86,.17),
    enamel(0xede1bd,.33,.24),blueSteel(0x1d314e,.67,.21),lacquer(0xb40921,.45,.26),
    crimson(0x73061b,.29,.3),lemon(0xffb61a,.35,.24),navy(0x0b2056,.36,.33),
    froth(0xfff2d7,.074,.38),beerGold(0xfc9c12,.49,.16,.31),amber(0xce5206,.45,.19,.28),
    bright(0xffbd1c,.22,.22,1.12),orange(0xff6026,.24,.28,.94),mint(0x65fedb,.18,.19,1.44);
float bump(float v){return sinf(PI*sat(v));}
float smack(float dt,float at){return dt>at?expf(-8*(dt-at)):0;}
void fastener(V p,float r=.048){
 disk(p,r,r*.67,polished);
 slat(p+V(0,0,r*.35),V(1.45*r,.26*r,.014),.63,piano,.002);
}
void lug(V p,float r=.205){
 disk(p,r,.09,gun);ring(p+V(0,0,.047),r*.836,r*.147,gold);
 fastener(p+V(0,0,.078),.58*r);
}
void sign40(V p,float w,float h,bool spent){
 push();move(p);
 box({},V(w,h,.177),gold,.083);
 box({0,0,.076},V(w-.102,h-.106,.148),piano,.063);
 const M text=spent?mint:ivory;
 label(spent?"0 BEERS":"40 BEERS",V(0,0,.157),w*.68,h*.617,text);
 for(int j:{-1,1}){
  float x=j*w*.422;
  if(spent){
   slat(V(x-.094*h,-.052*h,.189),V(.21*h,.09*h,.05),-.8,mint);
   slat(V(x+.065*h,.022*h,.19),V(.405*h,.09*h,.05),.91,mint);
  }else{
   disk(V(x,0,.166),.198*h,.062,brass);
   disk(V(x,0,.225),.143*h,.05,ruby);
   ball(V(x-.03,.041,.27),.057*h,ivory);
  }
  for(int n:{-1,1})fastener(V(.467*w*j,.29*h*n,.166));
 }
 pop();
}
void machineBase(float w,float d){
 box(V(0,.24,0),V(w,.47,d),iron,.145);
 box(V(0,.411,0),V(w+.12,.176,d+.08),brass,.066);
 box(V(0,.505,0),V(w-.078,.116,d-.067),nickel,.037);
 for(int j:{-1,1}){
  box(V(w*.25*j,.21,d*.5),V(w*.388,.045,.058),emit(colorB,1.44));
  for(int k=0;k<4;k++)fastener(V((.453-.028*k)*w*j,.21,d*.5+.023),.054);
 }
}
void inlay(V p,float w,float h,float gap){
 push();move(p);
 box({},V(w,h,.09),iron,.03);
 int n=int((w-h*.64)/(gap*2));
 for(int i=-n;i<=n;i++)slat(V(gap*i,0,.05),V(gap*.422,h*.92,.036),-.549,lemon,.008);
 pop();
}
// Each droplet follows a ballistic arc. A jet is stretched along its local tangent.
void spray(V origin,float dt,int id,float strength,int amount,bool glass){
 if(dt<=0||dt>1.37)return;
 for(int j=0;j<amount;j++){
  int n=id*9281+j*31;float f=dt-.14*rand1(n);
  if(f<=0)continue;
  float spin=rand1(n+492)*TAU,pow=.42+.58*rand1(n+11);
  V v=V((glass?4.2:0.)+6.7*cosf(spin),1.1+rand1(n+3)*10.4,3.1+4.1*sinf(spin))*pow*strength;
  V target=origin+v*f-V(0,7.6*f*f,0);
  if(target.y<.06||target.z>cam.pos.z-3.4)continue;
  float r=(.022+.051*rand1(n+24))*(1-smooth(.48,1.2,f));
  if(glass&&j%6==3){
   push();move(target);rz(n+f*13);rx(f*9);ry(n*.15+f*21);
   box({},V(r*1.5,r*3.26,.048),j%2?polished:beerGold,.014);pop();
  }else{
   M m=(j%6<2?froth:(j%8==4?bright:j%7?beerGold:ivory));
   if(j%4==0)tube(target,target-(v-V(0,15.2*f,0))*.027,r*.62,m);
   else ball(target,r,m);
  }
 }
}
// Individually formed embossed cans, crumpled by the four-window testing rig.
void lager(float crush,int n){
 float high=.995f-.779f*crush;
 float radius=.325+.053*crush;
 M paint=n%2?lacquer:navy;
 M foil=n%2?gold:polished;
 cone({0,0,0},{0,.074,0},.287,radius,nickel);
 cone(V(0,high-.1,0),V(0,high,0),radius,.28,polished);
 rod(V(0,.068,0),V(0,high-.098,0),radius,paint);
 flat(V(0,high-.014,0),.277,.022,polished);
 flat(V(0,.045,0),.316,.014,foil);
 flat(V(0,high-.092,0),radius,.011,foil);
 if(crush<.38f){
  push();move(0,high*.505,radius-.022);
  disk({},.245,.075,foil);
  disk({0,0,.042},.214,.031,n%2?crimson:blueSteel);
  varsityT({0,0,.062},.29);
  pop();
  for(int j:{-1,1}){
   flat(V(0,.471+j*.272,0),.325,.014,foil);
   flat(V(0,.471+j*.314,0),.325,.009,foil);
  }
  for(int j=0;j<5;j++){
   float a=2.16*rand1(n*644+j)-1.08;
   ball(V(.327*sinf(a),.16+.635*rand1(n*265+j),.327*cosf(a)),.014,polished);
  }
  push();move(.045,high+.004,0);scale(1,.27,.59);flat({},.121,.031,piano);pop();
 }else{
  for(int i=0;i<4;i++){
   push();move(0,(.204+.194*i)*high,0);
   rz(.13*sinf(n*7+i*4));
   flat({},radius+.034*cosf(n+i*2),.022,i%2?paint:foil);
   pop();
  }
 }
}
void beacon(V p,float k){
 push();move(p);
 rod({},{0,.108,0},.231,piano);
 cone({0,.105,0},{0,.441,0},.206,.153,emit(k>.001?0x2bffb6:0xff2409,1.35+.64*beat(2)));
 ball({0,.434,0},V(.156,.077,.156),k>.001?mint:ruby);
 flat({0,.153,0},.193,.026,gold);
 ry(t*14);
 box({0,.309,.179},{.045,.206,.035},ivory);
 pop();
}
void compression(float dt){
 // Cue the slam on the word 'beers'. The ram, every shelf and all four rows share one stroke.
 float advance=smooth(0,1,dt),wince=smack(dt,1.358);
 float wind=.51*bump((dt-.41f)/.54f);
 float C=smooth(.977,1.39,dt);
 float top=.569+(1.034-.779*C)*4;
 float plate=top+.076+wind+.17*wince;
 float az=mix(-.222f,.057f,advance)+.12*dt;
 float r=11.43+1.18*advance-.76*C;
 V watch(.16,3.27-.89*C,.08);
 camera(watch+V(sinf(az)*r,1.18+.46*advance+1.27*C+.153*wince*sinf(104*dt),cosf(az)*r),watch,33.8,.057-.041*dt+.051*wince*sinf(86*dt));
 cam.dof=.84;cam.glow=.079;
 cam.flash=.116*smack(dt,1.351);
 turntable(false,false);theater();
 machineBase(9.2,2.1);
 for(int j:{-1,1}){
  float x=j*4.428;
  push();move(x,0,-.063);
  box(V(0,3.2,-.31),V(.64,6.4,1.19),blueSteel,.112);
  rod({0,.33,.19},{0,7.077,.19},.213,nickel);
  for(float y:{.73f,6.58f,plate+.38f}){
   rod(V(0,y-.174,.19),V(0,y+.172,.19),.301,brass);
   flat(V(0,y+.115,.19),.303,.035,gold);
   flat(V(0,y-.123,.19),.303,.031,iron);
   lug(V(0,y,.49),.164);
  }
  for(int k=0;k<11;k++){
   V q(j*.369,.943+.432*k,.281);
   box(q,V(.124,.393,.343),gun,.041);
   box(q+V(0,0,.175),V(.083,.284,.036),k<(1-C)*10+.7?orange:mint,.013);
  }
  beacon(V(0,plate+.774,.19),dt>1.378);
  push();move(.41*j,3.92,-.91);wheel(1.62,16,.46,brass,j*(dt*.31+C*1.73));pop();
  push();move(.46*j,1.404,-.87);wheel(.911,13,.46,gun,-j*(dt*.61+C*3.14));pop();
  pop();
 }
 for(int j=-1;j<2;j++){
  float x=2.7*j;
  rod(V(x,plate+.34,0),V(x,8.61,0),.295,nickel);
  rod(V(x,6.817,0),V(x,9.32,0),.463,lacquer);
  for(float y:{plate+1.f,6.708f,6.96f})rod(V(x,y,0),V(x,y+.154,0),.402,brass);
 }
 box(V(0,plate+.408,0),V(8.636,.891,1.827),lacquer,.134);
 box(V(0,plate+.118,0),V(8.742,.243,1.956),gun,.063);
 box(V(0,plate+.062,0),V(8.766,.118,1.98),silver,.051);
 sign40(V(0,plate+.491,.934),4.972,.982,dt>1.454);
 for(int j:{-1,1})inlay(V(j*3.388,plate+.471,.932),1.706,.621,.27);
 for(int row=0;row<4;row++){
  float y=.565+(1.034-.779*C)*row;
  if(row)box(V(0,y-.014,0),V(7.906,.027,.822),brass,.009);
  for(int c=0;c<10;c++){
   float x=(c-4.5)*.786;int n=c+row*10;
   push();move(x,y,0);ry(.086*sinf(n*2.4));rz(.08*C*cosf(n*7));lager(C,n+row);pop();
   spray(V(x,y+.271,.32),dt-1.199-.103*rand1(n),n,.744,11,false);
  }
 }
 for(int j:{-1,1}){
  emitter(V(j*5.576,0,-1.819),V(-j*.19+.149*beat(.5),1,.063),j<0?0x17dbfa:0xfc175b,.65);
  sparks(V(j*4.691,.379,.826),smooth(1.124,1.38,dt)*(1-.53*smooth(1.55,2.18,dt)),j+42,.92);
 }
}
// The reprise trades compression for a chain-suspended wrecking ball.
void tankard(int id){
 float r=.331f;
 for(float y:{.042f,.125f,.846f})flat(V(0,y,0),r,.031,polished);
 cone({},{0,.116,0},r+.014,r,polished);
 cone({0,.105,0},{0,.844,0},r-.034,r,beerGold);
 for(int k=0;k<10;k++){
  push();ry(k*TAU/10);
  rod({0,.146,.295},{0,.845,.331},.014,bright);
  pop();
 }
 disk({0,.472,.305},.208,.12,gold);
 disk({0,.472,.374},.179,.034,navy);
 varsityT({0,.472,.397},.237);
 push();move(.363,.485,0);scale(.84,1,.93);ring({},.242,.053,gold);pop();
 ball({0,.906,0},V(.331,.138,.335),froth);
 for(int k=0;k<8;k++){
  float a=k*2.4+id*1.97;
  V v(.227*cosf(a),.922+.053*sinf(a*7),.227*sinf(a));
  ball(v,.093+.086*rand1(81*id+k),froth);
 }
 
}
void demolitionBall(float dt){
 float theta=1.018f*sinf(1.153f*(dt-1.228f));
 push();move(0,12.71,-.202);rz(theta);
 for(int k=0;k<19;k++){
  push();move(0,-.415*k,0);ry(.65+(k%2)*PI*.5);scale(.625,1,.88);ring({},.34,.091,k%3?nickel:gold);pop();
 }
 move(0,-10,0);
 rod({0,1.88,0},{0,2.588,0},.556,gun);
 flat({0,2.531,0},.566,.087,gold);
 ring({0,2.606,0},.31,.112,brass);
 ball({},2.352,M(0x111929,.71,.218));
 for(int j:{-1,1}){
  float a=.918*j;
  flat(V(0,a,0),2.151,.09,gun);flat(V(0,a+.087*j,0),2.108,.035,lemon);
  flat(V(0,1.89*j,0),1.375,.091,brass);
  for(int k=0;k<24;k++){
   push();ry(k*TAU/24);
   ball(V(0,a,2.223),.061,gold);
   pop();
  }
 }
 ry(-.124);
 disk({0,0,2.085},1.555,.298,brass);
 disk({0,0,2.276},1.43,.169,navy);
 ring({0,0,2.367},1.352,.044,lemon);
 skule({0,0,2.376},2.264);
 for(int j:{-1,1})for(int k=-2;k<3;k++){
  ball(V(sinf(k*.37)*1.206,j*1.202*cosf(k*.37),2.384),.067,gold);
 }
 pop();
}
void swing(float dt){
 float a=smooth(.52,2.22,dt);
 float hit=smack(dt,.634)*.73+smack(dt,1.127)*.51;
 
 V aim(-1.04+5.402*a,3.155+.626*a,.11);
 camera(aim+V(2.17-5.113*a,1.24-2.31*a+.128*hit*sinf(dt*65),14.373-1.416*a),aim,32.36+.571f*hit,-.061+.144*a+.031*hit*cosf(dt*72));
 cam.haze=.017;cam.glow=.083;cam.dof=.54;
 toronto(-18);turntable(true,false);
 machineBase(11.31,1.674);
 spotlights(-4.91f,.95);
 demolitionBall(dt);
 for(int row=0;row<4;row++){
  for(int i=0;i<10;i++){
   int n=i+row*10;
   float X=(i-4.5)*1.058-.096,Y=.563+row*1.108;
   // Find each individual contact against the circular sweep. The base kicks
   // the corner mugs loose when no direct arc intersects their centres.
   float radius=12.71f-Y-.539;
   float direct=atan2f(X,radius);
   float cosine=(100+radius*radius+X*X-2.709f*2.709f)/(20*hypotf(X,radius));
   float impact=direct-acosf(clamp(cosine,-1.f,.9995f));
   float start=1.228f+asinf(clamp(impact/1.018f,-1.f,1.f))/1.153f;
   float age=max(0.f,dt-start);
   float t0=.674*age+.306*age*age;
   float vx=3.24+rand1(n+467)*10.48,vy=(5.3*rand1(285+n)+.26*row),vz=rand1(n+403)>.47?4.46+rand1(71*n)*5.36:-4.23-rand1(23*n)*4.67;
   V origin(X,Y+.518,0);
   V p=origin+V(vx*t0,vy*t0-6.79*t0*t0,vz*t0);
   if(p.y>0&&p.z<cam.pos.z-2.4){
    push(); move(p); rz(-t0*(2.84+7.17*rand1(n)));
    ry(.076*sin(n*2.7)+t0*(2.01+rand1(n*7)*4.23));rx(t0*4.67);
    move(0,-.518,0);
    if(age<.13+.417*rand1(n*336)){
     tankard(n);
    }else{
     if(n%3==0)flat(V(0,.151,0),.337,.033,gold);
     if(n%5==0)ring(V(-t0*.19,.67+t0*.721,0),.215,.046,gold);
     for(int j=0;j<7;j++){
      float a=2.32*j+age*2;V q((.26+t0)*cosf(a),.39+.184*age*j,(.32+t0)*sinf(a));
      push();move(q);rz(a*2+t0);ry(t0*5);rx(a+age*2.5);
      box({},V(.106,.216,.046),j%2?beerGold:polished,.008);pop();
     }
    }
    pop();
   }
   spray(origin,age,n,.98,26,true);
  }
 }
 for(int j:{-1,1}){
  if(dt>1.18+j*.5)sparks(V(j*5.467,.161,-.52),.88,j*99,.911);
 }
 pyros(94.99);
}
// Two barrel heads hang above the bandstand. Spline hoses lock to the
// articulating head and glove transforms so neither can slide off its pipe.
void valveWheel(V p,float r,float angle){
 push();move(p);rz(angle);
 disk({},.34*r,.13,copper);ring({},r,.11*r,lacquer);
 for(int i=0;i<5;i++){
  rz(TAU/5);rod(V(),V(0,r,0),.071*r,lacquer);
  ball(V(0,r,0),r*.166,lacquer);
 }
 fastener({0,0,.065},r*.213);pop();
}
void gauge(V p,float r,float reading){
 push();move(p);scale(r);
 disk({},1.08,.21,gun);disk({0,0,.123},.951,.106,enamel);
 ring({0,0,.19},.941,.052,gold);
 for(int i=-6;i<7;i++){
  push();rz(.311*i);
  box(V(0,.758,.199),V(.056,i%3?.116:.224,.051),i<-3?lacquer:blueSteel);
  pop();
 }
 push();rz(-.996-.756*reading);
 rod({0,-.14,.263},{0,.721,.263},.043,lacquer);
 pop();
 disk({0,0,.281},.156,.086,gun);
 pop();
}
void rumBarrel(V pos,int id){
 push();move(pos);
 // Horizontal coopered barrel, end face pointing toward the audience.
 const M woodA(0x904521,.21,.39),woodB(0x693019,.3,.46),woodC(0x9c512b,.16,.36);
 cone({0,0,-2.14},{0,0,-.99},1.09,1.28,woodA);
 cone({0,0,-.99},{0,0,-.207},1.28,1.154,woodB);
 for(float z:{-2.09f,-1.51f,-.654f,-.227f}){
  float r=1.187+min(z+2.14f,-z*.7f)*.149;
  disk(V(0,0,z),r,.156,blueSteel);
  for(float q:{-.071f,.071f})ring(V(0,0,z+q),r,.023,brass);
 }
 for(int k=-5;k<=5;k++){
  float x=k*.194,h=sqrtf(1.185*1.185-x*x);
  box(V(x,0,-.193),V(.191,h*2,.19),k%3?woodA:k%2?woodB:woodC,.016);
  for(int j:{-1,1}){
   float y=j*(h-.214);
   box(V(x+.025*j,y,-.093),V(.011,.176,.011),woodB,.004);
  }
 }
 ring({0,0,-.078},1.121,.112,gun);
 ring({0,0,-.052},1.251,.054,gold);
 ring({0,0,.021},1.031,.024,gold);
 for(int k=0;k<18;k++){
  float a=k*TAU/18;
  fastener(V(cosf(a)*1.133,sinf(a)*1.133,.045),.041);
 }
 push();move(0,.127,.033);
 box({},{1.844,.853,.116},gold,.074);
 box({0,0,.057},{1.766,.766,.089},navy,.039);
 label("RUM",V(0,0,.111),1.475,.49,ivory,3);
 for(int j:{-1,1})fastener(V(j*.814,0,.119),.033);
 pop();
 for(int x:{-1,1})slat(V(.118*x,.742,-.055),V(.267,.092,.066),x*.37,gold);
 // Brass bung with matching valve and elbow visible below the inscription.
 V spout(0,-.654,.025);
 disk(spout,.301,.17,blueSteel);ring(spout+V(0,0,.099),.254,.031,gold);
 disk(spout+V(0,0,.201),.151,.309,gold);
 V joint=spout+V(0,0,.348);
 ball(joint,.203,gold);
 rod(joint,joint+V(id*.536,0,0),.134,gold);
 rod(joint+V(id*.255,0,0),joint+V(id*.349,0,0),.17,gun);
 rod(joint+V(id*.39,0,0),joint+V(id*.51,0,0),.186,polished);
 valveWheel(joint+V(0,0,.211),.238,.47*t+id*.15*beat());
 pop();
}
void hose(V a,V end,int s){
 V m(a.x+s*1.456,a.y-.768+.156*beat(.5,s),1.053+.086*beat(.5,s));
 auto curve=[&](float u){
  V p,q,r,v;
  if(u<.5){
   u*=2;p=a;q=a+V(1.026*s,0,.037);r=m+V(0,.491,.015);v=m;
  }else{
   u=(u-.5)*2;p=m;q=m+V(0,-.793,.052);r=end+V(s*.842,.088,.105);v=end;
  }
  float z=1-u;
  return p*(z*z*z)+q*(3*z*z*u)+r*(3*z*u*u)+v*(u*u*u);
 };
 const int segments=57;
 V point=a;
 for(int i=1;i<=segments;i++){
  float u=float(i)/segments;
  float pulse=powf(.5f+.5f*cosf(TAU*(u*2.33f-b+s*.22f)),4);
  float radius=.118+.043*pulse;
  V next=curve(u);
  M color=M(mix(rgb(0xad3202),rgb(0xffb110),pulse),.29,.17,.13+pulse*1.47);
  if(i%9==0)color=gold;
  rod(point,next,radius,color);ball(next,radius,color);
  if(i%9==0)rod(point,next,radius*1.176,gun);
  else if(i%9==1||i%9==8)rod(point,next,radius*1.172,polished);
  point=next;
 }
}
void elbow(V shoulder,V bend,V hand,M paint){
 ball(shoulder,.224,paint);
 cone(shoulder,bend,.201,.166,paint);
 rod(mix(shoulder,bend,.42),mix(shoulder,bend,.56),.191,gold);
 rod(mix(shoulder,bend,.613),mix(shoulder,bend,.683),.186,enamel);
 ball(bend,.192,gun);disk(bend+V(0,0,.151),.122,.09,brass);
 V terminal=mix(bend,hand,.789);
 rod(bend,terminal,.133,nickel);
 cone(mix(bend,hand,.221),terminal,.146,.189,paint);
 rod(mix(bend,hand,.684),mix(bend,hand,.78),.193,gold);
 rod(mix(bend,hand,.758),mix(bend,hand,.89),.184,gun);
 ball(hand,.126,brass);
}
void fist(V p,int s,bool horns){
 push();move(p);rz(horns?-.133*s+.13*beat(1,s):.122*s);
 box({},{.462,.364,.346},blueSteel,.109);
 for(int j=0;j<4;j++){
  float x=(j-1.5)*.114;
  box(V(x,.039,.112),V(.109,.263,.218),enamel,.046);
  if(horns&&(j==0||j==3)){
   V stem(x,.155,.109),tip(1.53*x,j==0?.493:.551,.114);
   tube(stem,tip,.057,enamel);
   rod(mix(stem,tip,.38),mix(stem,tip,.582),.061,brass);
  }
 }
 tube(V(s*.194,-.101,.158),V(s*.056,-.041,.217),.067,polished);
 pop();
}
void boot(V hip,V foot,int s,M paint){
 V knee=mix(hip,foot,.484)+V(.065*s,0,.11);
 ball(hip,.179,gun);rod(hip,knee,.148,paint);
 ball(knee,.176,blueSteel);
 disk(knee+V(0,0,.139),.133,.083,brass);
 rod(knee,foot,.137,nickel);
 V shin=mix(knee,foot,.74);
 rod(mix(knee,foot,.59),shin,.16,paint);
 push();move(foot);ry(s*.277);
 box({0,-.187,.112},{.522,.153,.831},piano,.057);
 box({0,-.086,.116},{.53,.098,.846},enamel,.036);
 box({0,.018,.118},{.517,.236,.799},paint,.111);
 box({0,.019,.413},{.521,.183,.226},gold,.079);
 for(int k=0;k<2;k++)box(V(0,.134,.134+k*.096),V(.358,.038,.043),enamel,.017);
 pop();
}
void hardhat(bool two,int s){
 M color=(two? s<0:s>0)?enamel:lemon;
 ball({0,.616,-.044},V(.882,.591,.729),color);
 for(int j:{-1,1}){
  push();move(j*.367,.572,0);
  scale(.885,1,1.163);ry(PI*.5);
  ring({},.572,.041,color);pop();
 }
 box({0,.584,.092},{1.944,.147,1.672},color,.072);
 box({0,.528,.089},{1.863,.068,1.61},navy,.031);
 box({0,.812,.676},{.488,.517,.136},navy,.081);
 varsityT({0,.814,.752},.384);
 for(int j:{-1,1})box(V(j*.592,.637,.764),V(.433,.05,.051),glow,.023);
}
void student(int s,bool two){
 // The motion hierarchy and the two linkage endpoints use identical local rotations.
 float ph=TAU*b+.617*s,rock=sinf(ph);
 float sw=sin(ph*.5+.376),gulp=powf(.5-.5*cosf(ph),1.68f);
 
 float jump=.237*smooth(.1,.984,rock);
 V offset(s*2.132,0,0);
 M coat=two?(s<0?crimson:navy):(s<0?navy:crimson);
 M eye=two?(s<0?ice:ivory):(s<0?ice:emit(0xff7384,1.76));
 push();move(offset);
 V torso(.104*sw,1.314+.096*rock+.056*gulp,.042*sw);
 V head=torso+V(.085*rock,1.194+.051*gulp,.07);
 float pitch=-.138-.296*gulp-.051*sw,turn=.138*s+.048*sw,tlt=-.066*s+.097*sw;
 auto onHead=[&](V v){
  float x=v.x*cosf(tlt)-v.y*sinf(tlt),y=v.y*cosf(tlt)+v.x*sinf(tlt);
  float z=v.z*cosf(pitch)+y*sinf(pitch);y=y*cosf(pitch)-v.z*sinf(pitch);
  return head+V(x*cosf(turn)+z*sinf(turn),y,z*cosf(turn)-x*sinf(turn));
 };
 for(int j:{-1,1}){
  V foot(j*(.483+.061*sw),.264+(s==j?jump:0),.133*j+.068*(j==s)*jump);
  boot(torso+V(.313*j,-.34,0),foot,j,coat);
 }
 push();move(torso);rz(.038*sw);
 box({0,-.076,0},{1.221,1.116,.781},coat,.21);
 box({0,.037,.331},{1.112,.586,.198},navy,.097);
 skule({0,.045,.44},.967);
 box({0,-.392,.349},{1.152,.092,.077},gold,.035);
 box({0,-.493,.344},{1.056,.081,.064},enamel,.031);
 for(int j:{-1,1}){
  slat(V(j*.41,.337,.401),V(.28,.083,.067),.48*j,gold,.033);
  slat(V(j*.465,-.242,.371),V(.14,.046,.118),-.36*j,enamel,.016);
 }
 rod({0,.356,0},{0,1.09,0},.281,gun);
 for(int j=0;j<3;j++)flat(V(0,.404+j*.119,0),.301+.021*gulp,.042,j%2?nickel:copper);
 pop();
 push();move(head);ry(turn);rx(pitch);rz(tlt);
 box({},{1.582,1.259,1.192},two?lemon:enamel,.264);
 box({0,.013,.439},{1.619,1.159,.432},gold,.163);
 box({0,.013,.504},{1.555,1.055,.391},piano,.185);
 for(int j:{-1,1}){
  float x=.358*j;
  V brow(x,.204+.061*gulp,.714);
  if(two&&s<0){
    tube(V(x-.135,.173,.72),V(x+.135,.173,.72),.044,eye);
  }else{
   tube(brow+V(-.144,-.124,0),brow+V(0,.028,0),.044,eye);
   tube(brow+V(.144,-.124,0),brow+V(0,.028,0),.044,eye);
  }
  for(int k=0;k<3;k++)slat(V(j*(.459+k*.061),-.097,.703),V(.027,.085,.023),-.41,emit(0xff5141,.82),.011);
  push();move(j*.789,0,0);ry(j*PI*.5);
  disk({},.314,.158,gun);disk({0,0,.092},.264,.108,coat);
  ring({0,0,.149},.216,.031,gold);disk({0,0,.157},.159,.084,nickel);pop();
 }
 hardhat(two,s);
 // Throat, coupling and feeder. The flexible hose meets the brass knuckle valve.
 V lip(0,-.223,.739),joint(.111*s,-.207,1.026),grip(.543*s,-.212,1.103),nozzle(.942*s,-.181,1.127);
 disk(lip,.185+.04*gulp,.121,gun);ring(lip+V(0,0,.071),.156+.029*gulp,.033,eye);
 rod(lip,joint,.12,brass);ball(joint,.131,gold);
 rod(joint,grip,.117,nickel);rod(grip,nozzle,.147,gun);
 rod(mix(grip,nozzle,.64),mix(grip,nozzle,.913),.174,gold);
 pop();
 V wrist=onHead(grip),end=onHead(nozzle);
 elbow(torso+V(s*.511,.232,0),torso+V(.976*s,.167,.548),wrist,coat);
 fist(wrist,s,false);
 V cheer=V(-s*(1.309+.126*sw),2.399+.464*rock,.587);
 elbow(torso+V(-s*.535,.249,0),torso+V(-s*1.06,.288+rock*.248,.18),cheer,coat);
 fist(cheer,-s,true);
 V source(2.477*s-offset.x+.531*s,4.874,.062);
 hose(source,end,s);
 pop();
}
void barrelOrgan(float d,bool two){
 float f=sat(d/1.93f);
 concertColors(two?1:0);cam.dof=.61;cam.haze=.018;
 if(!two){
  V watch(-.429+.857*f,3.354,.037);
  camera(watch+V(-3.98+7.731*f,1.717-2.231*f,12.057-.708*f),watch,34.71,.064-.121*f);
 }else{
  float zoom=smooth(.39,.847,f);
  V watch(.71-2.81*zoom,3.374-.027*zoom,0);
  camera(watch+V(3.664-5.39*f,1.049-1.696*f,12.047-2.469*zoom),watch,35.17,-.087+.143*f);
 }
 if(two)toronto(-16);else theater();
 turntable(two,false);
 spotlights(-4.66,1.04,5);
 for(int j:{-1,1}){
  push();move(j*4.117,0,-1.743);
  box({0,2.837,0},{.422,5.683,.674},navy,.062);
  box({0,2.737,.367},{.144,5.258,.081},brass,.017);
  for(int k=0;k<9;k++)box(V(0,.554+k*.464,.423),V(.303,.142,.065),k<5+3*beat(.5,j)?glow:gun,.024);
  rod({0,5,0},{0,5.86,0},.249,copper);
  beacon({0,5.86,0},j==1);
  pop();
  V center(j*2.477,5.528,-.311);
  rumBarrel(center,j);
  for(int q=0;q<2;q++){
   float x=j*(2.15+q*.68);
   slat(V(x,4.142,-1.283),V(1.22,.212,.327),j*(q?1:-1)*.681,brass);
  }
 }
 box({0,4.287,-1.536},{8.418,.273,.624},gun,.078);
 box({0,4.314,-1.171},{8.297,.077,.112},gold,.041);
 for(int j:{-1,1}){
  rod(V(j*.36,5.458,-.92),V(j*1.872,5.458,-.92),.107,copper);
  rod(V(j*.36,5.188,-.92),V(j*1.872,5.188,-.92),.076,gold);
 }
 gauge({0,5.376,-.847},.652,beat());
 for(int j:{-1,1})student(j,two);
}
} // Brewhouse
void booze(float start,bool reprise){
 float dt=t-start-5.5;
 if(dt<2.19){
  concertColors(reprise?1:0);
  if(reprise)Brewhouse::swing(dt); else Brewhouse::compression(dt);
 }else Brewhouse::barrelOrgan(dt-2.19,reprise);
}
} // House
