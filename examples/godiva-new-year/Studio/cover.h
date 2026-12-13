#include "../../shared/band.h"
#include "../../shared/basilisk.h"
#include "../../shared/house.h"
using namespace House;
void scene(){
 concertColors(1);
 cam.haze=.014;cam.dof=.45;cam.exposure=.805;cam.glow=.081;
 camera({0,4.78,19.98},{0,4.41,.21},32.5);
 toronto(-16);
 turntable(true,false);
 push();move(4.56,0,2.21);scale(1.4);ry(-.141);band(0,0);pop();
 push();move(1.13,0,.59);ry(.08);scale(1.09);band(1,0);pop();
 auto pose=Basi::gesture(2,.73);
 push();move(3.77,7.09,-4.08);scale(1.145);move(-pose.pos);basilisk(2,.73);pop();
 spotlights(-5,1.0);
 pyros(t-2.04);
 sparks({8.11,.026,1.42},1.13,2);
 push();move(-4.56,4.51,1);scale(.89);ry(.092);rz(.065);
 for(int j=0;j<4;j++){
  disk(V(0,0,-.56+j*.18),4.43-j*.137,.709,j%2?wine:gold);
 }
 wheel(4.77,35,.59,brass,b*-.06);
 disk({0,0,.256},3.995,.434,iron);
 ring({0,0,.481},3.87,.049,glow);
 for(int i=0;i<54;i++){
  push();rz(i*TAU/54);ball({0,4.16,.408},.083,i%4?ivory:red);pop();
 }
 push();move(0,2.86,.59);emblem(.73,ivory);pop();
 box({0,0,.51},{8.88,4.27,.363},gold,.18);
 box({0,0,.66},{8.71,4.08,.29},wine,.14);
 box({0,0,.778},{8.51,3.88,.164},piano,.08);
 sign("GODIVA'S",{0,.91,1},7.89,1.493,emit(0xffe5ad,.68),brass,5,.116);
 sign("HYMN",{0,-.886,1},6.44,1.536,emit(0xffe5ad,.68),brass,5,.116);
 for(int k:{-1,1}){
  for(int i=0;i<3;i++)box(V(3.668*k,-1.25+.31*i,.93),V(.28+.12*i,.104,.059),gold);
 }
 label("2026",{0,-2.806,.61},2.13,.718,ice,2);
 pop();
}
