#include "Game.h"
#include "Playtest.h"
using namespace Showdown;
int main(int argc,char**args){
 if(argc!=3)return 2;
 @autoreleasepool {
  [NSApplication sharedApplication];
  FILE *out=fopen(args[1],"wb");if(!out)return 3;
  if(chdir(args[2])!=0)return 4;
  World g;Neon::Hud hud;hud.init();
  StageKit::Renderer render;render.init(MTLCreateSystemDefaultDevice(),1280);
  render.paintUI=[&](CGContextRef ctx){hud.draw(ctx,g);};
  auto target=render.make(1280,720,MTLPixelFormatBGRA8Unorm,2);
  std::vector<unsigned char> rgb(1280*720*4);
  AudioGame::Bank effects;
  Pilot control(1,Casual);
  bool played[6]={};int p2=-1,p3=-1,boost=-1,finish=-1,count=0,total=0;
  float audio[1470];
  int phases=0;
  for(int frame=-90;frame<5400;frame++)@autoreleasepool{
   if(frame==-90)g.choose(2);
   if(frame==-60)g.choose(1);
   if(frame==-30)g.choose(0);
   if(frame==0)g.restart();
   for(int step=0;step<4;step++){
    if(frame<0)g.tick(StageKit::Clock::step,{});
    else control.step(g,4*frame+step);
    for(auto id:g.cues)effects.requests.fetch_or(1u<<id);g.cues.clear();
   }
   for(int i=0;i<6;i++)played[i]|=g.fired[i];
   if(g.phase!=phases){phases=g.phase;fprintf(stderr,"Phase %d at %.1f s\n",phases+1,g.elapsed);}
   if(g.phase==1&&p2==-1)p2=frame;
   if(g.phase==2&&p3==-1)p3=frame;
   if(g.phase==2&&g.salute>25&&boost==-1)boost=frame;
   if(g.done()&&finish==-1)finish=frame;
   if(g.mode==Won)hud.record[0]=g.elapsed;
   Rooftop::draw(g);render.render(target);render.wait();total++;
   effects.render(audio,1470);
   if((frame<0)||(frame>=62&&frame<201)||(p2>=0&&frame-p2>=41&&frame-p2<186)||
      (boost>=0&&frame-boost<115)||(p3>=0&&boost<0&&frame-p3<26)){
    [target getBytes:rgb.data() bytesPerRow:5120 fromRegion:MTLRegionMake2D(0,0,1280,720) mipmapLevel:0];
    if(fwrite(rgb.data(),1,rgb.size(),stdout)!=rgb.size())return 5;
    if(fwrite(audio,4,1470,out)!=1470)return 6;
    count++;
   }
   if(finish>=0&&frame-finish==135)break;
  }
  fclose(out);
  fprintf(stderr,"Rendered %d frames, kept %d. Mode %d, %.2f s, %d hits, %d dodges, %d swaps.\n",total,count,int(g.mode),g.elapsed,g.hits,g.dodges,g.swaps);
  for(bool used:played)if(!used)return 7;
  if(g.mode!=Won||g.death()<1||phases!=2||boost==-1)return 8;
 }
 return 0;
}
