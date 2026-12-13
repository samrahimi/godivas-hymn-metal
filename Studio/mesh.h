struct Vertex{ F4 pos,nor; };
struct Mesh{
 vector<Vertex> v;
 vector<uint16_t> idx;
 template<class F> void patch(int w,int h,F func){
  int base=v.size();
  for(int j=0;j<=h;j++)for(int i=0;i<=w;i++){
   Vertex a=func(float(i)/w,float(j)/h);
   v.push_back(a);
   if(i*j){
    uint16_t k=base+j*(w+1)+i,l=k-w-1;
    auto tri=[&](int x,int y,int z){
     V a(v[x].pos.xyz),b(v[y].pos.xyz),c(v[z].pos.xyz);
     if(dot(cross(b-a,c-a),V(v[x].nor.xyz))<0)std::swap(y,z);
     idx.push_back(x);idx.push_back(y);idx.push_back(z);
    };
    tri(l-1,l,k);tri(l-1,k,k-1);
   }
  }
 }
};
Vertex vert(V p,V n){return {p.f(),n.f()};}
Mesh mesh(int id){
 Mesh m;
 if(id<=SoftLo){
  // Each face is extended over its adjacent arcs of a filleted cube.
  int div=(id==Cube?0:id==Soft?3:1);
  for(int j=0;j<3;j++)for(int k:{-1,1}){
   auto axis=[](int j){return V(j%3==0,j%3==1,j%3==2);};
   V D=axis(j)*k,X=axis(j+1),Y=axis(j+2);
   m.patch(div*2+1,div*2+1,[&](float a,float b){
    if(!div)return vert(D+X*(2*a-1)+Y*(2*b-1),D);
    auto v=[&](float f){return tanf(PI*.25f*max(0.f,(fabsf(2*f-1)*(2*div+1)-1)/(2*div)))*(f<.5f?-1:1);};
    V N=norm(D+X*v(a)+Y*v(b));
    return vert(D+X*(a<.5?-1:1)+Y*(b<.5?-1:1),N);
   });
  }
 }else if(id<=SphereMini){
  int d=id==Sphere?36:id==SphereLo?18:10;
  m.patch(d,d/2,[=](float x,float y){
   float c=cosf(PI*(y-.5f));V n(c*cosf(x*TAU),c*sinf(x*TAU),sinf(PI*(y-.5f)));
   return vert(n,n);
  });
 }else if(id<=CylMini){
  int d=id==Cyl?48:id==CylLo?22:10;
  m.patch(d,1,[](float x,float y){
   V n(cosf(TAU*x),sinf(TAU*x),0);
   return vert(n+V(0,0,y-.5),n);
  });
  for(float s:{-1.f,1.f})m.patch(d,1,[s](float x,float y){
   return vert(V(y*cosf(TAU*x),y*sinf(TAU*x),.5*s),V(0,0,s));
  });
 }else if(id<=DonutLo){
  m.patch(id==Donut?64:26,id==Donut?14:8,[](float x,float y){
   V n(cosf(TAU*x),sinf(TAU*x),0);
   V N=n*cosf(TAU*y)+V(0,0,sinf(TAU*y));
   return vert(n+N*.25f,N);
  });
 }else{
  m.patch(1,1,[](float x,float y){return vert(V(2*x-1,2*y-1,0),V(0,0,1));});
 }
 return m;
}
#include "marks.h"
CTFontRef faceForSlot(int font){
 static const char *files[]={nullptr,nullptr,"JetBrainsMono", "Graduate-Regular", "UnifrakturMaguntia-Book","CinzelDecorative-Black",nullptr};
 int pt=font==5?108:font==4?118:138;
 if(!files[font]){
  CFStringRef name=font==0?CFSTR("AvenirNextCondensed-Bold"):font==1?CFSTR("IowanOldStyle-Bold"):CFSTR("AvenirNext-Bold");
  return CTFontCreateWithName(name,pt,nullptr);
 }
 auto file=[NSString stringWithFormat:@"Fonts/%s.ttf",files[font]];
 auto provider=CGDataProviderCreateWithFilename(file.fileSystemRepresentation);
 if(!provider){NSLog(@"Missing font %@",file);abort();}
 auto ref=CGFontCreateWithDataProvider(provider);
 CTFontRef face=CTFontCreateWithGraphicsFont(ref,pt,nullptr,nullptr);
 if(font==2){
  auto desc=CTFontCopyFontDescriptor(face); auto tuned=CTFontDescriptorCreateCopyWithVariation(desc,(__bridge CFNumberRef)@(0x77676874),745); auto heavy=CTFontCreateCopyWithAttributes(face,pt,nullptr,tuned); CFRelease(tuned); CFRelease(desc);
  if(heavy){CFRelease(face);face=heavy;}
 }
 CGFontRelease(ref);CGDataProviderRelease(provider);return face;
}
id<MTLTexture> makeAtlas(id<MTLDevice> gpu){
 constexpr int W=24*cell,H=32*cell;
 vector<unsigned char> pixels(W*H);
 auto cs=CGColorSpaceCreateDeviceGray();
 auto ctx=CGBitmapContextCreate(pixels.data(),W,H,8,W,cs,kCGImageAlphaNone);
 CGContextSetGrayFillColor(ctx,1,1);
 for(int font=0;font<fontCount;font++){
  CTFontRef face=faceForSlot(font);
  if(getenv("FONTS")){CFStringRef n=CTFontCopyPostScriptName(face);CFShow(n);CFRelease(n);}
  UniChar letterH='H'; CGGlyph capH;
  CTFontGetGlyphsForCharacters(face,&letterH,&capH,1);
  float cap=CTFontGetBoundingRectsForGlyphs(face,kCTFontOrientationHorizontal,&capH,nullptr,1).size.height;
  float tracking[]={.048f,.021f,.015f,.024f,.009f,.022f,.043f};
  for(int l=0;l<96;l++){
   int i=l+96*font;
   UniChar ch=l+32;
   CGGlyph g;
   CTFontGetGlyphsForCharacters(face,&ch,&g,1);
   CGRect box=CTFontGetBoundingRectsForGlyphs(face,kCTFontOrientationHorizontal,&g,nullptr,1);
   float adv=CTFontGetAdvancesForGlyphs(face,kCTFontOrientationHorizontal,&g,nullptr,1);
   adv+=tracking[font]*cap;
   letters[i]={(float)box.origin.x,(float)box.origin.y,(float)box.size.width,(float)box.size.height,adv,cap};
   CGPoint p=CGPointMake(i%24*cell+4-box.origin.x,H-(i/24)*cell-4-box.origin.y-box.size.height);
   CTFontDrawGlyphs(face,&g,&p,1,ctx);
  }
  CFRelease(face);
 }
 MarkPaths::cuts(ctx,H,cell);
 CGContextRelease(ctx);CGColorSpaceRelease(cs);
 auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm width:W height:H mipmapped:YES];
 desc.usage=MTLTextureUsageShaderRead;
 id<MTLTexture> atlas=[gpu newTextureWithDescriptor:desc];
 [atlas replaceRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:W];
 return atlas;
}
