#pragma once
namespace House {
// Mechanisms on the smaller revolving stages.
void lamp(V p){
 push();move(p);
 rod({},{0,3.95,0},.074,brass);
 for(float v:{.15f,.38f,2.86f,3.27f})ball({0,v,0},{.155,.17,.155},gold);
 cone({0,3,0},{0,4.17,0},.937,.53,emit(0xffad5a,.57));
 for(float v:{3.f,4.17f})flat({0,v,0},v==3.f?.928:.531,.059,gold);
 ball({0,3,0},.43,ivory);
 pop();
}
void office(int id){
 box({0,-.18,0},{90,.36,46},M(0x1a1423,.29,.28));
 flat({0,.01,0},4.66,.022,brass);
 flat({0,.01,0},4.76,.019,id==3?glow:gold);
 if(id==0||id==4){
  // Studio sweep with revolving globe wireframe, segmented gallery.
  push();move(0,2.31,-6);
  for(int j=-10;j<=10;j++){
   push();move(j*1.78,0,0);
   box({0,0,0},{1.69,15,.6},id?0x52203b:0x0d2551);
   box({0,0,.331},{.07,14,.061},j%4?iron:id?ruby:ice);
   pop();
  }
  for(int j=0;j<6;j++)box(V(0,2.61+j*.32,.36),V(40,.064,.11),j%3?blue:gold);
  disk({0,0,.16},4.6,.469,iron);
  ring({0,0,.33},4.62,.128,brass);
  ring({0,0,.35},4.39,.046,id?glow:ruby);
  push();move(0,0,.54);rz(.321);ry(-t*.38);
  ball({},3.03,id?wine:blue);
  for(int i=0;i<14;i++){ry(PI/14);ring({},3.07,.016,id?gold:emit(0x417be4,.54));}
  for(int i=-5;i<6;i++)flat({0,i*.52f,0},sqrtf(9.4-i*i*.2704),.018,id?gold:emit(0x417be4,.54));
  pop();pop();
  for(int j:{-1,1}){
   for(int i=0;i<4;i++)box(V((6.54+.28*i)*j,3,-3.68),V(.14,12,.12),i==0?ruby:brass);
  }
 }else if(id==1||id==9){
  box({0,3,-4},{60,19,.5},id==1?0x50233a:0x18303c);
  for(int j=-19;j<=19;j++){
   box(V(j*.73,3,-3.714),V(.046,13,.04),0x865336);
   for(int i=0;i<9;i++)slat(V(j*.73+.37,i*.86,-3.723),V(.128,.128,.04),PI*.25,brass);
  }
  for(float h:{1.18f,1.34f,6.37f})box({0,h,-3.48},{32,.106,.44},brass);
  for(int j:{-1,1}){
   lamp({j*5.72f,.68,-1.88});
   push();move(j*3.6,3.9,-3.64);rz(j*.05);
   box({},{2.91,3.26,.23},gold,.12);
   box({0,0,.15},{2.62,2.94,.14},piano,.04);
   box({0,0,.26},{2.23,2.54,.12},id==1?teal:wine);
   // Miniature embroidered flowers / scholar's crest.
   if(id==1)for(int n=0;n<5;n++){
    V p(.728*cosf(n*2.712),.91*sinf(n*2.712),.388);
    rod({0,-1,.356},p,.037,0x52a370);
    for(int k=0;k<6;k++){
     float a=k*1.047;ball(p+V(.17*cosf(a),.17*sinf(a),0),.119,n%2?cream:red);
    }
    ball(p+V(0,0,.04),.135,gold);
   }else label("T",{0,0,.36},1.48,1.91,cream,1);
   pop();
  }
  if(id==1){
   push();move(0,4.39,-3.5);
   disk({},1.21,.26,brass);disk({0,0,.164},1.07,.13,cream);
   for(int i=0;i<12;i++){rz(TAU/12);box({0,.91,.245},{.064,.17,.033},piano);}
   rod({0,0,.26},{0,-.8,.26},.04,piano);rod({0,0,.26},{.55,-.14,.26},.06,piano);
   disk({0,0,.29},.1,.13,red);pop();
  }
 }else if(id==2||id==6){
  box({0,5,-7},{65,20,1},id==2?0x190c24:0x121138);
  for(int j=-9;j<=9;j++){
   push(); move(j*1.8,3,-5);
   box({},{1.54,14,.46},j%2?iron:id==2?wine:blue,.18);
   box({0,0,.276},{.086,14,.14},brass);
   for(int i=0;i<5;i++){
    float v=4-i*1.38;
    slat({0,v,.37},{.67,.67,.134},.785,brass);
    slat({0,v,.452},{.5,.5,.079},.785,id==2?wine:teal);
   }
   pop();
  }
  for(int j:{-1,1}){
   for(int i=0;i<4;i++)box(V(j*(5.76+i*.263),4,-2.89),V(.13,11,.176),i%2?gold:glow);
  }
  disk({0,3.5,-4.01},2.57,.4,brass);
  disk({0,3.5,-3.8},2.36,.31,id==2?wine:teal);
  ring({0,3.5,-3.6},2.18,.066,gold);
  sign("$",{0,3.56,-3.34},2.2,2.68,gold,brass,1);
  for(int j:{-1,1})emitter({j*5.32f,0,-3.43},{-.17f*j+.32f*beat(.125),1,.05},id==6?0xb649fd:0xff762a,.26);
 }else if(id==5){
  toronto(-10);cam.stars=2;
  for(int j:{-1,1}){
   emitter({j*5.1f,0,-5},{-j*.37f,1,0},0xff3006,.56);
  }
  pyros(76.56);
 }else{
  for(int j=-6;j<7;j++){
   push();move(j*2.52,0,-5+.09*cosf(j));
   box(V(0,4,0),V(2.36,17,1.4),iron,.12);
   for(int i=0;i<22;i++){
    float y=i*.436;
    box({0,y,.727},{2.09,.35,.14},gun,.06);
    if(id==7){
     for(int k=0;k<6;k++)box(V(k*.253-.54,y,.815),V(.113,.065,.084),rand1(i*44+j*233+k+int(4*t))<.73?iron:t>181?ruby:ice);
    }else box({0,y,.812},{1.68,.139,.06},iron);
   }
   if(id==7)box(V(1.148,4,.792),V(.042,11,.1),t>181?ruby:ice);
   pop();
  }
  if(id==3){
   for(int i=0;i<68;i++){
    slat(V(-13+i*.412,4.65,-3.62),V(.21,.85,.17),-.57,i%2?iron:gold);
   }
   for(int j:{-1,1}){push();move(j*4.36,2.8,-3.16);wheel(2.42,27,.33,brass,.26*t*j);pop();}
  }
  for(int j:{-1,1})emitter({5.55f*j,0,-2.14},{-.34f*j,1,.1},id==3?0xfe570d:t>181?0xff2615:0x16cfee,.33);
 }
}
void barSign(string s,string sub,float w=10){
 box({0,3.39,-2.8},{w,3.47,.36},brass,.175);
 box({0,3.39,-2.58},{w-.25f,3.22,.14},wine,.058);
 box({0,3.39,-2.49},{w-.44f,2.91,.072},iron);
 sign(s,V(0,3.55,-2.331),w-1.1,1.16,ivory,brass,0,.092);
 label(sub,{0,2.43,-2.3},w*.63,.381,ice,2);
 for(int j=0;j<=20;j++)ball(V((j-10)*(w-.613)*.05,4.744,-2.384),.068,(j+int(2*b))%3?glow:brass);
}
void stein(bool detail=true){
 M beer(0xfb8b06,.45,.21,.18);
 M foam(0xffedc9,.058,.433);
 ring({.58,.796,0},.434,.093,gold);
 rod({0,0,0},{0,.17,0},.648,silver);
 cone({0,.154,0},{0,1.474,0},.572,.61,beer);
 flat({0,.182,0},.579,.051,cream);
 flat({0,1.416,0},.614,.047,silver);
 if(detail){
  for(int j=0;j<14;j++){
   push();ry(j*TAU/14);
   rod({0,.225,.562},{0,1.385,.607},.034,M(0xffcd50,.44,.18,.29));
   pop();
  }
 }
 ball({0,1.539,0},{.658,.211,.65},foam);
 for(int j=0;j<(detail?21:7);j++){
  float r=.466+.04*beat(.5,j*4);
  float a=j*2.399,N=rand1(24+j);
  V p(r*cosf(a),1.59+.128*sinf(j*9),r*sinf(a));
  ball(p,.139+N*.15,foam);
  if(j%5==0){
   float d=.183+.094*cosf(t*4+j);
   ball(V(.616*cosf(a),1.382,.616*sinf(a)),V(.12,d,.12),foam);
  }
 }
 if(detail){
  disk({0,.846,.59},.386,.079,brass);
  disk({0,.846,.64},.341,.047,wine);
  label("T",{0,.844,.668},.42,.47,cream,1);
  for(int i=0;i<17;i++){
   float y=fract(t*1.72+rand1(i)),a=i*2.4;
   ball({.426f*cosf(a),1.63f+.88f*y,.51f*sinf(a)},.039*(1-y),glow);
  }
 }
}
void toast(float start,float span){
 float u=ramp(start,start+span),f=out(start,start+.37*span)-ease(start+span*.49,start+span);
 for(int j:{-1,1}){
  push();move(j*(2.74-1.88*f),.72+1.76*f,-.13*j);
  rz(j*(.273*f-.14));if(j<0)ry(-.45);
  stein();pop();
 }
 float dt=t-(start+.30*span);
 if(dt>0&&dt<1.1){
  for(int i=0;i<131;i++){
   float ang=i*2.39996,r=rand1(i)*5.4;
   V p(sinf(ang)*r*dt,4.+dt*(rand1(i*34)*6-8*dt),cosf(ang)*r*dt);
   if(p.y>0)ball(p,.028+rand1(i+51)*.067,i%3?cream:glow);
  }
 }
}
void beers(float start,int mode){
 float h=t-start;
 if(mode==0){
  for(int j=0;j<4;j++)for(int k=0;k<10;k++){
   float lag=j*.23+fabs(k-4.5)*.036;
   float e=popin(start+lag,start+lag+.291f);
   if(e<.002)continue;
   float y=.035f+j*.42;
   push();move((k-4.5)*1.02,y,-j*1.24);scale(.60*e);ry(.31+beat(.25,k)*.36);stein(false);pop();
   box(V((k-4.5)*1.02,y-.27,-j*1.24),V(1.019,.522,1.237),wine);
   box(V((k-4.5)*1.02,y-.06,-j*1.24+.615),V(1.02,.056,.054),gold);
  }
  push();move(0,1.31,-1.95);barSign("40 BEERS","ENGINEERING  /  CLASS OF '26",10.5);pop();
 }else{
  for(int j=0;j<4;j++)for(int k=0;k<10;k++){
   float a=(k+j*.36)*TAU/10+h*(.84+j*.35);
   push();move(cosf(a)*(6-j*.83),.3+j*1.33+.22*beat(.5,k),sinf(a)*(6-j*.83)-2.24);
   ry(.2*beat(.25,k)-.4);scale(.55);rz(.18*beat(.5,a));stein(false);pop();
  }
  push();move(0,2.11,-2.32);scale(1.94);ry(h*1.11);stein();pop();
 }
}
void rum(float start){
 for(int j=0;j<4;j++){
  push();float h=t-start-j*.482;
  move((j-1.5)*2.6f,1.878*popin(start+j*.482,start+j*.482+.28)-.16,0);
  rz(.157*beat(.5,j*1.21));ry(.22*beat(.5,j*.42));
  for(int k:{-1,1}){
   cone({0,0,0},{0,k*1.5f,0},1.15,.87,M(0x803820,.25,.39));
   for(float y:{.48f,1.27f,1.51f}){
    rod({0,k*y-.068f,0},{0,k*y+.068f,0},1.2-.18*y,y==1.51f?gold:gun);
   }
  }
  box({0,0,1.14},{1.606,.826,.19},gold,.072);
  box({0,0,1.244},{1.528,.743,.078},wine);
  label("RUM",{0,0,1.294},1.36,.47,cream,1);
  rod({0,1.54,0},{0,1.93,0},.346,brass);
  if(h>=0){
   V p(0,1.95,0);
   for(int k=0;k<60;k++){
    float f=fract(rand1(k)*2.86+h*1.76);
    float a=k*1.94,q=f*rand1(k*7)*1.14;
    V x=p+V(q*cosf(a),f*(5.1+rand1(k)*4.7-9*f),q*sinf(a));
    ball(x,.021+.06*rand1(k),k%4==0?ivory:emit(0xec5d09,.62));
   }
  }
  pop();
 }
}
}
