#pragma once
#include "Level.h"
// Deterministic input policies for tests and optional offline replays.
namespace Showdown {
enum Strategy{ Idle, Stand, Strafe, Casual, Dodge };
struct Pilot {
 int dir,zdir,run,fixedGear;
 Strategy s;
 Input in;
 Pilot(int route,Strategy policy,int single=-1):dir((route%2)?1:-1),zdir((route%3)?1:-1),run(route),fixedGear(single),s(policy){}
 void step(World& w,int frame){
  if(frame%20==0){
   in={};
   in.primary=s!=Idle;
   if(s>=Strafe) {
    if(w.player.x>7.4f+.4f*(run%5))dir=-1;
    if(w.player.x<-7.4f-.4f*(run%5))dir=1;
    if(w.player.z>7)zdir=-1;
    if(w.player.z<.5)zdir=1;
    in.right=dir==1;in.left=dir==-1;
    if((frame/20+run)%4==0){in.down=zdir==1;in.up=zdir==-1;}
    if(s>=Casual){
     for(const auto& l:w.loot)if(distance(w.player,l.p)<(s==Casual?4.4f:6.f)){
      in.right=l.p.x>w.player.x+.6;in.left=l.p.x<w.player.x-.6;
      in.down=l.p.z>w.player.z+.6;in.up=l.p.z<w.player.z-.6;break;
     }
     for(auto h:w.dangers) {
      if(s==Casual&&(frame/20+run)%3==0)continue;
      if(h.hit || h.delay-h.age>.18f || h.age>=h.life)continue;
      h.p+=h.v*.15f;
      if(h.separation(w.player)<.92f){
       in.dash=true;
       if(h.kind==3){in.up=true;in.down=false;}
      }
     }
    }
    in.burst=w.ready();
   }
   if(s>=Strafe && fixedGear<0 && (w.jam[w.gear]||w.heat[w.gear]>.80f))w.change(w.gear+1);
  }
  w.tick(StageKit::Clock::step,in);in.consumed();
 }
};
}
