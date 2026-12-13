// BASILISK | A serpentine, articulated parade automaton.
// The entire rig is evaluated analytically at each frame, so cuts can jump in time.
#pragma once
#include "../../StageKit/Scene.h"
namespace Basi {
using namespace StageKit;
inline const M abyss(0x05182a,.48f,.23f), black(0x070512,.24f,.19f),
    jade(0x039774,.47f,.235f), pine(0x056357,.52f,.24f), mint(0x25d9a8,.44f,.245f),
    petrol(0x064057,.54f,.235f),
    copper(0xb64818,.73f,.225f), gold(0xffae31,.72f,.205f),
    electrum(0xffda75,.63f,.185f), enamel(0xffecd0,.24f,.225f),
    cherry(0xac0b24,.42f,.235f), flame(0xfb3e16,.39f,.245f),
    merlot(0x39061f,.23f,.3f), vermilion(0xff3154,.20f,.24f),
    ice(0x72ffef,.14f,.245f,2.2f),
    amber(0xffb014,.20f,.27f,1.4f), light(0xfffded,.14f,.24f,2.5f);

inline V forward(float yaw,float pitch){
    return V(sinf(yaw)*cosf(pitch),-sinf(pitch),cosf(yaw)*cosf(pitch));
}
inline void orient(V dir){
    ry(atan2f(dir.x,dir.z));
    rx(-atan2f(dir.y,sqrtf(dir.x*dir.x+dir.z*dir.z)));
}
inline void leaf(V a,V c,float w,float h,M col,float roll=0){
    push(); move((a+c)*.5f);
    orient(c-a); rz(roll);
    ball(V(),V(w,h,len(c-a)*.5f),col);
    pop();
}
inline V cubic(V a,V c,V d,V e,float u){
    float v=1-u;
    return a*(v*v*v)+c*(3*v*v*u)+d*(3*v*u*u)+e*(u*u*u);
}
// Tapered enamel filigree, whiskers, brows and antlers.
inline void curl(V a,V c,V d,V e,float r,float tip,M col,int n){
    V p=a;
    float pr=r;
    for(int i=1;i<=n;i++){
        float u=float(i)/n;
        V q=cubic(a,c,d,e,u);
        float qr=mix(r,tip,u);
        cone(p,q,pr,qr,col);
        if(i<n) ball(q,qr,col);
        p=q; pr=qr;
    }
}
inline V cat(V p,V q,V r,V s,float v){
    return q+((r-p)+((2*p-5*q+4*r-s)+(3*(q-r)+s-p)*v)*v)*(.5f*v);
}
inline V flight(float u){
    // A broad S across the skyline, then one close pass over the orchestra pit.
    static const V nodes[]={
        V(-11,13,-36),V(-17,8,-30),V(-19,5,-24),
        V(-16,6,-16),V(-10,10,-8),V(-4,8,-5),V(3.5,7,-6),
        V(9,9,-2),V(8,8,6),V(0,5,10),V(-9,7,9),V(-16,13,4),
        V(-18,15,-3),V(-15,16,-12)};
    float x=8*u+3;
    if(x<0) return nodes[0]+V(7,-3,4)*x;
    int i=clamp(int(x),0,11);
    V p=i==0 ? nodes[0]-V(7,-3,4): nodes[i-1];
    return cat(p,nodes[i],nodes[i+1],nodes[i+2],x-i);
}

struct Pose {
    V pos,dir;
    float roll,gape,spirit,wink,lick;
};

inline Pose gesture(int mode,float u){
    // Facial accents use the same drum and vocal envelopes as the musicians.
    Pose p;
    float counter=TAU*b*.125f, breather=sinf(TAU*b*.0625f);
    float popBeat=smooth(.05f,.90f,kick);
    float pulse=.5f+.5f*sinf(TAU*b-1.0f);
    float blinkPhase=fmodf(b+2.6f,6.5f);
    float blink=1-smooth(.02f,.19f,fabsf(blinkPhase-.26f));
    if(mode==0){
        p.pos=flight(u);
        V track=norm(flight(u+.014f)-flight(u-.014f));
        float attention=smooth(.18f,.36f,u)*(1-smooth(.66f,.83f,u));
        p.dir=norm(mix(track,norm(V(0,6,20)-p.pos),.40f*attention)+V(0,.095f*sinf(counter*1.85f),0));
        p.roll=.30f*sinf(TAU*u*1.7f)+.09f*sinf(counter);
        p.spirit=.20f+.50f*attention;
        p.gape=sat(.23f+.57f*attention+.17f*sinf(counter*2)+.16f*popBeat);
        p.wink=blink;
        p.lick=attention;
    } else if(mode==1) {
        // Lean down to inspect the fiddle, snap back, then play along.
        float lean=powf(.5f+.5f*sinf(TAU*u*2.65f-.7f),2.0f);
        float accent=.5f+.5f*cosf(counter*2);
        float sway=sinf(TAU*u*1.24f+.5f);
        p.pos=V(2.70f*sway+.33f*sinf(counter),
                7.62f-.64f*lean+.22f*sinf(counter*2)+.22f*popBeat+.28f*breather,
                -5.46f+.87f*lean+.32f*sinf(counter));
        float yaw=-.42f*sway+.18f*sinf(counter*.58f);
        float pitch=.25f+.20f*lean+.10f*sinf(counter*2)-.12f*popBeat;
        p.dir=forward(yaw,pitch);
        p.roll=.15f*sinf(counter+.45f)-.14f*sway;
        p.spirit=sat(.85f-.80f*lean+.17f*snare);
        p.gape=sat(.14f+.35f*voice+.18f*accent+.20f*snare+.35f*lean);
        p.wink=blink;
        // Tuck the fork back in as the snout swoops over the drummer.
        p.lick=.72f*(1-.9f*lean);
    } else {
        float sway=sinf(counter*.5f+.42f);
        p.pos=V(3.79f*sway+.44f*sinf(counter*1.5f),
                7.62f+.57f*sinf(counter*2)+.23f*popBeat+.33f*breather,
                -5.13f+.69f*cosf(counter*.5f));
        p.dir=forward(-.42f*sway+.23f*cosf(counter),.15f+.16f*sinf(counter*2+.86f)-.16f*popBeat);
        p.roll=.25f*sinf(counter)+.095f*sinf(TAU*b*.5f);
        p.spirit=.78f+.22f*breather;
        p.gape=sat(.25f+.23f*pulse+.26f*popBeat+.23f*voice+.25f*snare);
        p.wink=blink;
        p.lick=.56f+.44f*cosf(counter);
    }
    return p;
}

// Rolls of overlapping, enamelled armour on a dark flexible spine. One
// independently oriented collar per vertebra, with a train of running lights.
inline void collar(int i,float u,float thick,float spacing){
    float oscillate=.5f+.5f*sinf(.68f*i-PI*b);
    float flare=powf(oscillate,3.0f);
    M circuit(0x63fff1,.21f,.23f,.4f+2.5f*flare+.4f*kick);
    push(); scale(thick,thick,spacing);
    ball(V(),V(.927f,.95f,1.26f),abyss);
    cone(V(0,0,-.6f),V(0,0,.46f),1.01f,.936f,i%3==0 ? pine : jade);
    ring(V(0,0,-.53f),.992f,.054f,gold);
    ball(V(0,-.868f,.05f),V(.74f,.20f,.74f),i%5==0 ? electrum : enamel);
    for(int s:{-1,1}){
        push(); rz(-s*1.02f);
        ball(V(0,.93f,-.08f),V(.39f,.142f,.85f),i%2 ? mint : jade);
        pop();
        ball(V(.96f*s,-.052f,0),V(.126f,.248f,.47f),gold);
        ball(V(1.03f*s,-.048f,0),V(.101f,.168f,.31f),petrol);
        ball(V(1.10f*s,-.045f,.04f),V(.063f,.102f,.184f),circuit);
    }
    push(); scale(.49f,1,1);
    float crest=(1-.4f*u)*(.77f+.16f*flare+.14f*(i%2)+.07f*snare);
    cone(V(0,.89f,.08f),V(0,1+.34f*crest,-.19f),.47f,.30f,copper);
    cone(V(0,1+.32f*crest,-.17f),V(0,1+crest,-1.0f),.313f,.015f,i%3 ? flame : gold);
    pop();
    pop();
}

inline void tail(){
    // Gold prongs around the jewel at the tail.
    cone(V(0,0,.37f),V(0,0,-.61f),.30f,.167f,electrum);
    ring(V(0,0,-.54f),.18f,.05f,cherry);
    ball(V(0,0,-1.06f),V(.21f,.25f,.68f),ice);
    for(int s:{-1,1}){
        curl(V(0,0,-.48f),V(.57f*s,.03f,-.81f),V(.51f*s,.02f,-1.43f),V(0,0,-2.12f),.134f,.018f,gold,7);
    }
}

inline void body(const Pose& p,int mode,float u){
    constexpr int N=160, K=51;
    V spine[N+1],knots[15];
    float arc[N+1];
    float loop=TAU*b*.0625f;
    float coil=sinf(loop), rise=cosf(2*loop);
    if(mode!=0){
        V q=p.pos;
        knots[0]=q+p.dir*2.22f;
        knots[1]=q;
        knots[2]=q-p.dir*2.22f;
        knots[3]=V(.90f*q.x-1.48f,q.y-1.56f,-9.24f+.36f*coil);
        knots[4]=V(.55f*q.x-.45f,3.76f+.56f*rise,-9.30f);
        knots[5]=V(4.54f+.33f*coil,3.31f+.39f*coil,-8.54f);
        knots[6]=V(7.70f+.49f*rise,3.17f+.41f*rise,-6.66f);
        knots[7]=V(6.50f+.59f*coil,2.11f+.33f*coil,-4.24f);
        knots[8]=V(1.93f,1.41f+.14f*rise,-4.46f);
        knots[9]=V(-4.26f+.58f*coil,1.49f+.19f*coil,-4.66f);
        knots[10]=V(-8.38f+.43f*rise,2.23f+.55f*rise,-5.22f);
        knots[11]=V(-9.31f+.58f*coil,4.45f+.52f*coil,-7.68f);
        knots[12]=V(-7.50f+1.05f*rise,5.35f+1.13f*rise,-8.43f);
        knots[13]=V(-7.53f+.82f*coil,6.07f+.68f*rise,-7.10f);
    }
    for(int i=0;i<=N;i++){
        float x=float(i)/N;
        if(mode==0){
            spine[i]=flight(u-.82f*x);
            float wiggle=smooth(0,.27f,x);
            spine[i]=spine[i]+V(.44f*wiggle*sinf(13*x-1.37f*loop),.67f*wiggle*sinf(21*x-2*loop),.21f*wiggle*cosf(25*x-2*loop));
        }else{
            float index=11*x+1;
            int j=min(11,int(index));
            spine[i]=cat(knots[j-1],knots[j],knots[j+1],knots[j+2],index-j);
        }
        arc[i]=i==0 ? 0 : arc[i-1]+len(spine[i]-spine[i-1]);
    }
    // Resample by arc length so collars do not slide apart on a tight turn.
    float length=mode==0?min(41.f,arc[N]):arc[N];
    int j=1;
    V up=V(0,1,0);
    for(int i=0;i<=K;i++){
        float x=float(i)/K;
        float distance=.94f+(length-.94f)*x*(1.21f-.21f*x);
        while(j<N && arc[j]<distance) j++;
        V point=mix(spine[j-1],spine[j],sat((distance-arc[j-1])/max(.0001f,arc[j]-arc[j-1])));
        V dir=norm(spine[max(j-2,0)]-spine[min(N,j+1)]);
        // Parallel transport for the aerial pass. Onstage roll the upper
        // collars through the neck to keep the belly flat on the floor.
        if(mode!=0){
            float knot=11.f*(j-.5f)/N;
            float theta=.5f*PI*smooth(.45f,1.91f,knot)*(1-smooth(2.f,3.70f,knot));
            up=V(0,cosf(theta),-sinf(theta));
        }
        V right=norm(cross(up,dir));
        up=norm(cross(dir,right));
        float yaw=atan2f(dir.x,dir.z);
        V zeroRight=V(cosf(yaw),0,-sinf(yaw));
        V zeroUp=cross(dir,zeroRight);
        float roll=atan2f(dot(right,zeroUp),dot(right,zeroRight));
        float spacing=(length-.94f)*(1.21f-.42f*x)/K;
        float thick=(1.26f-.12f*smooth(.05f,.50f,x))*(1-.79f*smooth(.52f,1.04f,x));
        push(); move(point); orient(dir);
        rz(roll+.11f*sinf(loop*2-14*x)+p.roll*(1-smooth(.01f,.23f,x)));
        collar(i,x,thick,spacing);
        if(i==K) tail();
        pop();
    }
}

inline void eye(const Pose& p,int side){
    float s=side;
    float raised=p.spirit;
    float lift=.055f*sinf(PI*b+.74f*s)+.074f*kick;
    float blink=p.wink;
    push(); move(1.10f*s,.975f,1.122f); ry(.49f*s); rz(.13f*s);
    // Enamel-and-brass bezel. The glowing gold eyes narrow to a line when blinking.
    ball(V(),V(.807f,.733f,.395f),gold);
    ball(V(0,0,.06f),V(.754f,.679f,.389f),abyss);
    push(); move(0,-.036f,.224f);
    scale(1,(.89f+.11f*raised)*(1-.946f*blink),1);
    ball(V(),V(.677f,.583f,.337f),M(0xffd65d,.13f,.22f,.38f));
    float gaze=-.126f*s+.071f*sinf(.25f*PI*b);
    float focus=-.015f+.047f*cosf(.63f*PI*b);
    move(gaze,focus,.228f);
    ball(V(),V(.398f,.47f,.177f),M(0xff741d,.17f,.22f,.78f));
    ball(V(0,0,.048f),V(.323f,.404f,.156f),amber);
    ball(V(0,0,.107f),V(.146f+.083f*raised,.37f,.149f),black);
    ball(V(-.092f,.167f,.235f),.084f,light);
    ball(V(.097f,-.128f,.247f),.037f,light);
    pop();
    // Golden lashes. The longer, red line sweeps out into the mane.
    curl(V(-.65f*s,-.03f,.27f),V(-.55f*s,-.74f,.42f),V(.47f*s,-.85f,.37f),V(.81f*s,-.13f,.20f),.042f,.113f,copper,8);
    push(); move(0,.48f+.16f*raised+lift-.18f*blink,.39f);
    rz((.38f-.26f*raised)*s);
    V a=V(-.75f*s,-.09f,.04f), c=V(-.115f*s,.06f,.095f), d=V(.81f*s,-.12f,.06f), e=V(1.60f*s,.57f,-.61f);
    curl(a,c,d,e,.22f,.017f,cherry,10);
    V up(0,.113f,.025f);
    curl(a+up,c+up*2,d+up*2,e+up,.192f,.024f,flame,10);
    curl(a+V(0,-.063f,.14f),c+V(0,-.115f,.11f),d+V(0,-.12f,.041f),e,.073f,.008f,electrum,8);
    ball(a+V(0,.044f,.086f),.167f,flame);
    pop();
    pop();
}

inline void horns(const Pose& p,int side){
    float s=side;
    // Swept antlers branch towards the upper rear. Stepped collars at their roots.
    push(); move(1.14f*s,1.39f,-.47f); rz(-.126f*s*(.7f+.3f*p.spirit));
    V root, a(.393f*s,.69f,-.22f), c(.72f*s,1.26f,-.44f);
    cone(root,a,.465f,.319f,copper);
    cone(root*.68f+a*.32f,a*.40f,.444f,.421f,amber);
    cone(a*.53f,a*.91f,.408f,.35f,electrum);
    cone(a*.93f,c,.318f,.217f,gold);
    cone(a,c*.72f,.338f,.301f,petrol);
    cone(c*.73f,c*.813f,.296f,.29f,electrum);
    curl(c,V(.94f*s,1.57f,-.64f),V(1.22f*s,1.44f,-1.37f),
         V(1.42f*s,2.56f,-1.65f),.226f,.018f,electrum,9);
    curl(V(.56f*s,1.f,-.39f),V(1.29f*s,1.14f,-.75f),V(1.54f*s,.76f,-1.23f),
         V(1.88f*s,1.26f,-1.53f),.16f,.017f,gold,7);
    curl(V(.92f*s,1.44f,-.82f),V(.84f*s,1.83f,-.87f),V(.65f*s,1.92f,-1.13f),
         V(.75f*s,2.21f,-1.28f),.113f,.012f,gold,6);
    pop();
}

inline void gill(const Pose& p,int side){
    float s=side;
    push(); move(1.51f*s,.066f,-.071f); ry(PI*.5f*s);
    ball(V(),V(.954f,.959f,.53f),pine);
    rod(V(),V(0,0,.526f),.69f,copper);
    ring(V(0,0,.524f),.662f,.074f,electrum);
    rod(V(0,0,.53f),V(0,0,.604f),.587f,abyss);
    ring(V(0,0,.60f),.515f,.036f,ice);
    push(); rz(.27f*b*s);
    for(int i=0;i<10;i++){
        rz(TAU*.10f);
        leaf(V(.28f,.01f,.622f),V(.425f,.214f,.63f),.053f,.058f,gold);
    }
    pop();
    ball(V(0,0,.596f),V(.291f,.291f,.13f),gold);
    ball(V(0,0,.665f),V(.202f,.202f,.119f),M(0x57ffff,.2f,.20f,1.85f+.96f*kick));
    pop();
    // Fan of individual fluted crest plates. They flex like ears.
    float f=cosf(.5f*PI*b-.2f);
    for(int i=0;i<5;i++){
        float v=float(i)/4;
        push(); move(s*(1.12f+.26f*sinf(PI*v)),.96f-1.81f*v,-.45f);
        rx(.58f-1.19f*v+.055f*f);
        ry(-s*(.77f+.11f*sinf(PI*v)+.088f*snare+.055f*p.spirit));
        float l=2.60f+.17f*sinf(PI*i*.72f)+.18f*kick-.52f*v;
        scale(.98f,1.39f,1);
        cone(V(),V(0,0,-l),.413f,.017f,gold);
        cone(V(.126f*s,.022f,0),V(.062f*s,0,-l+.145f),.328f,.016f,(i&1)?cherry:flame);
        cone(V(.453f*s,.04f,-.108f),V(.124f*s,.01f,-l*.82f),.056f,.018f,electrum);
        pop();
    }
}

inline void crown(){
    // Raised central keel and a clockwork ruby set in the forehead.
    for(int i=0;i<4;i++){
        push(); move(0,1.30f-.15f*i,.48f-.54f*i); rx(.08f-.055f*i);
        scale(.565f,1,1);
        V top(0,1.14f+.19f*i,-1.28f-.12f*i);
        cone(V(),top,.65f,.019f,gold);
        cone(V(0,.09f,.042f),top+V(0,.032f,.061f),.607f,.015f,flame);
        pop();
    }
    push(); move(0,1.28f,1.28f); rx(-.55f); rz(.25f*PI);
    box(V(),V(.69f,.69f,.176f),copper,.074f);
    box(V(0,0,.085f),V(.585f,.585f,.139f),electrum,.052f);
    box(V(0,0,.156f),V(.477f,.477f,.112f),merlot,.037f);
    box(V(0,0,.205f),V(.353f,.353f,.137f),M(0xff253a,.33f,.21f,.57f+.64f*kick),.061f);
    box(V(0,0,.278f),V(.147f,.147f,.04f),light,.017f);
    pop();
}

inline void whisker(const Pose& p,int side){
    float s=side;
    float wave=.23f*sinf(PI*.5f*b+.86f*s)+.072f*kick;
    V a(1.11f*s,.061f,2.557f), c(1.82f*s,-.23f,2.72f);
    V d(2.31f*s,-.89f+wave,2.041f), e(3.29f*s,-.59f+wave,1.55f);
    V f(4.13f*s,-.34f+wave,1.13f), g(3.65f*s,1.36f+wave,-.48f);
    V h((4.61f+.34f*wave)*s,.85f+wave+.19f*p.spirit,-1.66f-.31f*sinf(.31f*PI*b));
    ball(a,.224f,copper); ball(a+V(.096f*s,.03f,.097f),.151f,electrum);
    curl(a,c,d,e,.125f,.086f,gold,10);
    ball(e,.093f,gold); curl(e,f,g,h,.084f,.017f,electrum,12);
    V low(0,-.106f,.051f);
    curl(a+low,c+low,d+low,e+low,.055f,.028f,cherry,8);
    curl(e+low,f+low,g+low,h,.031f,.006f,flame,10);
    ball(h,.098f,amber);
    ring(a+V(.091f*s,.091f,.13f),.073f,.023f,copper);
    ball(a+V(.095f*s,.095f,.148f),.068f,ice);
}

inline void nose(int side){
    float s=side;
    // Upturned twin intake trumpets double as nostrils.
    push(); move(.467f*s,.331f,2.824f); ry(.255f*s); rx(-.46f); rz(-s*.15f);
    scale(1,.79f,1);
    ball(V(0,0,-.11f),V(.50f,.61f,.35f),pine);
    rod(V(),V(0,0,.251f),.337f,copper);
    ring(V(0,0,.249f),.31f,.101f,gold);
    rod(V(0,0,.226f),V(0,0,.255f),.242f,black);
    ring(V(0,0,.257f),.174f,.011f,cherry);
    pop();
    for(int i=0;i<3;i++) ball(V((.78f+.132f*i)*s,.224f-.044f*i,2.906f-.126f*i),.056f,gold);
}

inline void jaws(const Pose& p){
    ball(V(0,-.295f,1.67f),V(1.408f,.281f,1.494f),merlot);
    ball(V(0,-.169f,1.682f),V(1.461f,.293f,1.53f),gold);
    ball(V(0,.035f,1.665f),V(1.444f,.434f,1.514f),jade);
    ball(V(0,.212f,2.226f),V(1.135f,.412f,.88f),mint);
    for(int s:{-1,1}){
        for(int i=0;i<7;i++){
            float a=(i+.5f)*.228f;
            V tooth(1.221f*s*sinf(a),-.342f,1.626f+1.226f*cosf(a));
            if(i==4){
                // Curved ivory fangs with gilded ferrules.
                cone(tooth,tooth+V(0,-.18f,0),.218f,.203f,gold);
                curl(tooth+V(0,-.154f,0),tooth+V(.083f*s,-.514f,.116f),
                    tooth+V(-.036f*s,-.88f,.044f),tooth+V(-.095f*s,-.995f,-.181f),.198f,.012f,enamel,8);
            } else {
                float h=.334f+.102f*(i%2);
                cone(tooth,tooth+V(.016f*s,-h,-.043f),.144f,.028f,enamel);
            }
        }
        nose(s);
        whisker(p,s);
    }
    // Hinge is located in the shaded back of the mouth.
    push(); move(0,-.615f,.034f); rx(.13f+.585f*p.gape);
    ball(V(0,-.174f,1.146f),V(1.204f,.414f,1.529f),pine);
    ball(V(0,-.302f,1.447f),V(1.002f,.344f,1.227f),jade);
    ball(V(0,-.047f,1.271f),V(1.251f,.267f,1.502f),gold);
    ball(V(0,.039f,1.273f),V(1.179f,.226f,1.418f),merlot);
    for(int s:{-1,1}){
        for(int i=0;i<7;i++){
            float a=(i+.5f)*.23f;
            V tooth(.991f*s*sinf(a),.093f,1.26f+1.19f*cosf(a));
            cone(tooth,tooth+V(.011f*s,.233f+.068f*(i%2),.021f),.113f,.016f,enamel);
        }
        for(int i=0;i<4;i++){
            float a=(i+.5f)*.34f;
            ball(V(1.188f*s*sinf(a),-.303f,1.25f+1.33f*cosf(a)),.073f,electrum);
        }
        curl(V(.277f*s,-.456f,2.054f),V(.42f*s,-.67f,2.206f),V(.45f*s,-1.18f,1.568f),
             V(.337f*s,-1.124f,1.37f),.191f,.014f,flame,7);
    }
    curl(V(0,-.41f,2.252f),V(0,-.94f,2.314f),V(0,-1.25f,1.825f),
         V(0,-1.474f,1.377f),.217f,.022f,cherry,8);
    ball(V(0,-.381f,2.515f),.155f,gold);
    // A flicking, forked tongue. The jaw carries it down on stronger syllables.
    ball(V(0,.215f,1.362f),V(.574f,.173f,.89f),vermilion);
    float reach=smooth(.23f,.71f,p.gape)*p.lick;
    float flick=sinf(TAU*b*1.41f);
    V tip(.176f*reach*sinf(PI*b),.328f+reach*(.32f+.128f*flick),2.071f+1.22f*reach);
    push(); scale(1,.63f,1);
    tip.y/=.63f;
    curl(V(0,.336f,1.521f),V(0,.561f,2.02f),tip+V(0,.052f,-.42f),tip,.278f,.124f,vermilion,7);
    for(int s:{-1,1}){
        V d(.214f*s,.17f*flick,.145f+.43f*reach);
        curl(tip,tip+V(.044f*s,0,.09f),tip+d*.67f,tip+d,.112f,.013f,vermilion,5);
    }
    pop();
    pop();
}

inline void head(const Pose& p){
    push(); move(p.pos); orient(p.dir); rz(p.roll);
    ball(V(0,.287f,-.224f),V(1.854f,1.47f,1.61f),pine);
    ball(V(0,.525f,.176f),V(1.736f,1.295f,1.565f),jade);
    ball(V(0,.433f,1.04f),V(1.115f,.971f,1.279f),jade);
    ball(V(0,-.559f,.709f),V(1.127f,.63f,.846f),merlot);
    for(int s:{-1,1}){
        gill(p,s);
        horns(p,s);
        // Gold cheek ridges sweep into the hinge covers.
        ball(V(1.249f*s,-.01f,.674f),V(.695f,.66f,.819f),jade);
        curl(V(.978f*s,.106f,1.913f),V(1.40f*s,-.012f,1.60f),
            V(1.84f*s,-.251f,1.026f),V(1.92f*s,.21f,.389f),.141f,.052f,mint,8);
        curl(V(1.03f*s,-.124f,1.895f),V(1.464f*s,-.328f,1.457f),
            V(1.79f*s,-.386f,1.01f),V(1.941f*s,-.102f,.388f),.101f,.035f,gold,8);
        eye(p,s);
    }
    crown();
    jaws(p);
    pop();
}
} // namespace Basi

inline StageKit::V basilisk(int mode,float u){
    u=StageKit::sat(u);
    Basi::Pose pose=Basi::gesture(mode,u);
    Basi::body(pose,mode,u);
    Basi::head(pose);
    return pose.pos;
}
