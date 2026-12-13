#pragma once
namespace House {
void manuscript(){
 float f=ramp(167.81,169.69);
 camera(V(-1.42+f*2.65,8.41,3.64-f),V(0,.08,0),35,.077-.134*f);
 concertColors(2);
 cam.dof=1.;cam.exposure=.65;
 box({0,-.12,0},{34,.24,23},M(0x4b211b,.15,.54));
 push();rx(-PI*.5);
 for(int j:{-1,1}){
  box(V(j*1.96,0,.09),V(4.129,4.639,.192),wine,.08);
  for(int k=0;k<9;k++)box(V(j*1.94,0,.166+k*.019),V(3.811-k*.014,4.454-k*.022,.023),cream);
 }
 for(int i=0;i<5;i++)box(V(-1.874,1.17-.108*i,.343),V(3.14,.019,.012),piano);
 for(int i=0;i<13;i++){
  push();move(-3.29+i*.23,1.042-.054*(i%5),.357);rz(.28);ball({},{.084,.046,.018},piano);pop();
  rod(V(-3.217+i*.23,1.052-.054*(i%5),.357),V(-3.217+i*.23,1.346-.054*(i%5),.357),.013,piano);
 }
 label("Godiva's Hymn",{-1.87,1.718,.369},3.07,.358,wine,1);
 string lines[]={"We are, we are, we are, we are,","We are the Engineers!","We can, we can, we can, we can,","Demolish forty beers!"};
 for(int i=0;i<4;i++)label(lines[i],V(-1.88,.12-i*.506,.365),i%2?2.44:3.1,.194,piano,1);
 push();move(1.87,.14,.36);rz(.13);
 for(int j:{-1,1}){box(V(0,j*.942,0),V(2.97,.068,.054),red);box(V(1.49*j,0,0),V(.062,1.893,.053),red);}
 label("LYRICS",{0,.416,.038},2.36,.591,red);
 label("BY A HUMAN",{0,-.384,.038},2.76,.524,red);
 pop();
 // A fountain pen swings across the signature line.
 float dx=.682+2.315*f;
 for(int j=0;j<83*f;j++){
  float v=j/83.f;
  rod(V(.682+2.315*v,-1.446+.11*sin(v*45),.365),V(.682+2.315*(v+.012),-1.446+.11*sin((v+.012)*45),.37),.019,blue);
 }
 push();move(dx,-1.446+.11*sin(f*45),.372);rz(-1.18);rx(.57);
 cone({},{0,.673,0},.012,.16,gold);
 rod({0,.673,0},{0,3.61,0},.149,piano);
 for(float y:{.679f,.921f,3.15f,3.53f})rod({0,y,0},{0,y+.068f,0},.16,gold);
 ball({0,3.58,0},.153,brass);
 pop();pop();
 push();move(-4.48,0,1.63);stein();pop();
}
void graduate(){
 float f=ramp(169.69,173.58);
 concertColors(2);cam.haze=.02;
 orbit(V(-.21,2.12,.25),.174-.352*f,1.33-f*1.56,9.75-1.53*f,32,.035-.088*f);
 office(9);
 push();move(-1.86,0,.21);ry(.15);band(0,6);pop();
 push();move(1.56,2.06,-.07);rz(.07*beat(.125));ry(-.16+.13*beat(.125));
 float r=popin(169.68,170.39);scale(max(.01f,r));
 box({},{3.91,3.68,.12},cream,.06);
 for(float y:{-1.81f,1.81f}){
  rod(V(-2.16,y,0),V(2.16,y,0),.135,brass);
  for(int j:{-1,1})ball(V(j*2.17,y,0),.177,gold);
 }
 label("UNIVERSITY OF TORONTO",{0,1.273,.069},3.27,.227,wine,1);
 label("ARTS '06",{0,.41,.084},3.33,.87,blue,1);
 box({0,-.26,.076},{3.27,.033,.036},brass);
 label("CAREER PLAN",{0,-.60,.098},2.53,.269,piano,2);
 if(t>172.05){
  push();move(0,-1.225,.16);rz(.12);scale(popin(172.05,172.361)+.001);
  box({},{2.39,.652,.056},wine);
  label("NO PLAN",{0,0,.038},2.18,.408,cream);pop();
 }
 pop();
}
void terminal(){
 concertColors(1);
 if(t<175.32){
  float f=ramp(173.58,175.32);
  camera(V(-3.3+f*2.8,1.33+f,5.84-f),V(-1.63,2.56,.49),35,-.09+f*.133);
 }else if(t<177.72){
  float f=ramp(175.32,177.72);
  camera(V(2.91-3.39*f,4.73-f*1.91,8.34),V(-.2+f*.81,2.29,.57),32,.087-.127*f);
 }else{
  float f=ramp(177.72,179.98);
  camera(V(.24+1.26*f,3.4-f*.75,6.5-f*2.24),V(1.28,2.61,.97),35,-.058+.117*f);
 }
 office(9);
 push();move(-1.59,0,0);band(0,7);pop();
 box({.04,1.069,.912},{6.62,.262,1.918},M(0x603023,.33,.37),.069);
 for(int j:{-1,1}){
  box({2.97f*j,.51,.92},{.25,1.08,1.52},brass,.05);
  box({2.97f*j,.51,.92},{.38,.93,1.11},wine,.06);
 }
 push();move(1.33,2.54,.41);ry(-.162);
 box({0,0,-.11},{3.32,2.56,1.83},cream,.22);
 box({0,.093,.77},{3.12,2.14,.347},iron,.14);
 box({0,.083,.922},{2.86,1.91,.125},M(0x001915,.03,.45),.062);
 for(int i=0;i<5;i++)box(V(1-i*.224,-1.108,.818),V(.158,.067,.057),i==0?glow:gun);
 disk({-1.25,-1.087,.821},.074,.057,ruby);
 label("2006",{- .85,-1.092,.824},.457,.139,gun,2);
 label(">_  ARTS OS",{-.435,.722,.997},1.484,.177,ice,2);
 
 if(t<177.76){
  string line="hello, world!";
  int n=clamp((int)((t-175.42)*10)+1,1,13);
  label(line.substr(0,n),V(-1.24+.087*n,.192,1),.171*n,.228,emit(0x63ffc1,1.63),2);
  if(n==13)label("IT WORKS!",{-.285,-.343,1},1.86,.259,ivory,2);
 }else{
  label("SCALE APP?",{0,.28,1.019},2.21,.289,cream,2);
  box({0,-.308,1.012},{1.26,.49,.042},t>178.52?red:teal,.02);
  label(t>178.52?"RUN!":"YES",{0,-.307,1.046},.852,.274,ivory,2);
  box({0,-.722,1.013},{2.42,.102,.024},iron);
  float w=.04+2.37*ease(178.62,179.67);
  box(V(-1.208+w*.5,-.719,1.043),V(w,.105,.023),ruby);
 }
 pop();
}
void crash(){
 float u=.6+(t-183.155)/9.6;
 concertColors(t<181.42?3:0);
 if(t<181.41){
  float f=ramp(179.98,181.41);
  orbit(V(0,2.24,.2),-.285+.51*f,1.26-f,11.61-f*1.14,31,.05-.09*f);
 }else if(t<182.57){
  float f=ramp(181.41,182.57);
  orbit(V(0,3.67,.713),.22-.41*f,.55-f*.47,4.3-f*1.43,33,-.08+.12*f);
 }else if(t<183.15){
  float f=ramp(182.57,183.15);
  camera(V(.22*beat(3),2.15,5.24-1.64*f),V(0,1.96,1.17),33,.07*beat(2));
 }else{
  float f=out(183.15,184.47);
  camera(V(.111*beat(3)+3*f,2.36+f*1.86,10.73+5.94*f),V(0,2.27,.52),37,-.116*f);
  cam.flash=1.82*punch(183.16,8.7);
  for(int i:{-1,1})sparks(V(i*3.46,.25,0),f*1.28,i);
 }
 office(7);
 skit(7,u);
}
void eruption(){
 float f=ramp(184.51,186.815);
 concertColors(2);
 auto pose=Basi::gesture(2,.39);
 V p=pose.pos+pose.dir;
 camera(p+V(5.71-8.37*f,1.327-2*f,14.26-6.24*f),p,36.4,.121-.27*f);
 cam.flash=.65*punch(184.51,5);cam.dof=.79;
 toronto(-13);basilisk(2,.39);
 for(int i=0;i<228;i++){
  float x=rand1(i+99)*29-14,a=fract(.66*t+rand1(i+742)),z=rand1(77*i)*17-12;
  push();move(x,13.85-a*14,z);rz(i*7.3+t*5);ry(3*t+4.1*i);rx(5*t+i);
  if(i%3){
   box({},{.71,.42,.073},i%2?teal:blue);
   box({0,0,.071},{.26,.24,.095},iron);
   for(int j=0;j<4;j++)box(V(.094*j-.14,-.163,.073),V(.053,.13,.033),gold);
  }else ball({},.064,glow);
  pop();
 }
 pyros(183.57);
}
void converted(){
 concertColors(3);cam.glow=.062;cam.dof=1.17;
 float f=ramp(199.52,201.875);
 orbit({0,2.27,.68},-.13+.19*f,1.26-.65*f,11.29-.65*f,30,0);
 office(0);Satire::counter(Satire::blue);
 Satire::panel(V(-2.911,.56,1.841),1.179,.56,Satire::tomato,"LIVE",Satire::pearl,.96,.312,6);
 Satire::panel(V(.621,.56,1.85),5.486,.563,Satire::bakelite,"Critics Demand Encore",Satire::paper,4.97,.301,1);
 for(int j:{-1,1}){
  auto role=j<0?Satire::News:Satire::Weather;
  float x=1.927*j;
  float amp=ease(199.49,200.28);
  Satire::jacket(x,role);
  Satire::face(Satire::Face(role,V(x,3.16+.107*beat(.61,j),.072),-.122*j,.24*-j,.064*beat(.5,j),.04,-.77*j,.24,.59));
  V mug(x-j*(1.132+.5*amp),2.48+.52*amp+.094*beat(.5),1.22);
  Satire::beer(mug,j,.83);
  V wrist=mug+V(j*.46,-.36,.065);
  Satire::sleeve(role,V(x-j*.76,1.88,0),V(x-j*1.15,1.68,.57),wrist);
  Satire::glove(wrist,j);
  V high(x+j*1.22,2.68+.215*beat(.5,j),.843);
  Satire::sleeve(role,V(x+j*.66,1.98,0),V(x+j*1.26,1.69,.74),high);
  Satire::glove(high,-j,true,-.25*j,.822);
 }
 Satire::mic({0,1.232,1.069},1);
 confetti(237);
}
void finale(){
 concertColors(t>196.62?0:1);
 float f=ramp(186.815,199.52);
 
 if(t<188.89){
  float a=ramp(186.815,188.89);
  stageCam(3,-.09+.18*a,-.81+a*1.57,15.81+a*1.97,41,-.054+.12*a,4.51+.19*a);
 }else if(t<192.761){
  float a=ramp(188.89,192.761);
  camera(V(13.27-27.57*a,7.5-5.22*beat(.0625,1.36),18.4+1.34*beat(.0625,3)),V(0,4.38,-.54),41,-.146+.34*a);
 }else if(t<194.677){
  float a=ramp(192.761,194.677);
  stageCam(0,-.44+.88*a,1.37-2.41*a,5.57+1.63*a,35,.16-.24*a,2.01);
 }else if(t<196.62){
  float a=ramp(194.677,196.62);
  stageCam(1,.54-.87*a,-1.15+2.31*a,7.08-1.63*a,37,-.14+.21*a,2.21);
 }else if(t<197.62){
  stageCam(2,-.31+.29*ramp(196.62,197.62),.69,6.32,35,.059,2.26);
 }else if(t<198.58){
  auto g=Basi::gesture(2,f);V p=g.pos+g.dir;
  camera(p+V(2.14,-.63,10-ramp(197.62,198.58)*1.6),p,38,-.074);
 }else{
  stageCam(3,.11,.71,16+2*ramp(198.58,199.52),42,.029,4.57);
 }
 float pyro=t<192.76||t>196.62?.91:0;
 bool accent=t<188.89||t>=198.58;
 stadium(true,accent?1:2,accent?1:2,accent?1:2,0,pyro,1.2);
 basilisk(2,f);
 if(t<193.7)pyros(186.18);else pyros(193.72);
 confetti(441);
}
void lastCall(){
 concertColors(0);
 if(t<203.23){
  stageCam(1,-.26+.55*ramp(201.875,203.23),.12,5.4,37,.051,2.55);
  stadium(false,2,2,1);
 }else if(t<204.785){
  stageCam(0,.37-.51*ramp(203.23,204.785),-.72,6.14,36,-.09,2.28);
  stadium(false,2,2,1);
 }else if(t<205.885){
  float f=ramp(204.785,205.885);
  stageCam(3,.127-.28*f,1.49,14.6-1.34*f,37,.07-.13*f,2.62);
  stadium(false,1,1,1,5,.85);
  frontRow(f);
 }else{
  float f=ramp(205.885,209.16);
  float e=out(205.885,207.29);
  cam.haze=.01;cam.dof=.83;
  camera(V(4.94-5.61*e,4.36+2.33*e,30.6-4.6*e-1.27*f),V(0,6.46,0),34,.081*(1-e));
  cam.flash=.54*punch(205.885,10);
  cam.fade=1-ease(208.775,209.14);
  marquee(true);toronto(-15);pyros(205.62);spotlights(-4,1.31);
 }
}
void closeShow(){
 if(t<167.81){
  concertColors(0);
  float f=ramp(165.94,167.81);
  stageCam(3,-.22+.47*f,.61,12.74-.45*f,32,-.056+.133*f,2.06);
  stadium(false,0,0,0,0,0,.41);
 }else if(t<169.69)manuscript();
 else if(t<173.58)graduate();
 else if(t<179.98)terminal();
 else if(t<184.51)crash();
 else if(t<186.815)eruption();
 else if(t<199.52)finale();
 else if(t<201.875)converted();
 else lastCall();
}
}
