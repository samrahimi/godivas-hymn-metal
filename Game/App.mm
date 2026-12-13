#include "Game.h"
#include "Bake.h"
#include <cassert>
using namespace Showdown;
namespace LiveApp {
constexpr int screenWidth=1600;
bool smoke=false,quiet=false;
double now(){return CACurrentMediaTime();}
struct Session final : StageKit::Application {
 AudioGame::Mixer audio;
 StageKit::Input input;
 World g;
 Neon::Hud hud;
 bool trigger=false,background=false;
 double debugStart=0,scrollTime=0;
 void paintUI(CGContextRef ctx) override {hud.draw(ctx,g);}
 void start() override {
  hud.init();
  NSUserDefaults *defaults=NSUserDefaults.standardUserDefaults;
  hud.record[0]=[defaults floatForKey:@"FastestClear"];hud.record[1]=[defaults floatForKey:@"FastestEncore"];
  g.muted=quiet||[defaults boolForKey:@"Muted"];
  audio.mute(g.muted);audio.init();
 }
 void sync(){
  int m=(background||g.help)?2:int(g.mode);
  audio.mode(m);
  for(int k:g.cues)audio.play(k);
  g.cues.clear();
 }
 void release(){input={};releaseKeys();trigger=false;}
 void run(bool select){
  release();g.restart(select);resetClock();
  // A retry from the pause overlay starts a new soundtrack.
  if(!select)audio.mode(0);
  sync();
 }
 void click(int id){
  using namespace Neon;
  if(id==Mute){
   g.muted=!g.muted;audio.mute(g.muted);
   if(!smoke)[NSUserDefaults.standardUserDefaults setBool:g.muted forKey:@"Muted"];
  }else if(g.help){
   if(id==Back)g.help=false;
   else if(id==How||id==GearList){
    if(g.loadout==(id==GearList))g.help=false;else g.loadout=(id==GearList);
   }
  }
  else if(id==How||id==GearList){g.help=true;g.loadout=id==GearList;release();}
  else if(id==Prev||id==Next){
   int d=id==Prev?-1:1;
   if(g.mode==Select)g.choose(g.hero+d);else if(g.hasControl())g.change(g.gear+d);
  }
  else if((id==Pause||id==Continue)&&(g.mode==Live||g.mode==Paused)){g.togglePause();release();}
  else if((id==Start&&g.mode==Select)||(id==Restart&&(g.done()||g.mode==Paused)))run(false);
  else if(id==Home&&g.mode!=Select)run(true);
  else if(id>=Artist0&&id<=Artist2&&g.mode==Select)g.choose(id-Artist0);
  else if((id==Hard||id==Easy)&&g.mode==Select){g.hard=(id==Hard);g.sound(6);}
  else if(g.hasControl()){
   if(id==Special)input.burst=true;
   else if(id==Dash)input.dash=true;
   else if(id>=Slot&&id<Slot+6)g.change(id-Slot);
   else trigger=true;
  }
  sync();
 }
 void key(int k,bool down,bool repeat) override {
  using namespace Neon;
  if(!down||repeat)return;
  bool enter=k==36||k==76,back=k==53||k==35;
  const int slots[]={18,19,20,21,23,22};
  if(k==46){click(Mute);return;}
  if((k==4||k==5)&&!g.done()){click(k==4?How:GearList);return;}
  if(g.help){if(back||enter||k==49)click(Back);return;}
  if(g.mode==Select){
   if(k==123||k==0||k==12)g.choose(g.hero-1);
   else if(k==124||k==2||k==14)g.choose(g.hero+1);
   else if(k==125||k==126||k==1||k==13)click(g.hard?Easy:Hard);
   else if(enter||k==49)click(Start);
   else for(int j=0;j<3;j++)if(k==slots[j])g.choose(j);
  }else if(g.mode==Live){
   if(back)click(Pause);
   else if(k==49)input.dash=true;
   else if(k==40||k==7)input.burst=true;
   else if(k==12)g.change(g.gear-1);
   else if(k==14)g.change(g.gear+1);
   else for(int j=0;j<6;j++)if(k==slots[j])g.change(j);
  }else{
   if(k==48||(g.done()&&back))click(Home);
   else if(k==15||(g.done()&&enter))click(Restart);
   else if((enter||back)&&g.mode==Paused)click(Continue);
  }
 }
 void focus(bool active) override {
  if(!active&&g.mode==Live)g.mode=Paused;
  background=!active;release();sync();
 }
 bool pointer(float x,float y) override {
  hud.mx=x;hud.my=y;
  return hud.at(x,y)>0;
 }
 void button(int index,bool down) override {
  if(index==0){
   if(down)click(hud.at(hud.mx,hud.my));
   else trigger=false;
  }else if(index==1&&down&&g.hasControl())input.burst=true;
 }
 void scroll(float delta) override {
  double at=now();
  if(g.hasControl()&&at-scrollTime>=.136&&fabs(delta)>.13){
   g.change(g.gear+(delta>0?-1:1));scrollTime=at;
  }
 }
 void tick(float dt) override {
  auto movement=movementKeys();
  input.up=movement.up;input.down=movement.down;
  input.left=movement.left;input.right=movement.right;
  input.primary=trigger||held(38)||held(3);
  Mode was=g.mode;
  g.tick(dt,input);input.consumed();
  if(was==Live&&g.mode==Won){
   float& best=hud.record[g.hard];
   if(!best||best>g.elapsed){
    best=g.elapsed;if(!smoke)[NSUserDefaults.standardUserDefaults setFloat:best forKey:g.hard?@"FastestEncore":@"FastestClear"];
   }
  }
 }
 void draw() override {
  sync();
  Rooftop::draw(g);
 }
 void frame(int n) override {
  if(!smoke)return;
  auto press=[&](int k){dispatchKey(k,true);dispatchKey(k,false);};
  if(n==1)debugStart=now();
  if(n==3){press(4);assert(g.help);}
  if(n==5){press(5);assert(g.help&&g.loadout);}
  if(n==6){press(36);assert(!g.help);}
  if(n==10){pointer(367,485);button(0,true);button(0,false);assert(g.hero==1);}
  if(n==14){press(124);assert(g.hero==2);}
  if(n==16){press(36);assert(g.mode==Live);}
  if(n==18){dispatchKey(0,true);dispatchKey(38,true);}
  if(n==43){press(49);press(14);assert(g.gear==1);}
  if(n==58){press(53);assert(g.mode==Paused);}
  if(n==62){press(53);assert(g.mode==Live);}
  if(n==64){dispatchKey(2,true);dispatchKey(38,true);}
  if(n==82){g.charge=1;press(40);}
  if(n==85){assert(g.fury>0);g.phase=1;}
  if(n==111){press(23);assert(g.gear==4);}
  if(n==169){assert(g.hits>0);press(53);press(15);assert(g.health==g.stats.health&&g.mode==Live);}
  if(n==177){g.hitBoss(50000,0,5);assert(g.mode==Won);}
  if(n==179){g.finish=3;}
  if(n==182){press(15);g.hitPlayer(500);assert(g.mode==Lost);}
  if(n==184){g.finish=2;}
  if(n==187){press(48);assert(g.mode==Select);}
  if(n==190){
   fprintf(stderr,"Live smoke test passed. %.2f fps, 190 frames.\n",189/(now()-debugStart));
   quit();
  }
 }
};
}
int main(int argc,char **args){
 @autoreleasepool {
  [NSApplication sharedApplication];
  NSString *folder=NSBundle.mainBundle.resourcePath;
  if(![NSFileManager.defaultManager changeCurrentDirectoryPath:folder])return 2;
  Godiva::load();
  string option=argc>1?args[1]:"";
  if(option=="--bake"&&[NSFileManager.defaultManager fileExistsAtPath:@"Tile0.png"])return 2;
  if(option=="--bake"||(option=="--preview"&&argc>2)){
    auto gpu=MTLCreateSystemDefaultDevice();
    if(!gpu)return 2;
    StageKit::Renderer r;r.init(gpu,option=="--bake"?640:1600,Godiva::atlas());
    if(option=="--bake"){
     Bake::icons(r);
     StageKit::Renderer icon;icon.init(gpu,1824,Godiva::atlas());
     Bake::badge(icon);
    }else{
     Neon::Hud ui;ui.init();World g;
     r.paintUI=[&](CGContextRef ctx){ui.draw(ctx,g);};
     Bake::tests(r,g,[NSString stringWithUTF8String:args[2]]);
    }
    return 0;
  }
  LiveApp::smoke=option=="--smoke";
  LiveApp::quiet=LiveApp::smoke||option=="--quiet";
  LiveApp::Session session;
  return StageKit::runWindow(session,"Basilisk Breakdown",Godiva::atlas(),LiveApp::screenWidth,LiveApp::smoke);
 }
}
