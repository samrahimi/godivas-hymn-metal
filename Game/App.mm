#include "Game.h"
#include "Bake.h"
#include <unistd.h>
using namespace Showdown;
namespace LiveApp {
constexpr int screenWidth=1600;
bool smoke=false,quiet=false;
double now(){return CACurrentMediaTime();}
struct Session {
 StageKit::Renderer renderer;
 AudioGame::Mixer audio;
 StageKit::Input input;
 StageKit::Clock engine;
 World g;
 Neon::Hud hud;
 std::array<bool,128> keys={};
 bool trigger=false,background=false;
 double last=0,scrollTime=0;
 void start(id<MTLDevice> dev){
  renderer.init(dev,screenWidth);
  renderer.paintUI=[this](CGContextRef ctx){hud.draw(ctx,g);};
  hud.init();
  NSUserDefaults *defaults=NSUserDefaults.standardUserDefaults;
  hud.record[0]=[defaults floatForKey:@"FastestClear"];hud.record[1]=[defaults floatForKey:@"FastestEncore"];
  g.muted=quiet||[defaults boolForKey:@"Muted"];
  audio.mute(g.muted);audio.init();last=now();
 }
 void sync(){
  int m=(background||g.help)?2:int(g.mode);
  audio.mode(m);
  for(int k:g.cues)audio.play(k);
  g.cues.clear();
 }
 void release(){input={};keys.fill(false);trigger=false;}
 void run(bool select){
  release();g.restart(select);engine.carry=0;last=now();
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
 void key(int k,bool held,bool repeat=false){
  using namespace Neon;
  if(k<0||k>=128)return;
  keys[k]=held;
  if(!held||repeat)return;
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
 void focus(bool active){
  if(!active&&g.mode==Live)g.mode=Paused;
  background=!active;release();sync();last=now();
 }
 void frame(id<CAMetalDrawable> drawable){
  double at=now(),delta=at-last;last=at;
  input.up=keys[13]||keys[126];input.down=keys[1]||keys[125];input.left=keys[0]||keys[123];input.right=keys[2]||keys[124];
  input.primary=trigger||keys[38]||keys[3];
  Mode was=g.mode;
  if(!background)engine.update(delta,[&](float dt){g.tick(dt,input);input.consumed();});
  if(was==Live&&g.mode==Won){
   float& best=hud.record[g.hard];
   if(!best||best>g.elapsed){
    best=g.elapsed;if(!smoke)[NSUserDefaults.standardUserDefaults setFloat:best forKey:g.hard?@"FastestEncore":@"FastestClear"];
   }
  }
  sync();
  Rooftop::draw(g);
  renderer.render(drawable.texture,drawable);
 }
};
}
@interface ShowView : MTKView <MTKViewDelegate,NSWindowDelegate> {
 LiveApp::Session scene;
 NSTrackingArea* area;
 double debugStart;
}
- (void)begin;
@end
@implementation ShowView
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)acceptsFirstMouse:(NSEvent *)event{return YES;}
-(void)begin{
 self.colorPixelFormat=MTLPixelFormatBGRA8Unorm;
 self.framebufferOnly=YES;
 self.preferredFramesPerSecond=60;
 self.paused=YES;
 self.enableSetNeedsDisplay=NO;
 self.autoResizeDrawable=YES;
 scene.start(self.device);
 self.delegate=self;
 self.paused=NO;
}
-(void)mtkView:(MTKView *)view drawableSizeWillChange:(CGSize)size{}
-(void)drawInMTKView:(MTKView *)view{
 @autoreleasepool {
  id<CAMetalDrawable> draw=view.currentDrawable;
  if(!draw)return;
  if(LiveApp::smoke){
   const int n=scene.renderer.frames;
   auto press=[&](int k){scene.key(k,true);scene.key(k,false);};
   if(n==1)debugStart=LiveApp::now();
   if(n==3){press(4);assert(scene.g.help);}
   if(n==5){press(5);assert(scene.g.help&&scene.g.loadout);}
   if(n==6){press(36);assert(!scene.g.help);}
   if(n==10){scene.click(scene.hud.at(367,485));assert(scene.g.hero==1);}
   if(n==14){press(124);assert(scene.g.hero==2);}
   if(n==16){press(36);assert(scene.g.mode==Live);}
   if(n==18){scene.key(0,true);scene.key(38,true);}
   if(n==43){press(49);press(14);assert(scene.g.gear==1);}
   if(n==58){press(53);assert(scene.g.mode==Paused);}
   if(n==62){press(53);assert(scene.g.mode==Live);}
   if(n==64){scene.key(2,true);scene.key(38,true);}
   if(n==82){scene.g.charge=1;press(40);}
   if(n==85){assert(scene.g.fury>0);scene.g.phase=1;}
   if(n==111){press(23);assert(scene.g.gear==4);}
   if(n==169){assert(scene.g.hits>0);press(53);press(15);assert(scene.g.health==scene.g.stats.health&&scene.g.mode==Live);}
   if(n==177){scene.g.hitBoss(50000,0,5);assert(scene.g.mode==Won);}
   if(n==179){scene.g.finish=3;}
   if(n==182){press(15);scene.g.hitPlayer(500);assert(scene.g.mode==Lost);}
   if(n==184){scene.g.finish=2;}
   if(n==187){press(48);assert(scene.g.mode==Select);}
   if(n==190){
    scene.renderer.wait();fprintf(stderr,"Live smoke test passed. %.2f fps, 190 frames.\n",189/(LiveApp::now()-debugStart));
    [NSApp terminate:nil];return;
   }
  }
  scene.frame(draw);
 }
}
-(void)keyDown:(NSEvent*)e{
 if(e.modifierFlags&NSEventModifierFlagCommand){[super keyDown:e];return;}
 scene.key(e.keyCode,true,e.isARepeat);
}
-(void)keyUp:(NSEvent*)e{scene.key(e.keyCode,false);}
-(void)updateTrackingAreas {
 [super updateTrackingAreas];
 if(area)[self removeTrackingArea:area];
 area=[[NSTrackingArea alloc] initWithRect:NSZeroRect options:NSTrackingMouseEnteredAndExited|NSTrackingMouseMoved|NSTrackingActiveInKeyWindow|NSTrackingInVisibleRect owner:self userInfo:nil];
 [self addTrackingArea:area];
}
-(int)which:(NSEvent*)event{
 NSPoint p=[self convertPoint:event.locationInWindow fromView:nil];NSSize size=self.bounds.size;
 double s=min(size.width/1600,size.height/900);if(s<=0)return 0;
 float x=(p.x-size.width*.5)/s+800,y=(size.height*.5-p.y)/s+450;
 scene.hud.mx=x;scene.hud.my=y;
 if(x<0||y<0||x>=1600||y>=900)return -1;
 return scene.hud.at(x,y);
}
-(void)mouseMoved:(NSEvent*)e{int action=[self which:e];[(action>0?NSCursor.pointingHandCursor:NSCursor.arrowCursor) set];}
-(void)mouseExited:(NSEvent*)e{scene.hud.mx=scene.hud.my=-1;[NSCursor.arrowCursor set];}
-(void)mouseDown:(NSEvent*)e{int idn=[self which:e];if(idn>=0)scene.click(idn);}
-(void)mouseDragged:(NSEvent*)e{[self which:e];}
-(void)mouseUp:(NSEvent*)e{scene.trigger=false;}
-(void)rightMouseDown:(NSEvent*)e{if(scene.g.hasControl())scene.input.burst=true;}
-(void)scrollWheel:(NSEvent*)e{
 if(e.momentumPhase!=NSEventPhaseNone||!scene.g.hasControl())return;
 double now=LiveApp::now();
 if(now-scene.scrollTime>=.136&&fabs(e.scrollingDeltaY)>.13){
  scene.g.change(scene.g.gear+(e.scrollingDeltaY>0?-1:1));scene.scrollTime=now;
 }
}
-(void)windowDidResignKey:(NSNotification *)n{
 if(!LiveApp::smoke){scene.focus(false);self.paused=YES;}
}
-(void)windowDidBecomeKey:(NSNotification *)n{
 if(!LiveApp::smoke){scene.focus(true);self.paused=NO;}
}
-(void)windowWillClose:(NSNotification *)n{self.paused=YES;[NSApp terminate:nil];}
@end

@interface Concert : NSObject <NSApplicationDelegate>
@property(strong) NSWindow *window;
@property(strong) ShowView *view;
@end
@implementation Concert
-(BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)sender{return YES;}
-(void)applicationDidFinishLaunching:(NSNotification*)n{
 @autoreleasepool{
  auto gpu=MTLCreateSystemDefaultDevice();
  if(!gpu){NSAlert *alert=[NSAlert new];alert.messageText=@"A Metal-capable Mac is required.";[alert runModal];[NSApp terminate:nil];return;}
  NSRect area=NSScreen.mainScreen.visibleFrame;
  double width=floor(min(1360.,min(area.size.width*.89,(area.size.height-70)*1.61)));
  NSRect rect=NSMakeRect(0,0,width,width*9/16);
  NSUInteger style=NSWindowStyleMaskTitled|NSWindowStyleMaskResizable|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable;
  self.window=[[NSWindow alloc] initWithContentRect:rect styleMask:style backing:NSBackingStoreBuffered defer:NO];
  self.window.title=@"Basilisk Breakdown";
  self.window.releasedWhenClosed=NO;
  self.window.minSize=NSMakeSize(800,489);
  self.window.collectionBehavior=NSWindowCollectionBehaviorFullScreenPrimary;
  self.window.backgroundColor=[NSColor colorWithRed:.03 green:.03 blue:.08 alpha:1];
  self.window.acceptsMouseMovedEvents=YES;
  self.view=[[ShowView alloc] initWithFrame:rect device:gpu];
  self.window.contentView=self.view;
  self.window.delegate=self.view;
  [self.view begin];[self.window center];[self.window makeKeyAndOrderFront:nil];
  [self.window makeFirstResponder:self.view];[NSApp activateIgnoringOtherApps:YES];
 }
}
@end
int main(int argc,char **args){
 @autoreleasepool {
  [NSApplication sharedApplication];
  NSString *folder=NSBundle.mainBundle.resourcePath;
  if(![NSFileManager.defaultManager changeCurrentDirectoryPath:folder])return 2;
  string option=argc>1?args[1]:"";
  if(option=="--bake"&&[NSFileManager.defaultManager fileExistsAtPath:@"Tile0.png"])return 2;
  if(option=="--bake"||(option=="--preview"&&argc>2)){
    auto gpu=MTLCreateSystemDefaultDevice();
    if(!gpu)return 2;
    StageKit::Renderer r;r.init(gpu,option=="--bake"?640:1600);
    if(option=="--bake"){
     Bake::icons(r);
     StageKit::Renderer icon;icon.init(gpu,1824);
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
  [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
  NSMenu *bar=[[NSMenu alloc] init];auto root=[[NSMenuItem alloc] init];
  [bar addItem:root];NSMenu *menu=[NSMenu new];root.submenu=menu;
  [menu addItemWithTitle:@"Hide Basilisk Breakdown" action:@selector(hide:) keyEquivalent:@"h"];
  [menu addItemWithTitle:@"Minimize" action:@selector(performMiniaturize:) keyEquivalent:@"m"];
  [menu addItemWithTitle:@"Close" action:@selector(performClose:) keyEquivalent:@"w"];
  [menu addItem:[NSMenuItem separatorItem]];
  [menu addItemWithTitle:@"Quit Basilisk Breakdown" action:@selector(terminate:) keyEquivalent:@"q"];
  NSMenuItem *viewItem=[NSMenuItem new];[bar addItem:viewItem];NSMenu *viewMenu=[[NSMenu alloc] initWithTitle:@"View"];
  viewItem.submenu=viewMenu;
  auto item=[viewMenu addItemWithTitle:@"Enter Full Screen" action:@selector(toggleFullScreen:) keyEquivalent:@"f"];
  item.keyEquivalentModifierMask=NSEventModifierFlagControl|NSEventModifierFlagCommand;
  NSApp.mainMenu=bar;
  Concert *delegate=[Concert new];NSApp.delegate=delegate;[NSApp run];(void)delegate.window;
 }
 return 0;
}
