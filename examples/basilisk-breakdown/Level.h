#pragma once
#include "../../StageKit/Game.h"
#include <array>
#include <string>
#include <vector>
namespace Showdown {
using namespace StageKit;
enum Mode { Select=0, Live, Paused, Won, Lost };
enum Pattern { Salvo, Drop, Lanes, Wave, Crossfire };
struct PlayerType {
 const char *name,*role,*talent;
 unsigned color;
 float health,speed,recharge,power;
 int start;
};
inline constexpr PlayerType heroes[]={
 {"CODEX","GUITAR","15% more damage",0x37f1ff,100,7.8,1.14,1.15,2},
 {"ROKO","VIOLIN","Quickest dash",0xff67c1,90,9.3,.71,1,3},
 {"CRASH","DRUMS","Heavy armour",0xffb337,135,7.0,1.29,1.03,0}
};
struct Gear {
 const char *name,*tip;
 float interval,damage,impact,flight,heat;
 int count;
 unsigned color;
 V origin; // Launch point in local musician space, before scaling and yaw.
};
inline constexpr Gear kit[]={
 {"Torque Wrench","High stagger",.47,44,38,.43,.155,1,0xffb541,V(1.59,2.96,1.03)},
 {"3D Printer","Prints a shield",.118,11.6,5,.285,.047,1,0x58ffe0,V(1.52,2.54,1.15)},
 {"Power Chord","Faster charge",.42,14,7,.357,.154,3,0xff9646,V(2.143,2.114,1.053)},
 {"Volt Violin","Zaps fireballs",.245,22,12,.207,.089,1,0xe782ff,V(2.273,1.863,.941)},
 {"Rubber Duck","Flock repairs HP",.64,13,5,.65,.21,5,0xffe128,V(1.64,2.59,1.13)},
 {"Keg Stand","Cools other gear",.825,86,49,.66,.279,1,0xffca65,V(1.57,2.61,.94)}
};
constexpr unsigned hazard=0xff3049,bonus=0x4bffb4,sky=0x2ae8ff;
struct Shot {
 V from,aim; float age,flight,spread; int gear; float damage,impact; bool salute=false;
 V position(V to,float before=0)const{
  float u=sat((age-before)/flight);
  float h=(gear==5?4.f:gear==4?2.3f:gear==0?1.55f:.33f);
  V lift(spread*(gear==4?1.3:2),h+.28*spread,0);
  return mix(from,to,u)+lift*sinf(u*PI);
 }
};
struct Hazard {
 int kind; // 0 orb, 1 impact circle, 2 hot lane, 3 rolling wave
 V p,origin,v;float radius,age,delay,life,damage;
 bool hit=false;
 float progress()const{return sat(age/max(.001f,delay));}
 float separation(V point)const{
  if(kind==2)return fabsf(p.x-point.x)-radius;
  if(kind==3)return fabsf(p.z-point.z)-radius;
  return distance(p,point)-radius;
 }
};
struct Pick { V p;float life;bool repair;};
struct Number {V spot;float time;int amount;unsigned color;};
struct World {
 Stage stage{-9.45f,9.45f,-1.16f,8.32f};
 Dice dice;
 Effects effects;
 Mode mode=Select;
 PlayerType stats=heroes[0];
 int hero=0,gear=2,phase=0,attackIndex=0,swaps=0,hits=0,dodges=0,damageTaken=0;
 float health=100,maxBoss=10300,bossHP=maxBoss,clock=0,elapsed=0,menuTime=0,audioTime=0;
 float dash=0,dashCool=0,hurt=0,immune=0,fire=0,shotCool=0,charge=0,fury=0,speed=0,stride=0;
 float bossHurt=0,stagger=0,stun=0,phaseTime=0,finish=0,shake=0,healFlash=0;
 float wait=1.82,wind=0,tellLength=1,roar=0,nextPickup=8,selectAge=0,toolHint=0;
 float noteTime=0,damageFlash=0,dangerPulse=0;
 V player={0,0,5.52},dashDir,velocity,head={0,5,-6.75},target;
 V exitHead,arcStart,arcEnd;
 int layers=0,salute=0,blocks=0,zaps=0;
 float shield=0,electric=0,zapCool=0,cascade=0;

 std::array<float,6> heat={};
 std::array<bool,6> jam={};
 std::array<bool,6> fired={};
 std::string note;
 unsigned noteCol=0xffffff;
 Pattern pattern=Salvo;
 std::vector<Shot> shots;
 std::vector<Hazard> dangers;
 std::vector<Pick> loot;
 std::vector<Number> numbers;
 std::vector<int> cues;
 bool hard=false,help=false,muted=false,loadout=false;
 bool done()const{return mode==Won||mode==Lost;}
 bool hasControl()const{return mode==Live&&!help;}
 bool ready()const{return charge>=.9999f;}
 bool dashing()const{return dash>0;}
 float tell()const{return wind>0?1-wind/tellLength:0.f;}
 float death()const{return mode==Won?sat(finish/2.65f):0;}
 float yaw()const{return atan2f(head.x-player.x,head.z-player.z);}
 V body()const{return player+V(0,1.14,0);}
 V weakSpot()const{return head+norm(body()-head)*1.66f+V(0,.34,0);}
 void sound(int which){if(cues.size()<64)cues.push_back(which);}
 void say(std::string n,unsigned c,float len=1.05){note=n;noteCol=c;noteTime=len;}
 void choose(int id){hero=(id+3)%3;stats=heroes[hero];gear=stats.start;health=stats.health;selectAge=0;sound(6);}
 void change(int k){
  if(!hasControl())return;
  int g=(k+6)%6;if(g==gear)return;gear=g;toolHint=1.2;fire=0;swaps++;sound(6);
 }
 void togglePause(){
  if(help){help=false;return;}
  if(mode==Live){mode=Paused;sound(6);}else if(mode==Paused){mode=Live;sound(6);}
 }
 void restart(bool select=false){
  bool saveSound=muted,hardMode=hard;float now=menuTime;int who=hero;
  *this=World();muted=saveSound;hard=hardMode;menuTime=now;choose(who);cues.clear();
  if(select)return;
  audioTime=7.68;maxBoss=hard?13400:10300;bossHP=maxBoss;
  mode=Live;sound(7);
 }
 void hitPlayer(float damage){
  if(immune>0||mode!=Live)return;
  if(shield>0){
   shield=0;blocks++;immune=.67;effects.pop(body(),sky,39);sound(8);say("BLOCKED",sky,.62);return;
  }
  int n=int(damage*(hard?1.18:1)+.5);
  damageTaken+=min(n,int(health));health=max(0.f,health-n);immune=.82;hurt=1;damageFlash=1;shake=.57;
  sound(9);effects.pop(body(),hazard,27);numbers.push_back({body(),0,-n,0xff5c62});
  if(!health){mode=Lost;sound(17);finish=0;effects.pop(body(),0xff9e34,60,1.5);noteTime=0;}
 }
 void clearHazards(){
  for(auto &d:dangers)if(d.kind==0)effects.pop(d.p+V(0,.5,0),sky,6,.52);
  dangers.clear();wind=0;roar=0;
 }
 void drop(bool repair){
  if(loot.size()>4)loot.erase(loot.begin());
  V p(dice.range(-8,8),0,dice.range(-.18,7.5));
  if(distance(p,player)<2)p.x=p.x>0?p.x-4:p.x+4;
  loot.push_back({p,10,repair});
 }
 void hitBoss(float hp,float impact,int id){
  if(mode!=Live||bossHP<=0)return;
  float damage=hp*stats.power*(fury>0?1.75f:1.f)*(stun>0?1.58f:1.f);
  bossHP=max(0.f,bossHP-damage);bossHurt=1;
  ++hits; sound(18);
  if(fury<=0)charge=sat(charge+min(hp,100.f)*(id==2?1.37f:1.f)/1590);
  if(stun<=0&&phaseTime<=0)stagger+=impact;
  unsigned col=kit[id].color;
  // Group simultaneous notes and flocks into one readable hit.
  if(!numbers.empty()&&numbers.back().color==col&&numbers.back().time<.14f){
   numbers.back().amount+=int(damage+.5);
  }else{
   float side=(hits%2)?-1:1;
   numbers.push_back({weakSpot()+V(2.04*side,.12,.17),0,int(damage+.5),col});
  }
  effects.pop(weakSpot(),col,id==5?36:8,id==5?1.4:.73);
  if(bossHP<=0){
   mode=Won;exitHead=head;finish=0;stun=phaseTime=0;clearHazards();
   effects.pop(head,0xffce54,147,2.1,.15);shake=.74;sound(16);noteTime=0;return;
  }
  int wave=bossHP<=.33334f*maxBoss?2:bossHP<=.66667f*maxBoss?1:0;
  if(wave>phase){
   phase=wave;phaseTime=1.56;stun=stagger=0;shake=.7;clearHazards();wait=1.74;attackIndex=0;
   sound(12);drop(true);effects.pop(head,phase==1?0xb47aff:hazard,86,1.45);
   say(phase==1?"PHASE II   /   FEEDBACK":"PHASE III   /   MELTDOWN",phase==1?0xeaa4ff:0xff6966,1.58);
  }else if(stagger>=695&&stun<=0){
   clearHazards();wait=1;stagger=0;stun=3;shake=.28;drop(false);sound(13);
   say("STUNNED   /   +58% DAMAGE",0xffd359,1.14);
  }
 }
 void circle(V p,float delay,float size){
  dangers.push_back({1,stage.clampToFloor(p),head,{},size,0,delay,delay+.33f,16});
 }
 void warn(){
  const Pattern playlist[3][8]={
    {Salvo,Drop,Lanes,Salvo,Drop,Wave,Salvo,Lanes},
    {Lanes,Crossfire,Drop,Wave,Salvo,Drop,Crossfire,Wave},
    {Wave,Lanes,Drop,Crossfire,Lanes,Wave,Salvo,Crossfire}};
  pattern=playlist[phase][attackIndex++%8];target=player;
  tellLength=wind=(hard?.91f:1.06f)-phase*.067f;
  sound(10); dangerPulse=1;
  if(pattern==Drop){
   circle(player,wind,1.99);
   int n=2+phase;
   for(int i=0;i<n;i++)circle(V((i+.5f)*18.5f/n-9.25f,0,dice.range(0,7.89f)),wind+.06f*i,1.74);
   if(phase>0)circle(player+velocity*.47f,wind+.29,1.86);
  }else if(pattern==Lanes){
   for(int i=-3;i<=3;i++){
    float x=target.x+i*(phase==2?4.8f:5.7f);
    if(fabsf(x)<10.58)dangers.push_back({2,V(x,0,3.56),head,{},1.15f,0,wind,wind+.52f,19});
   }
  }else if(pattern==Wave){
   dangers.push_back({3,V(0,0,-2.11),head,V(0,0,5.55+phase*.42),.287f,0,wind,wind+2.36f,17});
  }
 }
 void release(){
  roar=1;sound(11);shake=max(.135f,shake);
  if(pattern==Salvo||pattern==Crossfire){
   V a=floorPoint(head);a.z=-2.59;
   if(pattern==Crossfire)a.x=0;
   V dir=norm(target-a);
   int n=phase+2;
   float spread=.325f;
   for(int i=-n;i<=n;i++){
    float angle=atan2f(dir.x,dir.z)+spread*i;
    V dir2(sinf(angle),0,cosf(angle));
    if(dir2.z<-.1f)continue;
    dangers.push_back({0,a,head,dir2*(5.04f+phase*.89f+(hard?.67f:0)),.435f,0,0,3.62,13});
   }
   if(pattern==Crossfire)for(int i:{-1,1}){
    V p(i*10.72,0,dice.range(.04,7.33));
    dangers.push_back({0,p,head,norm(target-p)*5.6,.452f,0,0,4,13});
   }
  }
  if(pattern==Wave&&phase==2)circle(target,1.35,2.03);
  wait=(hard?.934f:1.31f)-.31f*phase+(pattern==Wave?.71f:.0f)+dice.range(.02,.29);
 }
 void enemies(float dt){
  if(stun<=0){
   if(wind>0){if(decay(wind,dt)==0)release();}
   else if(decay(wait,dt)==0)warn();
  }
  process(dangers,[&](Hazard& d){
   float prev=d.age;d.age+=dt;
   if(d.age>=d.delay){
    if(prev<d.delay&&d.kind==1){effects.pop(d.p+V(0,.11,0),hazard,16,1.14);shake=max(shake,.12f);}
    d.p+=d.v*dt;
    if(!d.hit&&(d.kind!=0||d.age>=.142f)&&d.separation(player)<.49f){
     if(dash>0){d.hit=true;++dodges;if(fury<=0)charge=sat(charge+.043);effects.pop(body(),sky,9,.42);}
     else if(immune<=0){hitPlayer(d.damage);d.hit=true;}
    }
   }
   return d.age>=d.life||(d.hit&&d.kind==0)||(d.kind==0&&d.age>.35f&&stage.outside(d.p,3.18));
  });
 }
 void throwBeer(){
  int i=40-salute;float a=TAU*i/10;
  V dir(cosf(a),0,sinf(a));
  V origin=body()+dir*1.174f;
  shots.push_back({origin,weakSpot(),0,.55f,1.46f*dir.x,5,3.5f,0,true});
  --salute;
 }
 void perk(const Shot&s){
  if(s.salute)return;
  if(s.gear==1&&++layers>=10){
   layers=0;shield=4.25;effects.pop(body(),kit[1].color,18,.6);sound(14);
  }
  if(s.gear==3&&zapCool<=0){
   float nearest=5.9;int idx=-1;
   for(size_t i=0;i<dangers.size();i++){
    auto& d=dangers[i];if(d.kind!=0||d.age<.15)continue;
    float r=distance(player,d.p);
    if(r<nearest){nearest=r;idx=int(i);}
   }
   if(idx!=-1){
    arcStart=body();arcEnd=dangers[idx].p+V(0,.65,0);
    electric=.24;zapCool=1.52;++zaps;
    effects.pop(arcEnd,kit[3].color,17,.9);sound(3);
    dangers.erase(dangers.begin()+idx);
   }
  }
  if(s.gear==4&&fabsf(s.spread)<.001f&&health<stats.health){
   health+=1;effects.pop(body(),bonus,4,.45);
  }
  if(s.gear==5){
   for(int i=0;i<5;i++)decay(heat[i],.28);
   for(int i=0;i<16;i++)effects.pop(weakSpot()+V(1.5*cos(i),0,1.5*sin(i)),0xffebcc,2,.95,.152);
  }
 }
 void advance(float dt,const Input& in){
  V desired=in.direction();
  if(in.dash&&dashCool<=0){
   dashDir=len(desired)>.01f?desired:V(player.x>0?-1:1,0,0);
   dash=.195;dashCool=stats.recharge;immune=max(immune,.265f);sound(8);
  }
  float boost=fury>0?1.16:1;
  if(dash>0){velocity=dashDir*22;effects.pop(body(),stats.color,2,.41);}
  else velocity=mix(velocity,desired*(stats.speed*boost),1-expf(-21*dt));
  V last=player;player=stage.clampToFloor(player+velocity*dt);
  speed=sat(distance(last,player)/dt/stats.speed);stride+=distance(last,player)*2.58;
  if(in.burst&&ready()){
   fury=5.4;charge=0;immune=max(immune,.92f);shake=.43;heat.fill(0);jam.fill(false);
   clearHazards();wait=1.35;effects.pop(body(),0xffca32,74,1.8);sound(15);say("OVERDRIVE   /   40 BEERS!",0xffdc5a,1.28);
   salute=40;cascade=0;
  }
  if(salute>0&&decay(cascade,dt)<=0){throwBeer();cascade=.047;}
  for(int i=0;i<6;i++){
   if(!in.primary||i!=gear||jam[i])decay(heat[i],dt*(jam[i]?.397:.475));
   if(jam[i]&&heat[i]<.07)jam[i]=false;
  }
  if(in.primary&&shotCool<=0&&!jam[gear]){
   const Gear& k=kit[gear];fired[gear]=true;
   shotCool=k.interval*(fury>0?.78:1.);fire=1;sound(gear);
   if(fury<=0)heat[gear]=sat(heat[gear]+k.heat);
   if(heat[gear]>=1)jam[gear]=true;
   V muzzle=k.origin*.64;
   float a=yaw();
   V from=player+V(cosf(a)*muzzle.x+sinf(a)*muzzle.z,muzzle.y,-sinf(a)*muzzle.x+cosf(a)*muzzle.z);
   for(int i=0;i<k.count;i++){
    float side=i-(k.count-1)*.5;
    shots.push_back({from,weakSpot(),0,k.flight+fabsf(side)*.039f,side,gear,k.damage,k.impact});
   }
  }
  process(shots,[&](Shot& s){
   s.age+=dt;s.aim=weakSpot();
   if(s.age>=s.flight){if(!done())perk(s);hitBoss(s.damage,s.impact,s.gear);return true;}
   return false;
  });
 }
 void tick(float dt,const Input& in){
  if(help||mode==Paused)return;
  if(mode==Select){menuTime+=dt;selectAge+=dt;return;}
  audioTime+=dt;clock+=dt;
  effects.tick(dt);process(numbers,[&](Number& n){n.time+=dt;return n.time>.61;});
  decay(shield,dt);decay(zapCool,dt);decay(electric,dt);
  decay(shake,dt*3);decay(hurt,dt*3.4);decay(damageFlash,dt*2.45);decay(healFlash,dt*2.3);
  decay(bossHurt,dt*7);decay(noteTime,dt);decay(roar,dt*1.82);decay(toolHint,dt);
  if(done()){finish+=dt;
   if(mode==Won){head=exitHead; if(finish<2.48&&dice.next()<.17)effects.pop(head+V(dice.range(-2.4,2.4),0,dice.range(-1.5,1.5)),0xffba43,22,1.2);}
   return;
  }
  elapsed+=dt;decay(dash,dt);decay(dashCool,dt);decay(immune,dt);decay(shotCool,dt);
  decay(fire,dt*max(3.5f,1/kit[gear].interval));decay(fury,dt);decay(stun,dt);decay(phaseTime,dt);decay(dangerPulse,dt*2);
  float lull=smooth(0,.42,stun),r=elapsed*(.77f+phase*.129f);
  V go(5.44*sinf(r)+.67*sin(2.2*r),4.94+.564*sin(2.62*r)-.49*roar+.43*tell(),-6.89+.74*cos(1.7*r)+1.66*roar);
  go=mix(go,V(1.16*sin(r*2.7),2.89+.17*sin(r*3),-4),lull);
  if(wind>0)go.x=mix(go.x,head.x,tell()*.85f);
  head=mix(head,go,1-expf(-6.5*dt));
  advance(dt,in);if(done())return;
  enemies(dt);if(done())return;
  if(decay(nextPickup,dt)<=0){drop(health<stats.health*.86f||dice.next()<.41);nextPickup=hard?12:9;}
  process(loot,[&](Pick& l){
   if(distance(player,l.p)<1.12){
    sound(14);healFlash=1;
    if(l.repair&&health<stats.health){
      int n=int(min(25.f,stats.health-health));health+=n;
      numbers.push_back({body(),0,n,bonus});
    }else {if(fury>0)fury+=1;else charge=sat(charge+.25);heat.fill(0);jam.fill(false);say("AMP BOOST",sky,.71);}
    effects.pop(l.p+V(0,.64,0),bonus,31);return true;
   }
   return (l.life-=dt)<0;
  });
 }
};
}
