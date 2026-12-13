#pragma once
#include <map>
namespace Neon {
using namespace Showdown;
constexpr unsigned gold=0xffcf3a,white=0xfff6df,navy=0x0a0c20,muted=0xbbc6e0,cyan=0x48fbef,pink=0xff4265,blue=0x273258;
enum Action { None, Start, Artist0, Artist1, Artist2, Easy, Hard, How, Mute, Pause, Continue, Restart, Home, Back, Dash, Special, Prev, Next, GearList, Slot=30 };
struct Rect {float x,y,w,h;
 float mid()const{return x+.5*w;}
 float half()const{return y+.5*h;}
 bool hit(float px,float py)const{return px>=x&&py>=y&&px<=x+w&&py<=y+h;}
 Rect inset(float f)const{return {x+f,y+f,w-2*f,h-2*f};}
 CGRect cg()const{return CGRectMake(x,y,w,h);}
};
struct Tap {Rect r;int action;};
std::string duration(float time,bool digits=false){
 int n=int(time*100);char s[48];snprintf(s,sizeof(s),digits?"%d:%02d.%02d":"%d:%02d",n/6000,(n/100)%60,n%100);return s;
}
enum Style{Normal,Strong,Slash,Condensed,Digits,Title};
struct Hud {
 std::vector<Tap> taps;
 float mx=-1,my=-1,record[2]={};
 CGContextRef ctx=nullptr;
 CGImageRef tiles[9]={};
 std::map<int,CTFontRef> fonts;
 ~Hud(){for(auto &tile:tiles)if(tile)CGImageRelease(tile);for(auto &entry:fonts)CFRelease(entry.second);}
 void init(){
  for(int i=0;i<9;i++){
   NSString *src=[NSString stringWithFormat:@"Tile%d.png",i];
   auto prov=CGDataProviderCreateWithFilename(src.fileSystemRepresentation);
   if(prov){tiles[i]=CGImageCreateWithPNGDataProvider(prov,nullptr,true,kCGRenderingIntentDefault);CGDataProviderRelease(prov);}
  }
 }
 int at(float x,float y)const{for(auto i=taps.rbegin();i!=taps.rend();++i)if(i->r.hit(x,y))return i->action;return 0;}
 bool tap(Rect r,int action){taps.push_back({r,action});return r.hit(mx,my);}
 void fill(unsigned c,float a=1){CGContextSetRGBFillColor(ctx,(c>>16)/255.,((c>>8)&255)/255.,(c&255)/255.,a);}
 void stroke(unsigned c,float a=1){CGContextSetRGBStrokeColor(ctx,(c>>16)/255.,((c>>8)&255)/255.,(c&255)/255.,a);}
 void rect(Rect r,unsigned c,float a=1){fill(c,a);CGContextFillRect(ctx,r.cg());}
 void circle(float x,float y,float rad,unsigned c,float a=1){fill(c,a);CGContextFillEllipseInRect(ctx,CGRectMake(x-rad,y-rad,rad*2,rad*2));}
 void line(float x,float y,float x2,float y2,float w,unsigned col,float alpha=1){
  stroke(col,alpha);CGContextSetLineWidth(ctx,w);CGContextBeginPath(ctx);CGContextMoveToPoint(ctx,x,y);CGContextAddLineToPoint(ctx,x2,y2);CGContextStrokePath(ctx);
 }
 void polygon(std::initializer_list<CGPoint> p,unsigned c,float a=1){fill(c,a);CGContextBeginPath(ctx);CGContextAddLines(ctx,p.begin(),p.size());CGContextClosePath(ctx);CGContextFillPath(ctx);}
 void path(Rect r,float cut){
  float x=r.x,y=r.y,X=x+r.w,Y=y+r.h;
  CGContextBeginPath(ctx);
  CGContextMoveToPoint(ctx,x+cut,y);CGContextAddLineToPoint(ctx,X,y);
  CGContextAddLineToPoint(ctx,X,Y-cut);CGContextAddLineToPoint(ctx,X-cut,Y);
  CGContextAddLineToPoint(ctx,x,Y);CGContextAddLineToPoint(ctx,x,y+cut);CGContextClosePath(ctx);
 }
 void slab(Rect r,unsigned c,float cut=11,float opacity=1){fill(c,opacity);path(r,min(cut,min(r.w*.5f,r.h*.5f)));CGContextFillPath(ctx);}
 void edge(Rect r,unsigned c,float cut=11,float thickness=2,float alpha=1){
  stroke(c,alpha);CGContextSetLineWidth(ctx,thickness);path(r,cut);CGContextStrokePath(ctx);
 }
 void gradient(Rect r,unsigned c0,float a0,unsigned c1,float a1,bool horiz=true){
  CGFloat col[]={CGFloat((c0>>16)/255.),CGFloat(((c0>>8)&255)/255.),CGFloat((c0&255)/255.),a0,
  CGFloat((c1>>16)/255.),CGFloat(((c1>>8)&255)/255.),CGFloat((c1&255)/255.),a1};
  auto cs=CGColorSpaceCreateDeviceRGB();auto g=CGGradientCreateWithColorComponents(cs,col,nullptr,2);
  CGContextSaveGState(ctx);CGContextClipToRect(ctx,r.cg());
  CGContextDrawLinearGradient(ctx,g,{r.x,r.y},{horiz?r.x+r.w:r.x,horiz?r.y:r.y+r.h},0);
  CGContextRestoreGState(ctx);CGGradientRelease(g);CGColorSpaceRelease(cs);
 }
 CTFontRef face(int style,int size){
  int k=style*1000+size;
  if(!fonts.count(k)){
   const CFStringRef f[]={CFSTR("AvenirNext-DemiBold"),CFSTR("AvenirNext-Bold"),CFSTR("AvenirNext-HeavyItalic"),CFSTR("AvenirNextCondensed-Heavy"),CFSTR("Menlo-Bold"),CFSTR("AvenirNextCondensed-HeavyItalic")};
   fonts[k]=CTFontCreateWithName(f[style],size,nullptr);
  }
  return fonts.at(k);
 }
 // Anchors refer to the vertical center of the capitals, in 1600 x 900 points.
 void text(const std::string &msg,float x,float y,int size,unsigned color,int style=Normal,float anchor=0,float width=1600,float tracking=0,float outline=0,unsigned ink=0x0a0920){
  CTFontRef font=face(style,size);
  NSString *s=[NSString stringWithUTF8String:msg.c_str()];
  NSDictionary *attrs=@{(__bridge NSString*)kCTFontAttributeName:(__bridge id)font,(__bridge NSString*)kCTForegroundColorFromContextAttributeName:@YES,(__bridge NSString*)kCTKernAttributeName:@(tracking)};
  NSAttributedString *str=[[NSAttributedString alloc] initWithString:s attributes:attrs];
  CTLineRef l=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)str);
  float actual=CTLineGetTypographicBounds(l,nullptr,nullptr,nullptr);
  CGContextSaveGState(ctx);CGContextTranslateCTM(ctx,x,y);CGContextScaleCTM(ctx,min(1.f,width/max(actual,1.f)),-1);
  CGContextSetTextMatrix(ctx,CGAffineTransformIdentity);
  CGContextSetTextPosition(ctx,-anchor*actual,-.50*CTFontGetCapHeight(font));
  fill(color);CGContextSetTextDrawingMode(ctx,outline?kCGTextFillStroke:kCGTextFill);
  if(outline){stroke(ink);CGContextSetLineJoin(ctx,kCGLineJoinRound);CGContextSetLineWidth(ctx,outline);}
  CTLineDraw(l,ctx);CGContextRestoreGState(ctx);CFRelease(l);
 }
 void portrait(int which,Rect r,int cut=10){
  if(!tiles[which])return;
  CGContextSaveGState(ctx);path(r,cut);CGContextClip(ctx);
  CGContextSetInterpolationQuality(ctx,kCGInterpolationHigh);
  CGContextTranslateCTM(ctx,r.x,r.y+r.h);CGContextScaleCTM(ctx,1,-1);
  CGContextDrawImage(ctx,CGRectMake(0,0,r.w,r.h),tiles[which]);CGContextRestoreGState(ctx);
 }
 void bolt(float x,float y,float s,unsigned c){
  CGContextSaveGState(ctx);CGContextTranslateCTM(ctx,x,y);CGContextScaleCTM(ctx,s,s);
  polygon({{-1,-12},{8,-12},{1,-1},{8,-1},{-7,14},{-3,3},{-10,3}},c);CGContextRestoreGState(ctx);
 }
 void arrow(float x,float y,float s,unsigned c){
  line(x-5*s,y-9*s,x+4*s,y,4.5*s,c);line(x+4*s,y,x-5*s,y+9*s,4.5*s,c);
 }
 void key(string s,float x,float y,float w=38,unsigned color=white,float h=30){
  slab({x,y-h*.5f,w,h},0x202644,4);edge({x,y-h*.5f,w,h},color,4,1.35,.7);
  text(s,x+w*.5,y,17,color,Strong,.5,w-5);
 }
 void button(Rect r,int id,string caption,string shortcut,bool primary=false){
  bool hover=tap(r,id);unsigned bg=primary?(hover?0xffed95:gold):(hover?0x28355e:0x161b37);
  unsigned fg=primary?navy:!hover?white:cyan;
  slab({r.x,r.y+5,r.w,r.h},primary?0xe57124:0x030516,13);
  slab(r,bg,13);if(!primary)edge(r,hover?cyan:0x4c5a83,13,2);
  float center=r.mid()-(shortcut.empty()?0:27);
  if(primary){arrow(r.x+24,r.half(),.92,fg);arrow(r.x+35,r.half(),.92,fg);}
  float sw=shortcut.size()*11+18;
  text(caption,center,r.half(),primary?34:24,fg,Slash,.5,r.w-62-sw);
  if(!shortcut.empty()){
   Rect k={r.x+r.w-sw-26,r.half()-15,sw,30};
   if(primary){slab(k,navy,5);text(shortcut,k.mid(),k.half(),16,gold,Strong,.5);}
   else key(shortcut,k.x,k.half(),k.w,muted);
  }
 }
 void sound(const World &g,float x,float y){
  bool hover=tap({x,y,152,38},Mute);unsigned fg=hover?gold:muted;
  key("M",x,y+19,31,fg,27);
  text(g.muted?"SOUND OFF":"SOUND ON",x+42,y+19,17,fg,Strong,0,116,1);
 }
 void title(){
  for(int j=0;j<2;j++){
   string s=j?"BREAKDOWN":"BASILISK";float x=j?69:80,y=j?249:144;
   int fs=j?116:142;float w=j?576:552;
   text(s,x+2,y+10,fs,0x220e35,Title,0,w,-2,13,0x1a112f);
   text(s,x+1,y+7,fs,0x9f3158,Title,0,w,-2,4,0x9f3158);
   text(s,x,y,fs,j?gold:white,Title,0,w,-2);
  }
 }
 void select(const World&g){
  rect({0,0,497,900},0x07081c,.975);gradient({497,0,407,900},0x07081c,.975,0x07081c,0);
  // Fine diagonal lines, inspired by a touring amp's face plate.
  for(int i=-12;i<36;i++)line(-5,i*29,607,i*29-162,1.06,0x9087ff,.056);
  gradient({0,0,852,900},0x0b0f2f,.37,0x07091b,0);
  bolt(92,57,1.11,cyan);
  text("GODIVA’S HYMN",119,58,22,cyan,Strong,0,302,3.6);
  line(376,58,633,58,2,cyan,.54);
  title();
  text("CHOOSE YOUR ENGINEER",81,354,24,white,Strong,0,445,1.95);
  for(int j=0;j<2;j++){
   Rect k={542.f+j*51,337,42,34};bool h=tap(k,j?Next:Prev);unsigned col=h?cyan:muted;
   slab(k,0x171c3c,6);edge(k,h?cyan:0x4f5981,6,1.6);
   CGContextSaveGState(ctx);CGContextTranslateCTM(ctx,k.mid(),k.half());if(!j)CGContextRotateCTM(ctx,PI);
   arrow(0,0,.81,col);CGContextRestoreGState(ctx);
  }
  for(int i=0;i<3;i++){
   Rect r={81.f+191*i,389,169,184};bool chosen=i==g.hero,over=tap(r,Artist0+i);
   unsigned hi=heroes[i].color;
   if(chosen){r.y-=6;slab({r.x-4,r.y-4,r.w+8,r.h+8},hi,17,.20);}
   slab(r,0x11142e,14);portrait(i,{r.x,r.y,r.w,r.w},14);
   slab({r.x,r.y+136,r.w,48},chosen?hi:0x1a203d,10);
   if(!chosen&&!over)slab(r,navy,14,.34);
   edge(r,chosen?hi:over?white:0x39436b,14,chosen?3.5:2);
   text(heroes[i].name,r.mid(),r.y+160,26,chosen?navy:white,Slash,.5,145,1);
  }
  unsigned hi=g.stats.color;
  text(g.stats.role,81,618,24,hi,Slash,0,154,1);
  line(232,605,232,632,2,muted,.52);
  text(g.stats.talent,254,618,25,white,Normal,0,367);
  text("DIFFICULTY",82,678,21,muted,Strong,0,180,1.4);
  for(int j=0;j<2;j++){
   bool chosen=j==g.hard;Rect r={262.f+j*192,655,180,46};
   bool over=tap(r,j?Hard:Easy);slab(r,chosen?0x173d4c:0x11142c,8);
   edge(r,chosen?cyan:over?white:0x343b5b,8,chosen?2:1);
   text(j?"ENCORE":"STANDARD",r.mid(),r.half(),20,chosen?cyan:white,Strong,.5,156,1.1);
  }
  button({80,737,555,73},Start,"START SHOW","RETURN",true);
  bool tutorial=tap({79,835,244,44},How);
  key("H",80,856,33,tutorial?gold:muted,27);
  text("HOW TO PLAY",127,856,17,tutorial?gold:muted,Strong,0,165,1);
  bool showGear=tap({302,835,129,44},GearList);
  key("G",304,856,33,showGear?gold:muted,27);
  text("GEAR",349,856,17,showGear?gold:muted,Strong,0,103,1);
  sound(g,474,837);
 }
 void meter(Rect r,float n,unsigned c,int divisions=0){
  slab(r,0x313353,4);
  if(n>.001)slab({r.x,r.y,r.w*sat(n),r.h},c,4);
  if(n>.018)rect({r.x+4,r.y+2,max(0.f,r.w*n-6),2},0xffffff,.4);
  for(int i=1;i<divisions;i++)rect({r.x+r.w*i/divisions,r.y,2,r.h},navy,.83);
 }
 void live(const World&g){
  if(g.damageFlash>.002){
   for(int i=0;i<2;i++)gradient({i*1390.f,0,210,900},pink,.52*g.damageFlash*(1-i),pink,.52*g.damageFlash*i);
  }
  gradient({0,0,1600,153},navy,.835,navy,0,false);
  gradient({0,742,1600,158},navy,0,navy,.95,false);
  auto hi=g.stats.color;
  slab({30,26,353,90},navy,14,.94);edge({30,26,353,90},0x38456c,14,1.4);
  portrait(g.hero,{38,34,74,74});edge({38,34,74,74},hi,10);
  text(g.stats.name,128,55,26,white,Slash);
  text(std::to_string((int)g.health)+" HP",363,55,19,hi,Digits,1);
  meter({129,79,235,17},g.health/g.stats.health,g.health<31?pink:hi,8);
  slab({480,18,640,77},navy,15,.9);
  unsigned boss=g.phase==0?0xff525d:g.phase==1?0xd778ff:0xff793f;
  text("THE BASILISK",500,43,23,white,Slash,0,263,.85);
  text((const char*[]){"PHASE  I","PHASE  II","PHASE  III"}[g.phase],1098,43,18,boss,Strong,1,160,2.1);
  meter({500,63,600,14},g.bossHP/g.maxBoss,boss,3);
  meter({500,82,600,5},g.stun>0?g.stun/3:g.stagger/695,0xffd457);
  if(g.shield>0){slab({54,122,265,34},navy,8,.96);text("SHIELD  +1",63,139,17,cyan,Strong);meter({189,135,115,8},g.shield/4.25f,cyan);}
  text(duration(g.elapsed),1370,52,25,white,Digits,1);
  bool p=tap({1396,24,176,54},Pause);
  slab({1396,24,176,54},navy,11,.92);
  key("ESC",1410,51,53,p?gold:white);
  text("PAUSE",1477,51,19,p?gold:white,Strong,0,86,1.2);
  for(int i=0;i<6;i++){
   Rect r={525.f+94*i,797,79,81};
   bool h=tap(r,Slot+i),on=i==g.gear;
   unsigned ink=g.jam[i]?pink:on?gold:h?white:0x637096;
   if(on){r.y-=10;slab({r.x-5,r.y-5,r.w+10,r.h+10},ink,14,.5);}
   slab(r,navy);portrait(i+3,{r.x+2,r.y+1,75,75},9);
   if(!on&&!h)slab(r,navy,10,.31);
   edge(r,ink,9,on?3:1.7);
   slab({r.x-3,r.y-3,25,25},on?ink:0x272d4a,5);
   text(std::to_string(i+1),r.x+9,r.y+9,17,on?navy:white,Strong,.5);
   if(g.jam[i]){slab(r,navy,10,.64);text("HOT",r.mid(),r.half(),22,pink,Slash,.5);}
   meter({r.x+5,r.y+r.h-8,r.w-10,5},g.heat[i],g.heat[i]>.77?pink:gold);
  }
  int hover=at(mx,my);int which=hover>=Slot&&hover<Slot+6?hover-Slot:g.gear;
  if(g.toolHint>0||(hover>=Slot&&hover<Slot+6)||g.jam[g.gear]){
   string tips=g.jam[g.gear]?"Cooling   /   Q or E to swap":string(kit[which].name)+"   /   "+kit[which].tip;
   slab({566,734,468,40},navy,9,.94);
   text(tips,800,754,21,g.jam[g.gear]?pink:gold,Strong,.5,436);
  }
  slab({30,791,388,86},navy,13,.94);
  text(kit[g.gear].name,49,818,25,white,Strong,0,236);
  key("Q",289,819,38,tap({289,804,38,30},Prev)?gold:white);
  key("E",338,819,38,tap({338,804,38,30},Next)?gold:white);
  bool dashOn=!g.dashCool;
  tap({30,836,388,41},Dash);
  key("SPACE",49,854,74,hi,25);text("DASH",137,854,18,hi,Strong);
  meter({211,848,181,10},1-g.dashCool/g.stats.recharge,hi);
  Rect r={1182,791,388,86};bool held=tap(r,Special);
  bool charged=g.ready()||g.fury>0;
  unsigned color=charged?gold:cyan;
  slab(r,navy,14,.94);if(held||charged)edge(r,color,14,2);
  bolt(1211,820,1.23,color);key("K",1510,820,37,color);
  text(g.fury>0?"OVERDRIVE!":g.ready()?"READY!  HIT K":"OVERDRIVE",1238,820,25,charged?gold:white,Slash,0,246);
  meter({1201,847,349,13},g.fury>0?g.fury/5.4f:g.charge,color,10);
  // Float damage at the real 3D impact position.
  auto vp=uniforms().vp;
  for(auto&n:g.numbers){
   auto screen=simd_mul(vp,n.spot.f(1));
   if(screen.w<.1||n.time>.56)continue;
   float x=800+800*screen.x/screen.w,y=450-450*screen.y/screen.w-96*n.time;
   if(y<113||y>778)continue;
   string s=(n.color==bonus?"+":"")+std::to_string(n.amount);
   CGContextSaveGState(ctx);CGContextSetAlpha(ctx,sat((.56-n.time)/.17));
   int size=(n.amount<0?31:26)+int(8*expf(-16*n.time));
   text(s,x,y,size,navy,Slash,.5,156,0,4,navy);text(s,x,y,size,n.color,Slash,.5);CGContextRestoreGState(ctx);
  }
  if(!g.done()){
   if(g.noteTime>0){
    slab({555,112,490,49},navy,10,.93);
    text(g.note,800,136,26,g.noteCol,Slash,.5,464,1.1);
   }else if((g.wind>0||g.roar>.16)&&g.stun<=0){
    const char *warnings[]={"FAN BLAST","FALLING STARS","HOT LANES","DASH THROUGH!","CROSSFIRE"};
    slab({651,111,298,43},0x53142a,8,.958);edge({651,111,298,43},pink,8,2);
    text(warnings[g.pattern],800,133,20,white,Slash,.5,282,1.38);
   }
   if(g.elapsed<5&&!g.jam[g.gear]&&g.toolHint<=0&&hover<Slot){
    slamHint("WASD  Move     /     Hold J or click to attack     /     Space  Dash");
   }else if(g.elapsed<12&&!g.hits&&g.toolHint<=0&&hover<Slot)slamHint("Hold J or left click to fire   •   Auto-aim is on");
  }
 }
 void slamHint(string s){
  slab({450,719,700,42},navy,8,.94);text(s,800,739,20,white,Strong,.5,676);
 }
 void how(){
  taps.clear();rect({0,0,1600,900},0x05071a,.83);
  slab({236,71,1128,758},navy,28);edge({236,71,1128,758},0x536085,28);
  text("HOW TO PLAY",296,155,67,white,Title,0,600,-1);
  text("Defeat the Basilisk before it silences the band.",299,229,25,cyan,Strong);
  line(297,265,1304,265,2,blue);
  const char* keys[]={"WASD","J","SPACE","Q   E","K","ESC"};
  const char* what[]={"Move  /  arrow keys","Attack  /  hold left click","Dash through danger","Swap gear  /  keys 1–6","Overdrive  /  right click","Pause or resume"};
  const char* help[]={"Your attacks lock onto the head.","Avoid red marks. Dash through waves.","Swap hot gear to keep firing.","The gold bar under the boss shows","stagger. Fill it to stun the Basilisk.","Green crosses repair your armour.","Bolts cool gear and charge Overdrive.","Overdrive clears danger and boosts","damage for a few seconds."};
  for(int i=0;i<6;i++){
   float y=316+58*i;key(keys[i],300,y,106,gold,39);
   text(what[i],430,y,23,white,Strong,0,344);
  }
  for(int i=0;i<9;i++)text(help[i],812,308+i*41,23,i==0||i==2||i==5?white:muted,Normal,0,484);
  button({300,712,414,64},GearList,"GEAR GUIDE","G");
  button({796,712,496,64},Back,"GOT IT","RETURN",true);
 }
 void tools(){
  taps.clear();rect({0,0,1600,900},0x05071a,.83);
  slab({236,71,1128,758},navy,28);edge({236,71,1128,758},0x536085,28);
  text("GEAR GUIDE",296,155,67,white,Title,0,628,-1);
  text("Press 1–6 to equip. Switch with Q and E while the hot gear cools.",299,228,25,cyan,Strong,0,990);
  line(297,266,1304,266,2,blue);
  const char* unit[]={"Heavy hits fill the stagger bar.","Ten blocks print a shield that","absorbs one hit for 4 seconds.","Three notes build Overdrive","charge especially quickly.","Chain lightning destroys a","nearby fireball every 1.5s.","Each flock restores 1 HP","when the lead duck lands.","Foam cools down all five","other items on impact."};
  for(int i=0;i<6;i++){
   int col=i/3;float x=298+518*col,y=308+133*(i%3);
   portrait(3+i,{x,y,92,92},12);edge({x,y,92,92},kit[i].color,12,1.6);
   slab({x-6,y-6,30,30},kit[i].color,4);
   text(std::to_string(i+1),x+9,y+9,19,navy,Strong,.5);
   text(kit[i].name,x+115,y+14,25,kit[i].color,Slash);
   text(unit[max(i*2-1,0)],x+115,y+53,22,white,Normal,0,352);
   if(i)text(unit[2*i],x+115,y+82,22,white,Normal,0,352);
  }
  button({300,712,414,64},How,"CONTROLS","H");
  button({796,712,496,64},Back,"GOT IT","RETURN",true);
 }
 void pause(const World &g){
  taps.clear();rect({0,0,1600,900},navy,.72);
  slab({475,123,650,657},navy,24);edge({475,123,650,657},0x434d7a,24);
  text("PAUSED",800,218,75,white,Title,.5);
  text("TORONTO   /   "+duration(g.elapsed),800,288,21,cyan,Strong,.5,556,1.32);
  button({548,343,504,68},Continue,"RESUME","ESC",true);
  button({548,441,504,58},How,"HOW TO PLAY","H");
  button({548,524,504,58},Restart,"RETRY","R");
  button({548,607,504,58},Home,"CHANGE ENGINEER","TAB");
  sound(g,723,704);
 }
 void results(const World&g){
  taps.clear();
  bool win=g.mode==Won;
  if(g.finish<(win?2.46f:.99f))return;
  gradient({0,0,812,900},navy,.994,navy,0);
  slab({46,117,529,664},navy,26,.926);
  edge({46,117,529,664},win?gold:pink,26,2);
  text(win?"BASILISK DEFEATED":"THE BAND IS DOWN",95,189,22,win?gold:pink,Strong,0,420,1.8);
  text(win?"VICTORY!":"SHOW OVER",89,267,86,white,Title,0,438,-1.3);
  string detail=string(g.stats.name)+(g.hard?"   /   ENCORE":"   /   STANDARD");
  text(detail,95,354,21,g.stats.color,Strong,0,422,1.37);
  string desc[]={"Time","Hits landed","Perfect dodges","Best clear"};
  string nums[]={duration(g.elapsed,true),std::to_string(g.hits),std::to_string(g.dodges),record[g.hard]>0?duration(record[g.hard],true):"—"};
  for(int i=0;i<4;i++){
   float y=412+38*i;
   text(desc[i],95,y,22,muted);text(nums[i],518,y,22,white,Digits,1);
  }
  button({92,591,435,64},Restart,win?"PLAY AGAIN":"RETRY","R",true);
  button({92,686,435,57},Home,"CHANGE ENGINEER","TAB");
 }
 void draw(CGContextRef c,const World&g){
  ctx=c;taps.clear();
  if(g.mode==Select)select(g);
  else if(g.done())results(g);
  else if(g.mode==Paused)pause(g);
  else live(g);
  if(g.help){if(g.loadout)tools();else how();}
 }
};
}
