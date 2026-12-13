#pragma once
// Interactive variant of Studio/main.mm. The complete frame stays on the GPU.
namespace StageKit {
using Tex=id<MTLTexture>;
using Buf=id<MTLBuffer>;
using Cmd=id<MTLCommandBuffer>;
using Pipe=id<MTLRenderPipelineState>;
using Kernel=id<MTLComputePipelineState>;
const int Q=3;
constexpr int uiW=1600,uiH=900;
struct Renderer{
 Pipe present;
 Buf canvas[Q];
 Tex overlays[Q];
 int frames=0;
 std::function<void(CGContextRef)> paintUI;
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

 Tex make(int x,int y,MTLPixelFormat fmt,int kind=0){
  auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt width:x height:y mipmapped:NO];
  desc.storageMode=kind==2?MTLStorageModeShared:MTLStorageModePrivate;
  desc.usage=kind!=1?MTLTextureUsageRenderTarget|MTLTextureUsageShaderRead:MTLTextureUsageShaderWrite|MTLTextureUsageShaderRead;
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
 void init(id<MTLDevice> device,int width=1600,float ss=1.f){
  W=width;H=W*9/16; w=roundf(W*ss); h=roundf(H*ss);side=2048;
  gpu=device;
  if(!gpu){fprintf(stderr,"No Metal device\n");exit(1);}
  queue=[gpu newCommandQueue];
  NSError *err=nil;
  auto src=[NSString stringWithContentsOfFile:@"film.metal" encoding:NSUTF8StringEncoding error:&err];
  auto extra=[NSString stringWithContentsOfFile:@"Screen.metal" encoding:NSUTF8StringEncoding error:&err];
  if(!extra||!src){NSLog(@"Missing game shaders %@",err);abort();}
  src=[src stringByAppendingFormat:@"\n%@",extra];
  lib=[gpu newLibraryWithSource:src options:nil error:&err];
  if(!lib){NSLog(@"%@",err);exit(1);}
  auto full=[[MTLRenderPipelineDescriptor alloc] init];
  full.vertexFunction=[lib newFunctionWithName:@"fullscreen"];
  full.fragmentFunction=[lib newFunctionWithName:@"present"];
  full.colorAttachments[0].pixelFormat=MTLPixelFormatBGRA8Unorm;
  present=[gpu newRenderPipelineStateWithDescriptor:full error:&err];
  if(!present){NSLog(@"%@",err);abort();}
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
   output[i]=make(W,H,MTLPixelFormatBGRA8Unorm,1);
   items[i]=[gpu newBufferWithLength:sizeof(Instance)*24000 options:MTLResourceStorageModeShared];
  }
  for(int i=0;i<Count;i++){
   Mesh m=mesh(i);
   vertex[i]=[gpu newBufferWithBytes:m.v.data() length:m.v.size()*sizeof(Vertex) options:MTLResourceStorageModeShared];
   nidx[i]=m.idx.size();
   indices[i]=[gpu newBufferWithBytes:m.idx.data() length:nidx[i]*sizeof(uint16_t) options:MTLResourceStorageModeShared];
  }
  for(int i=0;i<Q;i++){
   auto desc=[MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm width:uiW height:uiH mipmapped:NO];
   desc.storageMode=MTLStorageModeShared;
   desc.usage=MTLTextureUsageShaderRead;
   canvas[i]=[gpu newBufferWithLength:uiW*uiH*4 options:MTLResourceStorageModeShared];
   overlays[i]=[canvas[i] newTextureWithDescriptor:desc offset:0 bytesPerRow:uiW*4];
  }
 }
 void render(Tex dest,id<CAMetalDrawable> drawable=nil){
  int q=frames++%Q;
  if(cmds[q]){
   [cmds[q] waitUntilCompleted];
   if(cmds[q].error){NSLog(@"Metal render error %@",cmds[q].error);abort();}
  }
  Cmd cmd=[queue commandBuffer];cmds[q]=cmd;
  Uniforms u=uniforms();u.lens.w=1;
  int offsets[Count],total=0;
  auto ptr=(Instance*)items[q].contents;
  for(int i=0;i<Count;i++){
   offsets[i]=total;
   if(total+inst[i].size()>24000){fprintf(stderr,"Too many objects!\n");abort();}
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
  void* pixels=canvas[q].contents;
  memset(pixels,0,uiW*uiH*4);
  if(paintUI){
   CGColorSpaceRef cs=CGColorSpaceCreateDeviceRGB();
   CGContextRef c=CGBitmapContextCreate(pixels,uiW,uiH,8,uiW*4,cs,kCGBitmapByteOrder32Little|kCGImageAlphaPremultipliedFirst);
   CGColorSpaceRelease(cs);
   CGContextTranslateCTM(c,0,uiH);CGContextScaleCTM(c,1,-1);
   paintUI(c);
   CGContextRelease(c);
  }
  auto desc=[MTLRenderPassDescriptor renderPassDescriptor];
  desc.colorAttachments[0].texture=dest;
  desc.colorAttachments[0].loadAction=MTLLoadActionClear;
  desc.colorAttachments[0].clearColor=MTLClearColorMake(.016,.014,.046,1);
  desc.colorAttachments[0].storeAction=MTLStoreActionStore;
  auto pass=[cmd renderCommandEncoderWithDescriptor:desc];
  double W=dest.width,H=dest.height,s=min(W/uiW,H/uiH);
  MTLViewport bounds={(W-uiW*s)*.5,(H-uiH*s)*.5,uiW*s,uiH*s,0,1};
  [pass setViewport:bounds];[pass setRenderPipelineState:present];
  [pass setFragmentTexture:output[q] atIndex:0];[pass setFragmentTexture:overlays[q] atIndex:1];
  [pass drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  [pass endEncoding];
  if(drawable)[cmd presentDrawable:drawable];
  [cmd commit];
 }
 void wait(){
  for(int i=0;i<Q;i++)if(cmds[i]){
   [cmds[i] waitUntilCompleted];
   if(cmds[i].error){NSLog(@"%@",cmds[i].error);abort();}
  }
 }
};
}
