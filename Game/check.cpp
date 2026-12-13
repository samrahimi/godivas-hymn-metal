// Combat regression tests. No renderer, sound output, or recorded input required.
#include "../Studio/stage.h"
#include "../Studio/band.h"
#include "../Studio/basilisk.h"
#include "../Studio/house.h"
#include "Fighters.h"
#include "Level.h"
#include <cstdlib>
#include "Playtest.h"

using namespace Showdown;

namespace {
constexpr float dt=StageKit::Clock::step;
#define require(condition) do { if (!(condition)) { \
 fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#condition);std::exit(1); \
} } while (false)

World start(int hero=0,bool hard=false) {
 World w;
 w.choose(hero);
 w.hard=hard;
 w.restart();
 require(w.hero==hero && w.gear==heroes[hero].start && w.mode==Live);
 require(w.health==heroes[hero].health && w.bossHP==w.maxBoss);
 return w;
}
void advance(World& w,int ticks,Input in={}) {
 for(int i=0;i<ticks;i++){w.tick(dt,in);in.consumed();w.cues.clear();}
}
void controls(){
 Clock c;
 int steps=0;
 for(int i=0;i<60;i++)c.update(1./60.,[&](float d){require(d==dt);steps++;});
 require(steps==120);
 World w=start(1,true);
 w.muted=true;
 Input in;
 in.dash=in.right=in.primary=true;
 advance(w,1,in);
 require(w.dashing() && w.shots.size()==1 && w.dashCool>0 && w.shotCool>0);
 float recharge=w.dashCool;
 advance(w,1,in);
 require(w.dashCool<recharge && w.shots.size()==1);
 w.circle(w.player,1,2);
 w.togglePause();
 float frozen=w.clock;
 V p=w.player;
 w.change(0);
 advance(w,180,in);
 require(w.mode==Paused && w.clock==frozen && w.gear==heroes[1].start);
 require(len(p-w.player)==0 && w.dangers.size()==1 && w.dangers.front().age==0);
 w.togglePause();
 w.help=true;
 advance(w,180,in);
 require(w.clock==frozen);
 w.togglePause();
 advance(w,120,in);
 require(w.clock>frozen && w.dashCool<=0 && !w.stage.outside(w.player,0));
 w.hitPlayer(999);
 require(w.mode==Lost && !w.health);
 advance(w,120,in);
 require(w.mode==Lost && w.health==0);
 w.restart();
 require(w.hero==1 && w.hard && w.muted && w.mode==Live);
 require(w.elapsed==0 && w.dangers.empty() && w.shots.empty() && w.hits==0 && w.damageTaken==0);
 w.restart(true);
 advance(w,180,in);
 require(w.mode==Select && w.elapsed==0);
}
void gearTests(){
 for(int hero=0;hero<3;hero++)for(int g=0;g<6;g++){
  World w=start(hero);
  w.wait=99;
  w.change(g);
  Input in;in.primary=true;
  advance(w,1,in);
  require(w.shots.size()==size_t(kit[g].count) && w.fired[g]);
  require(w.heat[g]>0 && w.shotCool>0);
  advance(w,100);
  require(w.hits==kit[g].count && w.shots.empty() && w.bossHP<w.maxBoss);
  for(int i=0;i<720 && !w.jam[g];i++)advance(w,1,in);
  require(w.jam[g]);
  w.change(g+1);
  advance(w,420);
  require(!w.jam[g] && w.heat[g]==0);
 }
}
void perks(){
 World w=start();
 w.wait=99;
 auto impact=[&](int id){
  const auto& item=kit[id];
  w.shots.push_back({w.body(),w.head,1,.12,0,id,item.damage,item.impact});
  advance(w,1);
 };
 for(int i=0;i<9;i++)impact(1);
 require(w.shield==0);
 impact(1);require(w.shield>0&&w.layers==0);
 w.hitPlayer(28);
 require(w.blocks==1&&w.health==w.stats.health&&w.shield==0);
 w.immune=0;
 w.hitPlayer(10);impact(4);
 require(w.health==w.stats.health-9);
 w.dangers.push_back({0,w.player+V(2,0,-2),w.head,{},.42,.21,0,3.9,12});
 impact(3);require(w.zaps==1&&w.dangers.empty()&&w.electric>0);
 w.heat[2]=.65;impact(5);require(w.heat[2]<.40);
 w=start();w.wait=99;w.charge=1;
 Input in;in.burst=true;
 advance(w,360,in);
 require(w.salute==0&&w.hits==40&&w.shots.empty());
 require(w.fury>0&&w.bossHP<w.maxBoss&&w.charge==0);
}
void hazards(){
 for(int phase=0;phase<3;phase++){
  unsigned seen=0;
  for(int k=0;k<8;k++) {
   World w=start();w.phase=phase;w.attackIndex=k;
   w.warn();
   seen|=1u<<int(w.pattern);
   require(w.wind>0 && w.tellLength==w.wind);
   advance(w,int(w.tellLength/dt)-1);
   require(w.health==w.stats.health);
   advance(w,225);
   require(w.damageTaken>0);
  }
  require((seen&15)==15);
  if(phase)require((seen&(1u<<Crossfire))!=0);
 }
 World w=start();
 w.circle(w.player,.20,2.0);
 advance(w,18);
 require(w.health==w.stats.health);
 Input dodge;dodge.dash=true;
 advance(w,36,dodge);
 require(w.dodges==1 && w.health==w.stats.health && w.charge>0);
 w.hitPlayer(14);w.hitPlayer(14);
 require(w.damageTaken==14);
 w.loot.push_back({w.player,2,true});
 advance(w,1);
 require(w.health==w.stats.health && w.loot.empty());
 w.charge=1;w.heat.fill(.9f);w.jam.fill(true);w.circle(w.player,.1f,3);
 Input boost;boost.burst=true;
 advance(w,1,boost);
 require(w.fury>0 && !w.ready() && w.dangers.empty());
 for(int i=0;i<6;i++)require(!w.heat[i] && !w.jam[i]);
 w.hitBoss(1,800,0);
 require(w.stun>0);
 w.hitBoss(50000,1,2);
 require(w.mode==Won && w.bossHP==0 && w.dangers.empty());
 advance(w,400);
 require(w.death()==1 && w.mode==Won);
}

float sampleHealth[2]={};
struct Result { bool won; float time,life; int hurt,dodges,swaps; };

// Scripted keyboard decisions, six per second. Stand holds fire without moving.
// Strafe adds movement, cycling tools near overheat, and immediate overdrive.
// Casual looks for nearby pickups and skips a third of dodge opportunities.
// Focused (Dodge) looks farther for pickups and checks every dodge opportunity.
// These deterministic cases measure tuning changes, not human win rates.
Result simulate(int hero,bool hard,Strategy s,int run,int fixedGear=-1) {
 World w=start(hero,hard);
 if(sampleHealth[hard]>0)w.maxBoss=w.bossHP=sampleHealth[hard];
 if(fixedGear>=0)w.change(fixedGear);
 Pilot pilot(run,s,fixedGear);
 for(int frame=0;frame<120*180 && !w.done();frame++){
  pilot.step(w,frame);
  w.cues.clear();
  require(!w.stage.outside(w.player,0));
  require(w.health>=0 && w.health<=w.stats.health && w.bossHP>=0 && w.bossHP<=w.maxBoss);
  require(w.phase<=2 && w.charge>=0 && w.charge<=1 && w.effects.bits.size()<=600);
 }
 require(w.done());
 if(s<=Stand && !sampleHealth[hard])require(w.mode==Lost);
 if(w.mode==Won)require(w.phase==2 && w.health>0 && w.bossHP==0);
 return {w.mode==Won,w.elapsed,w.health,w.damageTaken,w.dodges,w.swaps};
}
void balance(){
 constexpr int rounds=10;
 printf("Mode    Hero  Stand+fire    Strafe   Casual  Focused  Casual win  HP left   Damage   Dodges   Swaps\n");
 for(int hard=0;hard<2;hard++)for(int h=0;h<3;h++){
  simulate(h,hard,Idle,0);
  auto stationary=simulate(h,hard,Stand,0);
  int strafe=0,focused=0,wins=0;
  float seconds=0,hp=0,hurt=0,dodges=0,swaps=0;
  for(int r=0;r<rounds;r++) {
   strafe+=simulate(h,hard,Strafe,r).won;
   focused+=simulate(h,hard,Dodge,r).won;
   auto game=simulate(h,hard,Casual,r);
   wins+=game.won;
   seconds+=game.won?game.time:0;hp+=game.life;hurt+=game.hurt;dodges+=game.dodges;swaps+=game.swaps;
  }
  printf("%-7s %-5s %s %4.1fs      %2d/%d    %2d/%d   %2d/%d      %5.1fs   %6.1f   %6.1f   %6.1f   %5.1f\n",
         hard?"Hard":"Normal",heroes[h].name,stationary.won?"WIN ":"loss",stationary.time,
         strafe,rounds,wins,rounds,focused,rounds,seconds/max(1,wins),hp/rounds,hurt/rounds,dodges/rounds,swaps/rounds);
  if(!hard && !sampleHealth[hard])require(wins>=rounds/2);
 }
 puts("Single-tool normal runs, focused movement, no swaps");
 for(int g=0;g<6;g++){
  printf("%-14s",kit[g].name);
  for(int h=0;h<3;h++){
   auto r=simulate(h,false,Dodge,0,g);
   printf("  %s %s %5.1fs",heroes[h].name,r.won?"win ":"loss",r.time);
  }
  puts("");
 }
}
}
int main(int argc,char** argv){
 if(argc!=1&&argc!=3) {
   fprintf(stderr,"usage: ./test [normalBossHP hardBossHP]\n");
   return 2;
 }
 if(argc==3){
  for(int mode=0;mode<2;mode++) {
   sampleHealth[mode]=std::atoi(argv[mode+1]);
   require(sampleHealth[mode]>0);
  }
  printf("Trial boss HP: %.0f normal, %.0f hard\n",sampleHealth[0],sampleHealth[1]);
 }
 controls();gearTests();perks();hazards();balance();
 puts("Battle checks passed.");
}
