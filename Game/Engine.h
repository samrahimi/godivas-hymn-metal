#pragma once
#include <array>
#include <deque>
#include <functional>
#include <utility>
#include <cstdio>
#include <string>
#include <vector>
#include <cmath>
#include <cstdint>

// Host-independent input and time. Gameplay runs at 120Hz even if the window changes refresh rate.
namespace StageKit {
struct Input {
 bool left=false,right=false,up=false,down=false,primary=false;
 bool dash=false,burst=false;
 V direction()const{return norm(V(float(right)-left,0,float(down)-up));}
 void consumed(){dash=burst=false;}
};
struct Clock {
 static constexpr double step=1./120.;
 double carry=0;
 template<class Tick>void update(double elapsed,Tick tick){
  carry+=clamp(elapsed,0.,.125);
  while(carry+1.e-10>=step){tick(float(step));carry-=step;}
 }
};
struct Stage {
 float xMin=-9.45,xMax=9.45,zMin=-1.16,zMax=8.32;
 V clampToFloor(V p)const{return {clamp(p.x,xMin,xMax),0,clamp(p.z,zMin,zMax)};}
 bool outside(V p,float border)const{return p.x<xMin-border||p.x>xMax+border||p.z>zMax+border||p.z<zMin-border;}
};
struct Dice {
 uint32_t state=92;
 float next(){state=state*1664525u+1013904223u;return (state>>8)*(1.f/16777216);}
 float range(float a,float z){return mix(a,z,next());}
};
inline float decay(float &value,float by){return value=max(0.f,value-by);}
inline V floorPoint(V p){return {p.x,0,p.z};}
inline float distance(V a,V b){return len(floorPoint(a-b));}
template<class T,class F> void process(std::vector<T>& group,F remove){
 group.erase(std::remove_if(group.begin(),group.end(),remove),group.end());
}
struct Particle {
 V p,v; unsigned color; float age,life,radius,gravity;
};
struct Effects {
 std::vector<Particle> bits;
 Dice dice;
 void pop(V p,unsigned color,int n,float strength=1,float radius=.085f){
  for(int i=0;i<n&&bits.size()<600;i++){
   V vel(dice.range(-6,6),dice.range(-2,9),dice.range(-6,6));
   bits.push_back({p,vel*strength,color,0,dice.range(.21,.58),radius*dice.range(.5,1.33),16*strength});
  }
 }
 void tick(float d){
  process(bits,[&](Particle& q){ q.p+=q.v*d; q.v.y-=q.gravity*d; q.age+=d; return q.age>q.life||q.p.y<0;});
 }
};
}
