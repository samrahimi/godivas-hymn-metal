#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <CoreText/CoreText.h>
#include <chrono>
#include "stage.h"
#include "mesh.h"
#ifndef SCENE
#define SCENE "show.h"
#endif
#include SCENE
using Tex=id<MTLTexture>;
using Buf=id<MTLBuffer>;
using Cmd=id<MTLCommandBuffer>;
using Pipe=id<MTLRenderPipelineState>;
using Kernel=id<MTLComputePipelineState>;
const int Q=3;
struct Renderer{
 int W,H,w,h,side;
 id<MTLDevice> gpu;
 id<MTLLibrary> lib;
 id<MTLCommandQueue> queue;
 id<MTLDepthStencilState> dtest;
 Pipe solid,shadow,mirror;
 Kernel lit,down,post;
 Tex accum,reflection,refZ,atlas,shade,paint,normals,depth,hdr,glow[5],output[Q];
 Buf vertex[Count],indices[Count],items[Q];
 int nidx[Count];
 Cmd cmds[Q];
 vector<unsigned char> buf;
 Tex make(int x,int y,MTLPixelFormat fmt,int kind=0){
  auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:x height:y mipmapped:NO];
  desc.storageMode=kind==2?MTLStorageModeShared:MTLStorageModePrivate;
  desc.usage=kind==0?MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead:MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead;
  return [gpu newTextureWithDescriptor:desc];
 }
 Kernel kernel(NSString *name){
  NSError *err=nil;
  auto a=[gpu newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];
  if(!a){NSLog(@"%@",err);abort();}
  return a;
 }
 Pipe renderPipe(int sh){
  auto d=[[MTLRenderPipelineDescriptor alloc] init];
  d.vertexFunction=[lib newFunctionWithName:@"geometry"];
  if(sh!=1){
   d.fragmentFunction=[lib newFunctionWithName:sh==2?@"mirror":@"surface"];
   d.colorAttachments[0].pixelFormat=MTLPixelFormatRGBA16Float;
   if(!sh)d.colorAttachments[1].pixelFormat=MTLPixelFormatRGBA16Float;
  }
  d.depthAttachmentPixelFormat=MTLPixelFormatDepth32Float;
  NSError *err=nil;
  auto a=[gpu newRenderPipelineStateWithDescriptor:d error:&err];
  if(!a){NSLog(@"%@",err);abort();}return a;
 }
 void init(int width,float ss){
  W=width;H=W*9/16; w=roundf(W*ss); h=roundf(H*ss);side=(W>=1280?3072:1536);
  gpu=MTLCreateSystemDefaultDevice();
  if(!gpu){fprintf(stderr,"No Metal device\n");exit(1);}
  queue=[gpu newCommandQueue];
  NSError *err=nil;
  auto src=[NSString stringWithContentsOfFile:@"film.metal" encoding:NSUTF8StringEncoding error:&err];
  lib=[gpu newLibraryWithSource:src options:nil error:&err];
  if(!lib){NSLog(@"%@",err);exit(1);}
  atlas=makeAtlas(gpu);
  auto cmd=[queue commandBuffer]; auto enc=[cmd blitCommandEncoder];
  [enc generateMipmapsForTexture:atlas];[enc endEncoding];[cmd commit];
  solid=renderPipe(0);shadow=renderPipe(1);mirror=renderPipe(2);
  auto refDesc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA16Float width:W*3/4 height:H*3/4 mipmapped:YES];
  refDesc.storageMode=MTLStorageModePrivate;
  refDesc.usage=MTLTextureUsageShaderRead|MTLTextureUsageRenderTarget;
  reflection=[gpu newTextureWithDescriptor:refDesc];
  accum=make(W,H,MTLPixelFormatRGBA16Float,1);
  refZ=make(W*3/4,H*3/4,MTLPixelFormatDepth32Float);
  lit=kernel(@"illuminate");down=kernel(@"pyramid");post=kernel(@"develop");
  auto ds=[MTLDepthStencilDescriptor new];ds.depthWriteEnabled=YES;ds.depthCompareFunction=MTLCompareFunctionLess;
  dtest=[gpu newDepthStencilStateWithDescriptor:ds];
  shade=make(side,side,MTLPixelFormatDepth32Float);
  paint=make(w,h,MTLPixelFormatRGBA16Float);
  normals=make(w,h,MTLPixelFormatRGBA16Float);
  depth=make(w,h,MTLPixelFormatDepth32Float);
  hdr=make(w,h,MTLPixelFormatRGBA16Float,1);
  for(int i=0;i<5;i++)glow[i]=make(w>>(i+1),h>>(i+1),MTLPixelFormatRGBA16Float,1);
  for(int i=0;i<Q;i++){
   output[i]=make(W,H,MTLPixelFormatBGRA8Unorm,2);
   items[i]=[gpu newBufferWithLength:sizeof(Instance)*100000 options:MTLResourceStorageModeShared];
  }
  for(int i=0;i<Count;i++){
   Mesh m=mesh(i);
   vertex[i]=[gpu newBufferWithBytes:m.v.data() length:m.v.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];
   nidx[i]=m.idx.size();
   indices[i]=[gpu newBufferWithBytes:m.idx.data() length:nidx[i]*sizeof(uint16_t) options:MTLResourceStorageModeShared];
  }
  buf.resize(W*H*4);
 }
 void complete(int n){
  int i=n%Q;
  [cmds[i] waitUntilCompleted];
  if(cmds[i].error){NSLog(@"%@",cmds[i].error);exit(1);}
  [output[i] getBytes:buf.data() bytesPerRow:W*4 fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
  if(fwrite(buf.data(),1,buf.size(),stdout)!=buf.size())exit(2);
  cmds[i]=nil;
 }
 int render(int index,int sample=0,int ns=1){
  int q=index%Q;
  Cmd cmd=[queue commandBuffer];
  cmds[q]=cmd;
  Uniforms u=uniforms();
  u.lens.z=sample;
  u.lens.w=ns;
  // Low discrepancy film-plane offsets distribute highlights over subpixels.
  if(ns>1){
   float dx=((sample+.5f)/ns-.5f)*1.15f/W;
   float dy=(((sample*2)%ns+.5f)/ns-.5f)*1.15f/H;
   if(ns==2)dy=-dx*W/H;
   for(int j=0;j<4;j++){
    u.vp.columns[j].x+=dx*u.vp.columns[j].w;
    u.vp.columns[j].y+=dy*u.vp.columns[j].w;
   }
   u.inv=simd_inverse(u.vp);
  }
  int offsets[Count],total=0;
  auto ptr=(Instance*)items[q].contents;
  for(int i=0;i<Count;i++){
   offsets[i]=total;
   if(total+inst[i].size()>100000){fprintf(stderr,"Too many objects!\n");abort();}
   std::copy(inst[i].begin(),inst[i].end(),ptr+total);
   total+=inst[i].size();
  }
  for(int s=2;s>=0;s--){
   auto desc=[MTLRenderPassDescriptor renderPassDescriptor];
   desc.depthAttachment.texture=s==2?refZ:(s?shade:depth);
   desc.depthAttachment.loadAction=MTLLoadActionClear;desc.depthAttachment.clearDepth=1;
   desc.depthAttachment.storeAction=MTLStoreActionStore;
   if(!s)for(int i=0;i<2;i++){
    desc.colorAttachments[i].texture=i?normals:paint;
    desc.colorAttachments[i].loadAction=MTLLoadActionDontCare;
    desc.colorAttachments[i].storeAction=MTLStoreActionStore;
   }
   if(s==2){
    desc.colorAttachments[0].texture=reflection;
    desc.colorAttachments[0].loadAction=MTLLoadActionClear;
    desc.colorAttachments[0].storeAction=MTLStoreActionStore;
    desc.depthAttachment.storeAction=MTLStoreActionDontCare;
   }
   auto e=[cmd renderCommandEncoderWithDescriptor:desc];
   [e setRenderPipelineState:s==2?mirror:(s?shadow:solid)];
   [e setDepthStencilState:dtest];
   [e setCullMode:MTLCullModeBack];
   [e setFrontFacingWinding:s==2?MTLWindingClockwise:MTLWindingCounterClockwise];
   [e setVertexBytes:&u length:sizeof(u) atIndex:0];
   if(s!=1)[e setFragmentTexture:atlas atIndex:0];
   if(s==2)[e setFragmentBytes:&u length:sizeof(u) atIndex:0];
   for(int i=0;i<Count;i++)if(!inst[i].empty()&&(s!=1||i!=TextShape)){
    int pass[2]={i,s};
    [e setVertexBuffer:vertex[i] offset:0 atIndex:1];
    [e setVertexBuffer:items[q] offset:offsets[i]*sizeof(Instance) atIndex:2];
    [e setVertexBytes:pass length:sizeof(pass) atIndex:3];
    [e drawIndexedPrimitives:MTLPrimitiveTypeTriangle indexCount:nidx[i] indexType:MTLIndexTypeUInt16 indexBuffer:indices[i] indexBufferOffset:0 instanceCount:inst[i].size()];
   }
   [e endEncoding];
  }
  auto mip=[cmd blitCommandEncoder];
  [mip generateMipmapsForTexture:reflection];
  [mip endEncoding];
  auto run=[&](Kernel k,std::initializer_list<Tex> textures){
   auto e=[cmd computeCommandEncoder];[e setComputePipelineState:k];int i=0;
   [e setBytes:&u length:sizeof(u) atIndex:0];
   for(Tex x:textures)[e setTexture:x atIndex:i++];
   Tex o=*textures.begin();
   [e dispatchThreads:MTLSizeMake(o.width,o.height,1) threadsPerThreadgroup:MTLSizeMake(16,8,1)];
   [e endEncoding];
  };
  run(lit,{hdr,paint,normals,depth,shade,reflection});
  for(int i=0;i<5;i++)run(down,{glow[i],i?glow[i-1]:hdr});
  run(post,{output[q],hdr,glow[0],glow[1],glow[2],glow[3],glow[4],accum});
  [cmd commit];
  return total;
 }
};
int main(int argc,char** argv){
 @autoreleasepool{
  if(argc<3){fprintf(stderr,"./render width seconds [frames] [fps] [supersample]\n");return 1;}
  int w=atoi(argv[1]),frames=argc>3?atoi(argv[3]):1;
  double start=atof(argv[2]),fps=argc>4?atof(argv[4]):30;
  auto r=new Renderer();r->init(w,argc>5?atof(argv[5]):1);
  auto clock=std::chrono::steady_clock::now();
  int subs=getenv("SHUTTER") ? clamp(atoi(getenv("SHUTTER")),1,6):1;
  Cam firstCamera;
  for(int n=0;n<frames*subs;n++)@autoreleasepool{
   if(n>=Q){
    if((n-Q)%subs==subs-1)r->complete(n-Q);
    else [r->cmds[n%Q] waitUntilCompleted];
   }
   int m=n/subs, sample=n%subs;
   double now=(argc>6?atof(argv[6+m]):start+m/fps);
   double dt=(double(sample)/subs)*.43/fps;
   reset(now+dt);
   scene();
   // Keep hard editorial cuts out of the sub-frame exposure.
   if(!sample)firstCamera=cam;
   else if(len(firstCamera.pos-cam.pos)>.76f || len(firstCamera.look-cam.look)>.55f ||
           fabsf(firstCamera.roll-cam.roll)>.053f || fabsf(firstCamera.fov-cam.fov)>1.65f){
     reset(now);
     scene();
   }
   if(nstack!=0){fprintf(stderr,"Unbalanced stack %d\n",nstack);exit(1);}
   int count=r->render(n,sample,subs);
   if((m>0&&m%300==0&&sample==0)||n==frames*subs-1){
    double sec=std::chrono::duration<double>(std::chrono::steady_clock::now()-clock).count();
    fprintf(stderr,"t %.2fs | frame %d/%d, %d objects | %.1fs %.2f fps\n",t,m+1,frames,count,sec,(m+1)/sec);
   }
  }
  for(int i=max(0,frames*subs-Q);i<frames*subs;i++)if(i%subs==subs-1)r->complete(i);
  delete r;
 }
}
