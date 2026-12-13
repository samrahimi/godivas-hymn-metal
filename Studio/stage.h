#pragma once
#include <algorithm>
#include <vector>
#include <cstdio>
#include <string>
#include <cmath>
#include <simd/simd.h>
using std::max,std::min,std::clamp,std::string,std::vector;
constexpr float PI=3.14159265f,TAU=6.2831853f;
using F4=simd_float4;
using F3=simd_float3;
using Mat=simd_float4x4;
struct V{
 float x,y,z;
 V(float x=0,float y=0,float z=0):x(x),y(y),z(z){}
 explicit V(F3 a):x(a.x),y(a.y),z(a.z){}
 V operator+(V q)const{return V(x+q.x,y+q.y,z+q.z);}
 V operator-(V q)const{return V(x-q.x,y-q.y,z-q.z);}
 V operator-()const{return V(-x,-y,-z);}
 V operator*(float q)const{return V(x*q,y*q,z*q);}
 V operator/(float q)const{return *this*(1/q);}
 V& operator+=(V q){return *this=*this+q;}
 V& operator-=(V q){return *this=*this-q;}
 F4 f(float w=0)const{return F4{x,y,z,w};}
};
inline V operator*(float f,V v){return v*f;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
inline float len(V v){return sqrtf(dot(v,v));}
inline V norm(V v){return v/max(1.e-8f,len(v));}
inline float sat(float v){return clamp(v,0.f,1.f);}
inline float smooth(float a,float b,float x){float f=sat((x-a)/(b-a));return f*f*(3-2*f);}
inline float mix(float a,float b,float f){return a+f*(b-a);}
inline V mix(V a,V b,float f){return a+(b-a)*f;}
inline float fract(float f){return f-floorf(f);}
inline float rand1(int i){uint32_t n=uint32_t(i)*747796405u+2891336453u; n=((n>>((n>>28u)+4u))^n)*277803737u;return float((n>>22)^n)*(1.f/4294967296.f);}
inline V rgb(unsigned color){
 static float table[256];
 static bool init=false;
 if(!init){for(int i=0;i<256;i++)table[i]=powf(i/255.f,2.2f);init=true;}
 return V(table[(color>>16)&255],table[(color>>8)&255],table[color&255]);
}
struct M{
 V col;
 float metal, rough, glow;
 M(unsigned c=0xFFFFFF,float m=.25,float r=.30,float g=0):col(rgb(c)),metal(m),rough(r),glow(g){}
 M(V c,float m,float r,float g=0):col(c),metal(m),rough(r),glow(g){}
};
struct Xform{
 F4 x,y,z,p;
 F4 vec(V v)const{return x*v.x+y*v.y+z*v.z;}
 F4 pt(V v)const{return p+vec(v);}
};
Xform cur;
Xform stack_[256]; int nstack=0;
void push(){stack_[nstack++]=cur;}
void pop(){cur=stack_[--nstack];}
void move(V v){cur.p=cur.pt(v);}
void move(float x,float y,float z){move(V(x,y,z));}
void scale(float x,float y,float z){cur.x*=x; cur.y*=y; cur.z*=z;}
void scale(float v){scale(v,v,v);}
void rotaxes(F4 &a,F4 &b,float angle){float c=cosf(angle),s=sinf(angle);F4 q=c*a+s*b;b=c*b-s*a;a=q;}
void rx(float a){rotaxes(cur.y,cur.z,a);}
void ry(float a){rotaxes(cur.z,cur.x,a);}
void rz(float a){rotaxes(cur.x,cur.y,a);}
struct Instance{Xform m;F4 paint, params;};
enum Shapes {Cube, Soft, SoftLo, Sphere, SphereLo, SphereMini, Cyl, CylLo, CylMini, Donut, DonutLo, TextShape,Count};
vector<Instance> inst[Count];
float t,b,kick,snare,energy,voice;
struct Cam{
 V pos={0,3,10}, look={0,2,0};
 float fov=37,roll=0,dof=.45,exposure=1,glow=.12,haze=.048,flare=.15;
 V sun={-.50,.72,.62},sunColor={2.25,1.86,1.54},fill={.24,.47,.84},rim={1.50,.28,.15};
 V sky={.008,.016,.048},fog={.055,.086,.18};
 float flash=0,fade=1,stars=0,focus=0;
} cam;
void camera(V eye,V aim,float fov=37,float roll=0){cam.pos=eye;cam.look=aim;cam.fov=fov;cam.roll=roll;}
struct Beam{ F4 source,axis,color; };
Beam beams[20]; int nBeam=0;
void beam(V a,V d,float r,unsigned c,float l){
 if(nBeam<20)beams[nBeam++]={cur.pt(a),norm(V(cur.vec(d).xyz)).f(r),(rgb(c)*l).f()};
}
void put(Shapes id,Xform m,M mat,float u=0,float v=0){
 inst[id].push_back({m,mat.col.f(mat.glow),F4{mat.metal,mat.rough,u,v}});
}
float unitScale(){return simd_length(cur.x.xyz);}
float angular(F4 p, float r){
 return fabsf(r)*unitScale()/max(.08f,simd_length(p.xyz-cam.pos.f().xyz));
}
void box(V a,V size,M m,float bevel=0){
 V d=size*.5;
 float r=min(bevel,min({d.x,d.y,d.z}));
 F4 p=cur.pt(a);
 if(r<.0001f){put(Cube,{cur.x*d.x,cur.y*d.y,cur.z*d.z,p},m);return;}
 Xform xf={cur.x,cur.y,cur.z,p};
 xf.x.w=d.x-r;xf.y.w=d.y-r;xf.z.w=d.z-r;
 put(angular(p,r)>.006?Soft:SoftLo,xf,m,r);
}
void ball(V a,V r,M m){
 F4 p=cur.pt(a);float k=angular(p,max({r.x,r.y,r.z}));
 put(k>.038?Sphere:(k>.007?SphereLo:SphereMini),{cur.x*r.x,cur.y*r.y,cur.z*r.z,p},m);
}
void ball(V a,float r,M m){ball(a,V(r,r,r),m);}
void cone(V a,V end,float R,float r,M m){
 V z=end-a;if(dot(z,z)<1.e-12)return;
 V x=norm(cross(fabsf(z.y)>.85f*len(z)?V(1,0,0):V(0,1,0),z)),y=norm(cross(z,x));
 F4 p=cur.pt((a+end)*.5);
 float k=angular(p,max(R,r));
 Xform mtx={cur.vec(x),cur.vec(y),cur.vec(z),p};
 mtx.z.w=len(z);
 put(k>.03?Cyl:(k>.006?CylLo:CylMini),mtx,m,R,r);
}
void rod(V a,V e,float r,M m){cone(a,e,r,r,m);}
void tube(V a,V e,float r,M m){rod(a,e,r,m);ball(a,r,m);ball(e,r,m);}
void ring(V c,float r,float s,M m){F4 p=cur.pt(c);put(angular(p,r)>.052?Donut:DonutLo,{cur.x,cur.y,cur.z,p},m,r,s);}
struct Letter{float x,y,w,h,advance,cap;};
constexpr int fontCount=7, cell=192;
Letter letters[fontCount*96];
void label(const string& str,V c,float w,float h,M m,int font=0){
 auto idx=[&](unsigned char v){return max(0,min(95,v-32))+96*font;};
 if(str.empty())return;
 float xmax=0,xmin=letters[idx(str.front())].x;
 for(char ch:str)xmax+=letters[idx(ch)].advance;
 Letter &last=letters[idx(str.back())];xmax+=last.x+last.w-last.advance;
 float dx=w/max(.1f,xmax-xmin),dy=h/max(1.f,last.cap);
 // Keep each face near its natural proportions, centering within the plate.
 if(str.size()>1&&font!=4){
  dx=min(dx,dy*(font==5?1.115f:1.10f));
  dy=min(dy,dx*(font==2?1.25f:1.19f));
 }
 float x=c.x-dx*(xmax+xmin)*.5f;
 for(char ch:str){
  int i=idx(ch);Letter l=letters[i];
  if(ch!=' '){
   F4 p=cur.pt(V(x+(l.x+l.w*.5)*dx,c.y+(l.y+l.h*.5f)*dy-.5f*dy*l.cap,c.z));
   Xform tr={cur.x*(l.w+8)*.5f*dx,cur.y*(l.h+8)*.5f*dy,cur.z,p};
   tr.x.w=(l.w+8)/cell; tr.y.w=(l.h+8)/cell;
   put(TextShape,tr,m,i%24,i/24);
  }
  x+=l.advance*dx;
 }
}
struct Uniforms{
 Mat vp,light,inv;
 F4 eye,forward,lightDir,sunColor,fill,rim,sky,fog,time,post,lens;
 Beam lights[20];
};
Mat view(V origin,V f,float roll){
 V z=norm(f),x=norm(cross(z,V(0,1,0))),y=cross(x,z);
 V r=x*cosf(roll)+y*sinf(roll),u=y*cosf(roll)-x*sinf(roll);
 return simd_transpose(Mat{r.f(-dot(origin,r)),u.f(-dot(origin,u)),z.f(-dot(origin,z)),F4{0,0,0,1}});
}
Uniforms uniforms(){
 Uniforms u={};
 float q=1.f/tanf(cam.fov*PI/360);
 float near=.055,far=220;
 Mat proj={F4{q*9/16,0,0,0},F4{0,q,0,0},F4{0,0,far/(far-near),1},F4{0,0,-near*far/(far-near),0}};
 u.vp=simd_mul(proj,view(cam.pos,cam.look-cam.pos,cam.roll));
 u.inv=simd_inverse(u.vp);
 float focus=cam.focus>0?cam.focus:len(cam.pos-cam.look);
 float radius=max(5.2f,min(45.f,focus*2.15f/q+1.5f));
 float ortho=1/radius;
 Mat shadowProj={F4{ortho,0,0,0},F4{0,ortho,0,0},F4{0,0,.01,0},F4{0,0,.5,1}};
 u.light=simd_mul(shadowProj,view(cam.look,-cam.sun,0));
 u.eye=cam.pos.f(focus);
 u.forward=norm(cam.look-cam.pos).f(q);
 u.lightDir=norm(cam.sun).f(radius);
 u.sunColor=cam.sunColor.f(cam.exposure);
 u.fill=cam.fill.f(cam.dof);
 u.rim=cam.rim.f(cam.glow);
 u.sky=cam.sky.f(cam.stars);
 u.fog=cam.fog.f(cam.haze);
 u.time=F4{t,b,kick,float(nBeam)};
 u.post=F4{cam.flash,cam.fade,cam.flare,energy};
 u.lens=F4{near,far,0,0};
 std::copy(beams,beams+nBeam,u.lights);
 return u;
}
void reset(float seconds){
 for(auto& v:inst)v.clear();
 nBeam=nstack=0;
 cur={F4{1,0,0,0},F4{0,1,0,0},F4{0,0,1,0},F4{0,0,0,1}};
 cam=Cam();
 static float sound[42000][5];
 static bool init=false;
 if(!init){
  auto file=fopen("rhythm.bin","rb");
  if(!file)abort();fread(sound,1,sizeof sound,file);fclose(file);
  init=true;
 }
 t=seconds;int i=max(0,min(41998,int(t*200)));float f=t*200-i;
 auto sample=[&](int j){return mix(sound[i][j],sound[i+1][j],f);};
 b=sample(0);kick=sample(1);snare=sample(2);energy=sample(3);voice=sample(4);
}

#include "identity.h"
