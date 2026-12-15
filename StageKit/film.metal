#include <metal_stdlib>
using namespace metal;
struct Beam{float4 source,axis,color;};
struct Uniforms{
 float4x4 vp,light,inv;
 float4 eye,forward,lightDir,sunColor,fill,rim,sky,fog,time,post,lens;
 Beam lights[20];
};
struct Vertex{ float4 p,n; };
struct Instance{float4 x,y,z,p,c,m;};
struct Surf {
 float4 pos [[position]];
 float3 N;
 float4 paint [[flat]];
 float2 mat [[flat]];
 float2 uv;
 uint textured [[flat]];
 float3 world;
};
vertex Surf geometry(uint id[[vertex_id]],uint i[[instance_id]],constant Uniforms &u[[buffer(0)]],device const Vertex *mesh [[buffer(1)]],device const Instance *objects[[buffer(2)]],constant int2 &pass[[buffer(3)]]){
 int kind=pass.x;
 Vertex w=mesh[id];Instance a=objects[i];
 float3 p=w.p.xyz,n=w.n.xyz;
 float2 uv=float2(-1);
 if(kind==1||kind==2){
  p=p*float3(a.x.w,a.y.w,a.z.w)+n*a.m.z;
 }else if(kind>=6&&kind<=8){
  p.xy*=mix(a.m.z,a.m.w,p.z+.5);
  if(abs(n.z)<.5)n.z=(a.m.z-a.m.w);
 }else if(kind==9||kind==10){
  p=(p-.25*n)*a.m.z+n*a.m.w;
 }else if(kind==11){
  uv=(a.m.zw+float2(a.x.w,a.y.w)*(.5+float2(.5,-.5)*p.xy))/float2(24,32);
 }else if(kind==12){
  uv=float2(w.p.w,w.n.w);
 }
 float3x3 R=float3x3(a.x.xyz,a.y.xyz,a.z.xyz);
 float3 world=R*p+a.p.xyz;
 Surf o;
 o.world=world;
 o.pos=(pass.y==1?u.light:u.vp)*float4(world.x,pass.y==2?-world.y:world.y,world.z,1);
 o.N=normalize(R*(n/max(float3(1.e-12),float3(dot(R[0],R[0]),dot(R[1],R[1]),dot(R[2],R[2])))));
 o.paint=a.c;
 o.mat=a.m.xy;
 o.uv=uv;
 o.textured=kind==12;
 return o;
}
struct BufferOut{half4 color[[color(0)]];half4 normal[[color(1)]];};
constexpr sampler lin(coord::normalized, address::clamp_to_edge, filter::linear);
constexpr sampler mip(coord::normalized, address::clamp_to_edge,filter::linear,mip_filter::linear);
// User meshes bind their colour map in the same slot used by the type atlas.
constexpr sampler tile(coord::normalized, address::repeat, filter::linear, mip_filter::linear);
float4 pigment(Surf in,texture2d<float> map){
 if(in.textured)return in.paint*float4(map.sample(tile,in.uv).rgb,1);
 if(in.uv.x>=0 && map.sample(mip,in.uv).r<.42)discard_fragment();
 return in.paint;
}
fragment BufferOut surface(Surf in[[stage_in]],texture2d<float> map[[texture(0)]]){
 float4 color=pigment(in,map);
 float3 n=normalize(in.N);
 n/=dot(abs(n),float3(1));
 float2 en=n.z>=0?n.xy:(1-abs(n.yx))*select(float2(-1),float2(1),n.xy>=0);
 return {half4(color),half4(half2(en),half2(in.mat))};
}
float sq(float x){return x*x;}
float hash(float2 p){float3 q=fract(p.xyx*float3(.1031,.1030,.0973));q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
float noise(float2 p){
 float2 a=floor(p),d=fract(p);d=d*d*(3-2*d);
 return mix(mix(hash(a),hash(a+float2(1,0)),d.x),mix(hash(a+float2(0,1)),hash(a+1),d.x),d.y);
}
float3 unproject(float2 st,float d,constant Uniforms &u){
 float4 w=u.inv*float4(st*float2(2,-2)+float2(-1,1),d,1);
 return w.xyz/w.w;
}
float3 normalDecode(float2 n){
 float3 v=float3(n,1-dot(abs(n),float2(1)));
 v.xy+=select(float2(1),float2(-1),n>=0)*saturate(-v.z);
 return normalize(v);
}
float linearD(float d,constant Uniforms &u){return u.lens.x*u.lens.y/(u.lens.y*(1-d)+u.lens.x*d);}
float occlusion(float2 st,float3 P,float3 N,float z,float2 dims,float angle,depth2d<float> depth,constant Uniforms &u){
 float2 dir=float2(cos(angle),sin(angle));float occ=0;
 float radius=min(.67,max(.21,z*.042));
 float rad=clamp(radius*u.forward.w*.5/z,4/dims.y,.32);
 for(int j=0;j<14;j++){
  float2 px=floor((st+dir*float2(dims.y/dims.x,1)*rad*(.04+.96*sq(float(j+1)/14)))*dims)+.5;
  float2 coord=px/dims;
  float3 v=unproject(coord,depth.read(uint2(clamp(px,float2(0),dims-1))),u)-P;
  float dst=dot(v,v)+.0000001;
  occ+=saturate((dot(v,N)-z*.00045)*rsqrt(dst)-.05)*saturate(1-dst/(radius*radius));
  dir=float2(-.73737*dir.x-.67549*dir.y,.67549*dir.x-.73737*dir.y);
 }
 return max(.18,1-occ*.23);
}
float shadows(float3 P,float3 N,float ndl,float angle,depth2d<float> shadow,constant Uniforms &u){
 float inc=2*u.lightDir.w/shadow.get_width();
 float3 s=(u.light*float4(P+N*inc*(1.45-ndl),1)).xyz;
 float2 st=s.xy*float2(.5,-.5)+.5;
 float outer=smoothstep(.89,1.,max(abs(s.x),abs(s.y)));
 if(outer>=1)return 1;
 constexpr sampler pcf(coord::normalized,filter::linear,compare_func::less_equal,address::clamp_to_edge);
 float v=0;
 float2 dir=float2(cos(angle),sin(angle))/shadow.get_width();
 for(int j=0;j<10;j++){
  v+=shadow.sample_compare(pcf,st+dir*sqrt(float(j)*.45),s.z-.007*inc);
  dir=float2(-.73737*dir.x-.67549*dir.y,.67549*dir.x-.73737*dir.y);
 }
 return mix(v*.1,1.,outer);
}
float lobe(float3 R,float3 L,float w,float rough){
 float m=1.0+rough*rough*w*.48;
 return exp2(-max(0.f,1-dot(R,L))*w/m)/m;
}
float3 studio(float3 R,float rough,constant Uniforms& u){
 float3 C=mix(float3(.028,.021,.047),float3(.19,.26,.39),smoothstep(-.18,.55,R.y));
 float3 L=u.lightDir.xyz;
 C+=u.sunColor.rgb*(lobe(R,L,155.,rough)*8.+lobe(R,L,12.,rough)*.75);
 C+=u.fill.rgb*(lobe(R,normalize(float3(.77,.05,.50)),60.,rough)*6.+lobe(R,normalize(float3(.84,.5,-.3)),15.,rough)*1.3);
 C+=u.rim.rgb*(lobe(R,normalize(float3(.54,.55,-.7)),30.,rough)*4.5);
 // Longbox reflections from the soundstage.
 float w=.028+.36*rough;
 float streak=exp2(-sq((R.y-.68+.17*R.x)/w));
 C+=streak*float3(.84,.94,1.1)*2.8/(1+rough*1.8);
 C+=u.fill.rgb*exp2(-sq((R.y+.31-.12*R.z)/(.025+.23*rough)))*1.3;
 float stripe=exp2(-sq((abs(R.x)-.92)/(.024+.2*rough)));
 C+=mix(u.rim.rgb,u.sunColor.rgb,step(0.,R.x))*stripe*.96;
 return C;
}
fragment half4 mirror(Surf in[[stage_in]],constant Uniforms& u[[buffer(0)]],texture2d<float> map[[texture(0)]]){
 if(in.world.y<.022)discard_fragment();
 float4 paint=pigment(in,map);
 float3 v=u.eye.xyz*float3(1,-1,1)-in.world,N=normalize(in.N);
 float3 R=reflect(-normalize(v),N);
 float3 diffuse=paint.rgb*(.19+paint.w+.73*saturate(dot(N,u.lightDir.xyz))*u.sunColor.rgb+.28*u.fill.rgb+.26*u.rim.rgb);
 float3 col=diffuse+studio(R,in.mat.y,u)*mix(float3(.04),paint.rgb,in.mat.x)*.43;
 return half4(half3(min(col,6.)),half(in.world.y));
}
float3 shafts(float3 eye,float3 dir,float dist,constant Uniforms &u){
 float3 C=0;
 for(int i=0;i<int(u.time.w);i++){
  Beam a=u.lights[i];
  float3 L=a.axis.xyz,S=eye-a.source.xyz;
  float dr=dot(dir,L),denom=max(.003,1-dr*dr);
  float h=dot(S,L),g=dot(S,dir);
  float q=(h*dr-g)/denom;
  float y=h+q*dr;
  float w=.13+max(0.,y)*a.axis.w;
  float3 v=S+dir*q-L*y;
  float d=dot(v,v)/(w*w);
  if(y>0 && q>0 && q<dist+3*w && d<5){
   float air=smoothstep(-1.,1.,(dist-q)/w)*smoothstep(0.,1.,y)*smoothstep(0.,.75,q);
   float f=air*exp2(-y*.098)*rsqrt(denom+.08)*(.37*exp2(-d*1.45)+.63*smoothstep(1.12,.45,d));
   C+=a.color.rgb*f;
  }
  float3 off=S-dir*g;
  float d2=dot(off,off);
  if(-g>0&&-g<dist+.5&&d2<6)C+=a.color.rgb*(.2/(.03+d2)+exp2(-d2*1.7))*(1.-smoothstep(1.,6.,d2));
 }
 return C;
}
float3 skyLight(float3 ray,constant Uniforms&u){
 float3 c=mix(u.fog.rgb*1.65,u.sky.rgb,smoothstep(-.07,.52,ray.y));
 if(u.sky.w>0){
  float2 pos=ray.xy/(abs(ray.z)+.38)*160;
  float2 uv=fract(pos)-.5;
  float value=hash(floor(pos));
  c+=u.sky.w*pow(value,46.)*exp2(-125*dot(uv,uv))*(.85+.55*sin(2*u.time.x+value*960));
  c+=u.sky.rgb*.5*noise(pos*.1);
 }
 return c;
}
kernel void illuminate(uint2 p[[thread_position_in_grid]],constant Uniforms &u[[buffer(0)]],
 texture2d<half,access::write> out[[texture(0)]], texture2d<half,access::read> color[[texture(1)]],
 texture2d<half,access::read> normal[[texture(2)]], depth2d<float> depth[[texture(3)]], depth2d<float> shadow[[texture(4)]], texture2d<half> reflected[[texture(5)]]){
 float2 dims=float2(out.get_width(),out.get_height());
 float2 st=(float2(p)+.5)/dims;
 float d=depth.read(p);
 float3 P=unproject(st,d,u);
 float3 v=u.eye.xyz-P;
 float dist=length(v);
 float3 V=v/dist;
 float z=linearD(d,u);
 float3 C;
 if(d==1) C=skyLight(-V,u);
 else{
  float rand=hash(float2(p))*6.283185;
  float4 material=float4(normal.read(p)),paint=float4(color.read(p));
  float3 N=normalDecode(material.xy);
  float3 R=reflect(-V,N);
  float metal=material.z,r=material.w;
  float3 L=u.lightDir.xyz;
  float nv=saturate(dot(V,N)),nl=saturate(dot(N,L));
  float ao=occlusion(st,P,N,z,dims,rand,depth,u);
  float sh=shadows(P,N,nl,rand,shadow,u);
  float3 base=paint.rgb;
  float3 ambient=mix(float3(.042,.035,.058),float3(.29,.33,.40),N.y*.5+.5);
  float3 cool=normalize(float3(.87,.35,.58));
  float3 edge=normalize(float3(.44,.66,-.72));
  float3 diff=ambient+u.sunColor.rgb*(nl*.78*sh)+u.fill.rgb*max(.0,dot(N,cool))*.67;
  diff+=u.rim.rgb*max(0.,dot(N,edge))*.75;
  diff+=min(1.,pow(1-nv,3.))*(u.fill.rgb*max(0.,-N.x)+u.rim.rgb*max(0.,N.x))*.88;
  float3 f0=mix(float3(.045),base,metal);
  float3 fresnel=f0+(1.-f0)*pow(1-nv,4.5)*(1-r*.74);
  float3 env=studio(R,r,u);
  C=ao*(diff*base*(1-.76*metal)+env*fresnel*(.5+.5*sh)*(1.-.6*r));
  C+=base*paint.w;
  if(N.y>.997&&abs(P.y)<.009&&u.eye.y>.01&&paint.w<.5){
   float grain=noise(P.xz*float2(17.,155.));
   float4 ref=float4(reflected.sample(lin,st));
   float spread=clamp(ref.w,.0,5.)*r;
   float2 adj=st+float2(0,(grain-.5)*.002);
   float levelR=clamp(1.+log2(.8+spread*1.64),1.,3.2);
   float3 bounce=float3(reflected.sample(mip,adj,level(levelR)).rgb);
   float str=(.061+.24*pow(1.-nv,3.))*(1.-r)*ao;
   C=C*.67+bounce*str*(grain*.21+.89);
  }
  float fog=saturate(1.-exp2(-u.fog.w*max(0.,dist-u.eye.w*.62)));
  C=mix(C,u.fog.rgb*1.7,fog);
 }
 C+=shafts(u.eye.xyz,-V,dist,u);
 out.write(half4(half3(C),half(z)),p);
}
kernel void pyramid(uint2 p[[thread_position_in_grid]],constant Uniforms &u[[buffer(0)]],texture2d<half,access::write> out[[texture(0)]],texture2d<half> src[[texture(1)]]){
 float2 res=float2(out.get_width(),out.get_height()),st=(float2(p)+.5)/res;
 float2 d=.605/res;
 half3 c=src.sample(lin,st).rgb*4;
 c+=src.sample(lin,st+d).rgb+src.sample(lin,st-d).rgb;
 d.x=-d.x;
 c+=src.sample(lin,st+d).rgb+src.sample(lin,st-d).rgb;
 out.write(half4(c*.125h,1),p);
}
float3 curve(float3 c){
 c*=.82;
 return saturate(c*(2.51*c+.03)/(c*(2.43*c+.59)+.14));
}
kernel void develop(uint2 p[[thread_position_in_grid]],constant Uniforms &u[[buffer(0)]],texture2d<half,access::write> out[[texture(0)]],texture2d<half> src[[texture(1)]],texture2d<half> g1[[texture(2)]],texture2d<half> g2[[texture(3)]],texture2d<half> g3[[texture(4)]],texture2d<half> g4[[texture(5)]],texture2d<half> g5[[texture(6)]],texture2d<half,access::read_write> accum[[texture(7)]]){
 float2 res=float2(out.get_width(),out.get_height()),st=(float2(p)+.5)/res;
 float2 coord=st-.5;
 float2 px=1./float2(src.get_width(),src.get_height());
 float4 a=float4(src.sample(lin,st));
 float coc=abs(1.-u.eye.w/max(.05,a.w))*u.fill.w*res.y*.008;
 float3 c=a.rgb;
 float rnd=hash(float2(p)+float2(31.,118.)*u.lens.z);
 if(coc>.55){
  float2 rot=float2(cos(rnd*6.28),sin(rnd*6.28));
  float base=1.;
  for(int i=0;i<28;i++){
   rot=float2(-.73737*rot.x-.67549*rot.y,.67549*rot.x-.73737*rot.y);
   float2 k=rot*sqrt((i+.4)/28.)*min(coc,9.)/res;
   float4 sample=float4(src.sample(lin,st+k));
   float match=saturate(.12+1.-min(1.,abs(1.-sample.a/a.a)*2));
   c+=sample.rgb*match;
   base+=match;
  }
  c/=base;
 }else if(float(src.get_width())>res.x*1.01){
  float2 r=px*.45;
  c=(c*1.35+float3(src.sample(lin,st+r).rgb+src.sample(lin,st-r).rgb+src.sample(lin,st+float2(-r.x,r.y)).rgb+src.sample(lin,st+float2(r.x,-r.y)).rgb))/5.35;
 }
 float3 light=float3(g1.sample(lin,st).rgb*.21h+g2.sample(lin,st).rgb*.36h+g3.sample(lin,st).rgb*.48h+g4.sample(lin,st).rgb*.52h+g5.sample(lin,st).rgb*.54h);
 float3 streak=0;
 if(u.post.z>.001){
  for(int j=1;j<11;j++){
   float2 k=float2(.00165*j*j,0);
   float3 s=float3(g2.sample(lin,st+k).rgb+g2.sample(lin,st-k).rgb);
   streak+=max(float3(0),s-2.)*(1.-.078*j);
  }
 }
 c+=u.rim.w*max(float3(0),light-.19)+u.post.z*streak*float3(.057,.089,.12);
 c*=u.sunColor.w*(1.02-.72*dot(coord,coord));
 c+=u.post.x*float3(1,.89,.72);
 c=curve(max(float3(0.),c));
 float l=dot(c,float3(.2126,.7152,.0722));
 c=mix(float3(l),c,1.10);
 c=pow(saturate(c),float3(1/2.2));
 c+=float3(.008,.009,.022);
 if(u.lens.w>1){
  float3 sum=c*c;
  if(u.lens.z>0)sum+=float3(accum.read(p).rgb);
  if(u.lens.z<u.lens.w-1){accum.write(half4(half3(sum),1),p);return;}
  c=sqrt(sum/u.lens.w);
 }
 float grain=hash(float2(p)+float2(27,51)*floor(u.time.x*60));
 c+=(grain+rnd-1)*.012;
 out.write(half4(half3(saturate(c*u.post.y)),1),p);
}
