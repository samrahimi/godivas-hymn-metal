#pragma once
// The parade automaton from the film. An arc-length spine replaces its
// fixed choreography so the jaws and armor track the live encounter.
namespace Dragon {
constexpr float scaleHead=1.155f;
inline V facing(V head,V target,float windup,float attack){
    V v=target-head;
    float az=clamp(.78f*atan2f(v.x,max(v.z,1.f)),-.84f,.84f);
    float alt=clamp(-.52f*atan2f(v.y,max(2.f,hypotf(v.x,v.z))),-.1f,.192f);
    return Basi::forward(az,alt-.123f-.139f*windup+.066f*attack);
}
inline V lip(V head,V aim,float windup,float attack){
    V up=norm(cross(aim,cross(V(0,1,0),aim)));
    return head+(aim*3.11f-up*(.695f+.28f*max(windup,attack)))*scaleHead;
}
inline V mouth(V head,V target,float windup=0,float attack=0){
    return lip(head,facing(head,target,windup,attack),windup,attack);
}
inline unsigned hue(int phase){return phase==2?0xff3a10:phase==1?0xca4aff:0x36eaff;}

// Only repaint the instances emitted by this particular copy of the rig.
// The original enameled plates and jewelry keep their underlying finish.
struct Coat {
    size_t first[Count];
    Coat(){for(int i=0;i<Count;i++)first[i]=inst[i].size();}
    void finish(int phase,float charge,float hit,float stun,bool face=false){
        hit*=face?1.f:.18f;
        if(!phase&&charge<=0&&hit<=0&&stun<=0)return;
        F3 accent=rgb(hue(phase)).f().xyz;
        F3 flare={1,.67f,.19f};
        for(int i=0;i<Count;i++)for(size_t j=first[i];j<inst[i].size();j++){
            auto &paint=inst[i][j].paint;
            F3 c=paint.xyz;
            float shine=paint.w;
            if(c.y>c.x*1.45f&&c.y>c.z&&c.y>.054f){
                if(phase&&shine<.25f){
                    // Re-enamel thermally stressed plates at each phase.
                    float k=c.y-.35f*c.x;
                    c=phase==1?F3{.67f*k,.13f*k,2.03f*k}:F3{1.92f*k,.102f*k,.148f*k};
                }
                if(shine>.25f&&phase)c=accent;
            }
            if(c.x>.80f&&c.y<.72f&&c.z<.075f){
                if(face&&shine>.35f&&phase)c=accent*.86f+F3{.15f,.12f,.09f};
                shine+=charge*(face?.83f:.38f);
            }
            if(stun>0)c=c*(1-.55f*stun)+F3{.013f,.127f,.25f}*stun;
            if(hit>0){
                c=c*(1-.64f*hit)+flare*(hit*.76f);
                shine+=hit*1.37f;
            }
            paint=F4{c.x,c.y,c.z,shine};
        }
    }
};

inline void spine(V head,V aim,float roll,int phase,float windup,float attack,float hurt,float stun,float death){
    float q=TAU*.073f*b;
    float wave=sinf(q),lift=cosf(q*1.69f);
    float coil=sin(2.74f*q);
    float low=1.52f+.24f*wave;
    // The tail climbs stage left. The low coil separates the boss from
    // the playable floor, staying well behind the hazard markers.
    const V n[]={
        head+aim*2, head, head-aim*2.13f,
        V(.86f*head.x-1.43f,head.y-.57f,-10.8f),
        V(.35f*head.x-1.2f,3.29f+.68f*wave,-12.3f),
        V(5.17f+.52f*lift,3.68f+.7f*lift,-12.19f),
        V(9.89f+.76f*wave,4.06f+wave+windup*.86f,-10.3f),
        V(10.51f+.42f*lift,2.64f+.72f*coil,-7.91f),
        V(7.44f+coil,low+.24f*coil,-6.83f+wave*.39f),
        V(1.76f,low-.31f*lift,-6.88f+.441f*lift),
        V(-4.56f+.52f*wave,1.55f+.312f*coil,-7.22f),
        V(-9.89f+lift,2.59f+.58f*wave,-7.91f),
        V(-10.26f+.633f*lift,4.745f+.47f*coil,-10.06f),
        V(-8.337f+.425f*wave,5.77f+1.09f*lift+windup,-10.32f),
        V(-7.595f+wave,5.53f+1.045f*lift+.498f*coil,-9.46f),
        V(-7.253f+wave,5.105f+.645f*lift,-8.99f)
    };
    constexpr int sections=13,N=130,K=49;
    V path[N+1];
    float arc[N+1];
    for(int i=0;i<=N;i++){
        float f=float(i)/N;
        float index=f*sections;
        int j=min(int(index),sections-1);
        path[i]=Basi::cat(n[j],n[j+1],n[j+2],n[j+3],index-j);
        float wavelet=(1-stun)*smooth(.01f,.26f,f)*(.068f+.068f*phase+.23f*attack);
        path[i]+=V(.18f*sinf(f*31-q),sinf(f*29-3*q),.28f*cosf(f*22-2*q))*wavelet;
        arc[i]=i?arc[i-1]+len(path[i]-path[i-1]):0;
    }
    Coat paint;
    int j=1;
    for(int i=0;i<=K;i++){
        float u=float(i)/K;
        float span=arc[N]-1;
        float dist=1+span*u*(1.155f-.155f*u);
        while(j<N&&arc[j]<dist)j++;
        V p=mix(path[j-1],path[j],sat((dist-arc[j-1])/max(.0001f,arc[j]-arc[j-1])));
        V dir=norm(path[max(0,j-2)]-path[min(N,j+1)]);
        float pitch=atan2f(dir.x,dir.z);
        V reference=V(cosf(pitch),0,-sinf(pitch));
        // Face the dorsal plates up and toward the outer rim of the coil.
        V up=norm(V(0,1,-.41f-.51f*(1-smooth(.10f,.29f,u))));
        V right=norm(cross(up,dir));
        float angle=atan2f(dot(right,cross(dir,reference)),dot(right,reference));
        float thick=(1.347f-.16f*smooth(.05f,.52f,u))*(1-.78f*smooth(.579f,1.046f,u));
        float sp=span*(1.155f-.31f*u)/K;
        float burst=death-(.04f+.406f*(1-u));
        float spin=0,sz=1;
        if(burst>0){
            // A wave of released springs travels from the tail to the neck.
            float dt=burst*2.6f;
            sz=1-smooth(.19f,.70f,dt);
            if(sz<=.012f)continue;
            spin=(2*rand1(i+733)-1)*16*dt;
            p+=V(11*(rand1(i+500)-.5f),4+4*rand1(i+201)-14*dt,6*(rand1(i+13)-.5f))*dt;
            if(p.y<-.61f)continue;
            for(int c=0;c<3;c++){
                V v(2*rand1(i+135*c)-1,2*rand1(i*28+c),2*rand1(i*315+c)-1);
                cone(p+v*dt,p+v*(dt+.23f),sz*.084f,.012f,Basi::amber);
            }
        }
        push();move(p);Basi::orient(dir);
        rz(angle+.102f*sinf(q*2-u*16)+roll*(1-smooth(.015f,.278f,u))+spin);rx(.42f*spin);scale(sz);
        Basi::collar(i,u,thick,sp);
        if(i==K)Basi::tail();
        pop();
    }
    paint.finish(phase,windup, hurt,stun);
}
inline void flashStar(V p,float radius,float angle,M m,int count=5){
    push();move(p);rx(-.255f);rz(angle);
    for(int j=0;j<count;j++){
        cone(V(),V(0,radius,0),.35f*radius,.003f,m);
        rz(TAU/count);
    }
    pop();
}
inline void chargeFX(V p,V aim,int phase,float charge,float recoil){
    float size=sat(charge+.51f*recoil);
    if(size<.012f)return;
    M core(0xffea93,.11f,.23f,3.8f),flame(hue(phase),.16f,.17f,4.9f);
    push();move(p);Basi::orient(aim);rz(t*3.93f);
    float r=(.53f+.061f*sinf(34*t))*size;
    ball({},r,core);
    for(int i=0;i<3;i++){
        push();ry(1.1f*i);rx(t*4.71f+i);ring({},r*1.22f,.055f*size,flame);pop();
    }
    for(int i=0;i<24;i++){
        float h=fract(i*.932f+t*(1.096f+rand1(i)));
        float a=t*(i%2?-1.09f:1.49f)+i*2.399f;
        float rad=.4f+(1-h)*(1.31f+rand1(i)*1.63f);
        V v(rad*cosf(a),rad*sinf(a)*.68f,h*.91f);
        cone(v,v*.78f,.014f,.071f*size,i%3?flame:core);
    }
    pop();
}
inline void finale(V p,int phase,float death){
    float age=(death-.446f)*2.6f;
    if(age<.0001f)return;
    float k=1-smooth(.04f,.57f,age);
    M fire(0xffb834,.09f,.18f,4.31f),flash(0xffeea3,.15f,.17f,5.61f);
    if(k>.01f){
        float r=1.41f+4.51f*smooth(0,.28f,age);
        ball(p,r*k,flash);
        for(int i=0;i<3;i++){
            push();move(p);rx(-.21f+i*.56f);rz(i+age*2);
            ring({},r*(1+.22f*i),.13f*k,i?fire:Basi::ice);
            pop();
        }
    }
    for(int i=0;i<129;i++){
        float dt=age-.085f*rand1(i+125);
        if(dt<0)continue;
        float a=i*2.39996f,mag=6.15f+rand1(423+i)*11.63f;
        V vel(mag*sinf(a),mag*cosf(a)+4,9*rand1(i*33)-4);
        V at=p+vel*dt-V(0,12.41f*dt*dt,0);
        if(at.y<-.55f)continue;
        float sz=1-smooth(.41f+.33f*rand1(714+i),1.24f,dt);
        if(sz<.01f)continue;
        if(i<20){
            push();move(at);rz(a+dt*(8+10*rand1(i)));rx(a*.5f+dt*4.62f);scale((.17f+.32f*rand1(123+i))*sz);
            // Loose cogs, retaining rings and pieces of the pressure casing.
            ring({},.72f,.194f,i%3==2?Basi::mint:Basi::electrum);
            if(i%3==0)for(int j=0;j<9;j++){
                rz(TAU/9);box(V(0,.9,0),V(.33,.4,.31),Basi::gold);
            }
            pop();
        }else{
            M glow=i%3==2?M(hue(phase),.08,.24,4):i%3?fire:flash;
            if(i%4==0)flashStar(at,.267f*sz,a+dt*4.23f,glow);
            else cone(at,at-(vel-V(0,24.82f*dt,0))*.054f,.102f*sz,.013f,glow);
        }
    }
}
inline void draw(V head,V lookAt,int phase,float windup,float attack,float hurt,float stun,float death){
    if(death>=1)return;
    V dir=facing(head,lookAt,windup,attack);
    V jaw=lip(head,dir,windup,attack);
    float expire=smooth(0,.18f,death);
    dir=norm(dir+V(0,expire*.375f+.056f*hurt-.083f*stun,0));
    float roll=.076f*sinf(2.13f*t)+.131f*hurt*cosf(19*t)
               +.13f*stun*sinf(7*t)+expire*(.225f*sinf(22*death)+.072f*sinf(91*death));
    V origin=head+V(.14f*sinf(t*42)*hurt,0,-.16f*hurt);
    if(death>0){
        finale(head,phase,death);
        origin+=V(.104f*sinf(119*death)*expire,1.37f*expire,0);
        attack=windup=stun=0;
    }
    if(death<.724f)spine(origin,dir,roll,phase,windup,attack,hurt,stun,death);
    float size=scaleHead*(1+.043f*attack+.079f*expire)*(1-smooth(.443f,.526f,death));
    if(size<=.025f)return;
    auto pose=Basi::gesture(2,0);
    pose.pos=V();
    pose.dir=dir; pose.roll=roll;
    pose.gape=sat(.159f+.112f*kick+.087f*sinf(t*5.77f)+.637f*windup+.94f*attack+.27f*hurt+.65f*stun+.84f*expire);
    pose.wink=max(pose.wink*(1-windup)*(1-attack),sat(.751f*stun+.99f*expire));
    pose.lick=.81f*(1-stun)*(1-attack)*(1-windup);
    pose.spirit=sat(.43f+.11f*phase+.71f*windup+.37f*attack-.5f*stun);
    Coat mask;
    push();move(origin);scale(size);
    Basi::head(pose);
    pop();
    mask.finish(phase,windup,sat(.53f*hurt*hurt*(1-.36f*windup)+expire*(.24f+.147f*sinf(death*86)+.48f*smooth(.3f,.45f,death))),stun*.68f,true);
    // The optical gauges cross out before the last spring lets go.
    if(expire>.15f){
        push();move(origin);scale(size);Basi::orient(dir);rz(roll);
        float lens=smooth(.14f,.75f,expire);
        for(int s:{-1,1}){
            push();move(1.10f*s,.975f,1.122f);ry(.49f*s);rz(.13f*s);
            move(0,-.024f,.503f);scale(lens);
            rod(V(),V(0,0,.077f),.538f,Basi::abyss);
            for(int j:{-1,1}){
                V line(.278f,.278f*j,.0f),middle(0,0,.117f);
                tube(middle-line,middle+line,.096f,M(0xff483b,.06f,.20f,3.1f));
            }
            pop();
        }
        pop();
    }
    chargeFX(jaw,dir,phase,windup,attack);
    if(stun>.029f){
        for(int i=0;i<5;i++){
            float a=i*TAU/5+t*3.821f;
            V star=head+V(2.17f*cosf(a),2.82f+.33f*sinf(a),2.42f*sinf(a));
            flashStar(star,stun*(i%2?.354f:.477f),i+t*6,House::glow);
        }
    }
}
} // namespace Dragon
