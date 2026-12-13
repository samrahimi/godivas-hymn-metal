#pragma once
// All menu illustrations and icons are snapshots of the interactive rigs.
namespace Bake {
using namespace StageKit;
using namespace Showdown;
void capture(Renderer &r,NSString *file,int square=0){
 auto dest=r.make(r.W,r.H,MTLPixelFormatBGRA8Unorm,2);
 r.render(dest); r.wait();
 int w=square?square:r.W,h=square?square:r.H;
 std::vector<unsigned char> pixels(w*h*4);
 [dest getBytes:pixels.data() bytesPerRow:w*4 fromRegion:MTLRegionMake2D((r.W-w)/2,(r.H-h)/2,w,h) mipmapLevel:0];
 auto cs=CGColorSpaceCreateDeviceRGB();
 auto c=CGBitmapContextCreate(pixels.data(),w,h,8,w*4,cs,kCGBitmapByteOrder32Little|kCGImageAlphaPremultipliedFirst);
 CGImageRef ref=CGBitmapContextCreateImage(c);
 NSBitmapImageRep *pic=[[NSBitmapImageRep alloc] initWithCGImage:ref];
 if(![[pic representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:file atomically:YES])abort();
 CGImageRelease(ref);CGContextRelease(c);CGColorSpaceRelease(cs);
}
void icons(Renderer &r){
 for(int i=0;i<9;i++)@autoreleasepool{
  reset(19.14);House::concertColors(1);
  cam.haze=0;cam.flare=0;cam.glow=.034;cam.exposure=.988;
  if(i<3){
   camera(V(-.28,3.37,5.9),V(0,2.57,0),25.9);
   Fighters::draw(i,heroes[i].start,0,0,0,0,0,0);
  }else{
   camera(V(0,.091,4.87),V(0,0,0),28.7);
   push();rz(i==8?-.4:i==3?-.66:.34);
   using namespace Fighters;
   switch(i-3){
    case 0:scale(.843);move(0,-.163,0);torque(false);break;
    case 1:scale(1.28);bit();break;
    case 2:rz(-.32);scale(2.72);note(honey);break;
    case 3:projectile(3,.011,2.91);break;
    case 4:ry(.7);scale(1.55);duck(false);break;
    case 5:scale(1.31);keg(false);break;
   }
   pop();
  }
  capture(r,[NSString stringWithFormat:@"Tile%d.png",i],r.H);
 }
}
void badge(Renderer &r){
 reset(187.43);
 House::concertColors(1);cam.haze=.017;cam.exposure=.895;cam.glow=.092;
 camera(V(-2.19,.26,10.6),V(.31,.46,1.2),43);
 Dragon::draw({0,0,0},{4,1.44,9},0,.107,.65,0,0,0);
 House::spotlights(-6,1.49);capture(r,@"Badge.png",1024);
}
void tests(Renderer &r,World&g,NSString *out){
 auto snap=[&](NSString *nm){
  Rooftop::draw(g);
  capture(r,[out stringByAppendingPathComponent:[nm stringByAppendingPathExtension:@"png"]]);
 };
 g.menuTime=3.81;g.selectAge=1;snap(@"menu");
 g.choose(1);g.selectAge=.6;snap(@"roko");g.choose(2);g.selectAge=1;snap(@"crash");
 g.help=true;snap(@"help");g.loadout=true;snap(@"tools");g.help=g.loadout=false;g.choose(0);g.restart();
 Input in;
 for(int i=0;i<1600;i++){
  in.left=cos(i*.016f)>.3;in.right=cos(i*.016f)<-.3;in.primary=i>30;
  if(i==580)g.change(4);
  if(i==990)g.change(1);
  if(i==1380)g.change(3);
  g.tick(1.f/120,in);g.cues.clear();
  if(i==40||i==301||i==496||i==724||i==1313||i==1490)snap([NSString stringWithFormat:@"play%d",i]);
 }
 g.mode=Paused;snap(@"pause");
 g.restart();g.phase=1;g.bossHP=.56*g.maxBoss;g.gear=4;g.elapsed=34;
 for(int j=0;j<370;j++){
  in=Input();in.primary=true;
  if(j==73){g.clearHazards();g.attackIndex=0;g.warn();}
  if(j==117)snap(@"lanes");
  if(j==165){g.charge=1;in.burst=true;}
  g.tick(1.f/120,in);
  if(j==279)snap(@"fury");
 }
 g.restart();g.phase=2;g.bossHP=.154*g.maxBoss;g.gear=1;g.elapsed=65;g.wait=100;g.attackIndex=2;
 for(int j=0;j<212;j++){
  in=Input();in.primary=true;
  if(j==146)g.warn();
  g.tick(1.f/120,in);
  if(j==203)snap(@"final");
 }
 g.restart();g.finish=3.77;g.mode=Won;g.bossHP=0;g.elapsed=76.312;g.exitHead=g.head;snap(@"victory");
 g.finish=2;g.mode=Lost;snap(@"lost");
}
}
