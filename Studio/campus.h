// A miniature collegiate Gothic stage set inspired by Soldiers' Tower,
// the cloisters at Hart House, and the U of T's blue-and-white pennants.
#pragma once
namespace Campus {
static const M limestone(0xb3a497,.18f,.42f), ashlar(0x817a80,.21f,.45f),
    granite(0x535162,.29f,.39f), shadow(0x16162b,.25f,.29f),
    pale(0xecd3ac,.24f,.32f), slate(0x1a2843,.51f,.29f),
    bronze(0xa95825,.72f,.24f), gold(0xffbe52,.69f,.215f),
    brass(0xb28548,.61f,.28f), copper(0x20636b,.61f,.31f),
    varsity(0x083370,.41f,.34f), red(0xdb1739,.45f,.22f),
    warm(0xffac54,.16f,.30f,1.45f), cold(0x4ecbef,.16f,.28f,1.08f),
    ivory(0xffde9a,.18f,.295f,1.3f), snow(0xfff1df,.22f,.28f,.64f);

V clockFace(){return V(0,9.08f,2.29f);}

static void strut(V a,V c,float thickness,float depth,M col,float bevel=0){
    push();move((a+c)*.5f);rz(atan2f(c.y-a.y,c.x-a.x));
    box(V(),V(len(c-a)+.009f,thickness,depth),col,bevel);
    pop();
}
static void gem(V p,float d,float z,M c){
    push();move(p);rz(.25f*PI);box(V(),V(d,d,z),c,d*.073f);pop();
}
static void wheel(float radius,int teeth,float phase){
    push();rz(phase);
    ring(V(),.85f*radius,.106f*radius,bronze);
    ring(V(0,0,.019f),.645f*radius,.038f*radius,brass);
    for(int j=0;j<teeth;j++){
        rz(TAU/teeth);
        box(V(0,.981f*radius,0),V(radius*2.68f/teeth,.17f*radius,.051f),brass);
        if(j%3==0)box(V(0,.43f*radius,0),V(radius*.131f,.78f*radius,.037f),bronze);
    }
    ball(V(),V(.122f,.122f,.056f)*radius,gold);
    pop();
}
static void clockwork(){
    push();move(clockFace());
    float dt=t-150.91f;
    float run=sat((t-148.95f)/1.96f);
    float age=min(2.f,max(0.f,dt));
    float strike=dt>0?expf(-age*6.1f):0;
    float spring=sinf(35.f*age)*strike;
    bool ringing=dt>=0&&dt<7;
    M face(0x071b38,.34f,.32f), numerals(0xffcd78,.47f,.23f,.37f+.90f*strike);
    M edge(ringing?0xff4820:0xffb651,.24f,.24f,1.25f+3.9f*strike);
    // Deep gilt bezel, enamel dial, milled gold minute marks.
    rod(V(0,0,-.33f),V(0,0,-.11f),1.732f,bronze);
    ring(V(0,0,-.106f),1.675f,.086f,gold);
    ring(V(0,0,-.078f),1.598f,.035f,edge);
    rod(V(0,0,-.12f),V(0,0,-.026f),1.58f,face);
    ring(V(),1.518f,.021f,brass);
    ring(V(),1.075f,.026f,gold);
    ring(V(),1.012f,.012f,numerals);
    const char* roman[]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
    for(int i=0;i<60;i++){
        push();rz(-TAU*i/60);
        if(i%5==0){
            int n=(i/5); float w=n==0?.34f:n==1?.083f:n==2?.15f:n==3?.224f:n==5?.20f:n==8?.436f:.315f;
            label(roman[n],V(0,1.264f,.011f),w,.24f,numerals,1);
            gem(V(0,1.454f,.006f),.073f,.039f,edge);
        }else{
            box(V(0,1.467f,-.01f),V(.018f,.051f,.04f),gold);
        }
        pop();
    }
    float v=run*run;
    float train=mix(b,311.125f,run)+spring*.1f;
    for(int s:{-1,1}){
        push();move(.448f*s,.07f,0);wheel(.424f,18,s*TAU*(.07f*train+v*1.37f));pop();
    }
    push();move(0,.575f,.014f);wheel(.248f,12,-TAU*(.104f*train+v*2.06f));pop();
    // Gold and red spade hands accelerate to twelve, then rebound on contact.
    float drift=.014f*(1-run)*sinf(t*.87f);
    float minute=TAU*(.17f+4.83f*v+drift)+.145f*spring;
    float hour=TAU*(-.157f+2.157f*v+drift*.13f)-.092f*spring;
    for(int i=0;i<2;i++){
        push();move(0,0,i?.165f:.098f);rz(i?-minute:-hour);
        float L=i?1.244f:.83f, w=i?.071f:.121f;
        box(V(0,L*.40f,0),V(w,L*1.078f,.048f),i?gold:bronze,.013f);
        box(V(0,L*.46f,.028f),V(w*.49f,L*.92f,.023f),i?ivory:edge);
        gem(V(0,L*.877f,0),.159f,.061f,i?gold:bronze);
        gem(V(0,L*.877f,.031f),.092f,.019f,i?ivory:red);
        cone(V(0,L*.96f,0),V(0,L*1.131f,0),w*.79f,.004f,i?ivory:edge);
        ball(V(0,-.17f,.003f),V(.066f,.091f,.035f),gold);
        pop();
    }
    rod(V(0,0,.00f),V(0,0,.24f),.131f,gold);
    ball(V(0,0,.226f),V(.081f,.081f,.046f),edge);
    // The clock has its own little mechanical departure board.
    bool verse=t>144&&t<160;
    float flip=smooth(-.095f,.082f,dt);
    push();move(0,-.561f,.018f);scale(1,verse?max(.076f,fabsf(cosf(flip*PI))):1,1);
    box(V(),V(1.257f,.322f,.055f),gold,.026f);
    box(V(0,0,.034f),V(1.201f,.274f,.02f),verse&&flip>.5f?red:shadow,.01f);
    string txt=verse?(flip>.5f?"TIME'S UP":"RYERSON"):"U of T";
    label(txt,V(0,0,.05f),verse?1.048f:.836f,.176f,ivory,verse?0:1);
    pop();
    if(dt>0&&dt<.74f){
        for(int j=0;j<35;j++){
            float a=TAU*j/35.f+.117f*rand1(j+22);
            V v0(cosf(a),sinf(a),.21f+rand1(j+89)*.28f);
            float speed=2.01f+rand1(j+123)*3.91f;
            float q=dt/.74f, z=1-q;
            V pt=v0*(1.49f+speed*dt)-V(0,4.8f*dt*dt,0);
            push();move(pt);rz(j+dt*8);
            float r=z*.16f*(.24f+.76f*rand1(j+10));
            for(int k=0;k<4;k++){
                rz(PI*.5f);
                cone(V(),V(0,(k%2?1.2f:.8f)*r,0),.271f*r,.006f*r,j%3?ivory:edge);
            }
            pop();
        }
    }
    pop();
}

static V arc(float half,float rise,float fraction,int side){
    return V(side*half*(1-fraction*fraction),rise*fraction,0);
}
static void archRib(V origin,float half,float rise,float thickness,float depth,int n,M col){
    for(int s:{-1,1})for(int i=0;i<n;i++){
        V a=arc(half,rise,float(i)/n,s), c=arc(half,rise,float(i+1)/n,s);
        strut(a+origin,c+origin,thickness,depth,col);
    }
}
static void portal(float width,float depth,float half,float y,float rise,bool large){
    int n=large?17:9;
    float rib=large?.174f:.153f, r=width*.5f;
    float crown=y+rise;
    for(int s:{-1,1}){
        box(V(s*(r+half)*.5f,y*.5f,0),V(r-half,y,depth),ashlar);
        for(int i=0;i<n;i++){
            V a=arc(half,rise,(i+.54f)/n,s);
            float h=rise/n, w=r-fabsf(a.x);
            box(V(s*(r-.5f*w),y+(i+.5f)*h,0),V(w,h+.004f,depth),ashlar);
        }
        float z=depth*.5f+.04f;
        box(V(s*half,.5f*y,z),V(rib,y,.153f),limestone,.017f);
        box(V(s*half,.15f,z),V(rib*1.53f,.30f,.235f),granite,.026f);
        box(V(s*half,y,z),V(rib*1.56f,.16f,.224f),pale,.021f);
        float xp=s*(large?1.359f:1.041f);
        gem(V(xp,crown-.18f,z),large?.324f:.221f,.088f,granite);
        gem(V(xp,crown-.18f,z+.036f),large?.227f:.126f,.053f,brass);
        gem(V(xp,crown-.18f,z+.061f),large?.109f:.063f,.025f,pale);
        if(large)for(int k=0;k<3;k++){
            float z0=depth*.5f+.065f-k*.57f;
            box(V(s*(half-.096f),.51f*y,z0),V(.088f,1.02f*y,.103f),granite,.012f);
        }
    }
    archRib(V(0,y,0),half,rise,rib,depth+.075f,n,limestone);
    archRib(V(0,y,depth*.5f+.108f),half,rise,rib*.48f,.104f,n,pale);
    if(large){
        archRib(V(0,y+.096f,depth*.5f+.076f),half+.081f,rise,rib*.66f,.098f,n,limestone);
        for(int k=0;k<3;k++)archRib(V(0,y,depth*.5f+.073f-k*.57f),half-.098f,rise-.108f,.071f,.095f,n,granite);
    }
    gem(V(0,crown,depth*.5f+.135f),large?.284f:.208f,.115f,gold);
}
static void stainedGlass(){
    push();move(0,3.72f,2.08f);
    M glass[] = {M(0x0e4676,.27f,.25f,.33f),M(0x89357d,.26f,.21f,.68f),
                 M(0x166888,.18f,.23f,.86f),M(0xce6022,.18f,.21f,1.1f)};
    box(V(0,.92f,.014f),V(2.09f,1.84f,.13f),shadow);
    for(int i=0;i<14;i++){
        V a=arc(1.045f,1.341f,(i+.45f)/14.f,1);
        box(V(0,1.84f+a.y,.01f),V(2*a.x,.104f,.139f),shadow);
    }
    for(int s:{-1,1}){
        box(V(s*1.064f,.94f,.111f),V(.118f,1.97f,.184f),limestone,.024f);
        for(int i=0;i<2;i++){
            float x=(i+.5f)*.482f*s;
            int h=i?7:9;
            for(int j=0;j<h;j++){
                int c=(32+j*7+i*5)%4;
                box(V(x,.184f+j*.294f,.091f),V(.42f,.25f,.035f),glass[c]);
                gem(V(x,.186f+j*.294f,.116f),.134f,.022f,(j+i)%3?cold:warm);
            }
            archRib(V(x,.29f*h,.133f),.223f,.34f,.039f,.044f,5,brass);
            box(V(x-.233f*s,h*.145f,.139f),V(.041f,.29f*h,.056f),brass);
        }
    }
    archRib(V(0,1.842f,.129f),1.057f,1.36f,.114f,.189f,13,limestone);
    archRib(V(0,1.815f,.149f),.953f,1.268f,.046f,.118f,13,pale);
    box(V(0,-.042f,.072f),V(2.412f,.133f,.298f),limestone,.041f);
    push();move(0,2.37f,.156f);
    rod(V(0,0,-.04f),V(),.468f,shadow);
    ring(V(),.466f,.046f,pale);
    for(int j=0;j<8;j++){
        rz(TAU/8);
        ball(V(0,.29f,.034f),V(.071f,.131f,.024f),j%2?ivory:cold);
    }
    ring(V(0,0,.019f),.146f,.021f,gold);
    ball(V(0,0,.031f),V(.105f,.105f,.043f),warm);pop();pop();
}

static void finial(float size){
    push();scale(size);
    box(V(0,.186f,0),V(.502f,.372f,.502f),limestone,.026f);
    box(V(0,.384f,0),V(.596f,.098f,.596f),pale,.014f);
    cone(V(0,.427f,0),V(0,1.56f,0),.292f,.034f,limestone);
    for(int s:{-1,1})for(int k:{-1,1}){
        V q(.208f*s,.409f,.208f*k);
        cone(q,q+V(0,.449f,0),.112f,.014f,pale);
        ball(q+V(0,.453f,0),.044f,gold);
    }
    for(int j=0;j<4;j++){
        float h=.62f+.203f*j, r=.226f-.048f*j;
        box(V(0,h,0),V(2.23f*r,.046f,2.23f*r),pale,.011f);
    }
    ball(V(0,1.56f,0),.088f,warm);
    pop();
}

static void shield(V p,float size){
    push();move(p);scale(size);
    box(V(),V(.79f,1.54f,.073f),gold,.029f);
    box(V(0,0,.027f),V(.733f,1.478f,.06f),varsity,.017f);
    gem(V(0,-.754f,.004f),.548f,.066f,gold);
    gem(V(0,-.714f,.027f),.51f,.054f,varsity);
    for(int s:{-1,1})box(V(.322f*s,0,.057f),V(.018f,1.48f,.011f),brass);
    rod(V(-.51f,.778f,.006f),V(.51f,.778f,.006f),.047f,gold);
    for(int s:{-1,1})ball(V(.51f*s,.778f,.006f),.061f,gold);
    varsityT(V(0,.194,.071),.694);
    label("U of T",V(0,-.358,.072),.553,.147,snow,1);
    for(int i:{-1,1})box(V(0,-.358+i*.173,.071),V(.492,.017,.014),gold);
    gem(V(0,-.8f,.063f),.091f,.016f,gold);
    pop();
}

static void lantern(V p,float size){
    push();move(p);scale(size);
    box(V(0,0,-.067f),V(.193f,.292f,.246f),bronze,.02f);
    rod(V(0,-.162f,.155f),V(0,.163f,.155f),.113f,ivory);
    for(int s:{-1,1})rod(V(.102f*s,-.164f,.204f),V(.102f*s,.164f,.204f),.014f,gold);
    cone(V(0,.162f,.155f),V(0,.262f,.155f),.162f,.037f,bronze);
    cone(V(0,-.16f,.155f),V(0,-.242f,.155f),.131f,.062f,bronze);
    ball(V(0,.276f,.155f),.046f,gold);
    pop();
}

static void lancet(V p,float w,float h,bool bells,int seed){
    push();move(p);scale(w,h,w);
    box(V(0,.379f,0),V(1,.758f,.144f),shadow);
    M glass=(seed%3==0?cold:warm);
    for(int s:{-1,1}){
        box(V(s*.502f,.39f,.041f),V(.082f,.846f,.152f),limestone);
        box(V(s*.209f,.394f,.074f),V(.336f,.681f,.03f),glass);
        strut(V(.50f*s,.79f,.011f),V(0,1,.011f),.106f,.159f,pale);
        strut(V(.41f*s,.765f,.044f),V(0,.916f,.044f),.076f,.144f,bronze);
    }
    box(V(0,.786f,.017f),V(.696f,.129f,.146f),shadow);
    gem(V(0,.847f,.106f),.106f,.041f,cold);
    for(int i=0;i<(bells?6:2);i++){
        float y=bells?.12f+.114f*i:.24f+.267f*i;
        box(V(0,y,.116f),V(.866f,bells?.083f:.029f,.102f),bells?slate:granite);
    }
    box(V(0,.015f,.012f),V(1.14f,.071f,.19f),pale);
    pop();
}

static void tower(){
    portal(4.52f,4.16f,1.354f,1.63f,1.704f,true);
    box(V(0,8.406f,0),V(4.52f,10.144f,4.16f),ashlar);
    for(float y:{3.48f,7.131f,10.994f,13.358f}){
        box(V(0,y-.11f,0),V(4.70f,.113f,4.374f),granite,.026f);
        box(V(0,y,0),V(4.857f,.147f,4.57f),limestone,.029f);
        box(V(0,y+.078f,0),V(4.74f,.028f,4.451f),pale);
    }
    for(int side:{-1,1})for(int turn:{-1,1}){
        push();move(side*2.06f,0,turn*1.926f);
        float levels[]={0,3.58f,7.24f,11.08f,13.68f};
        for(int j=0;j<4;j++){
            float h=levels[j+1]-levels[j], d=.792f-.106f*j;
            float a=levels[j],c=levels[j+1];
            box(V(0,a+h*.5f,0),V(d,h,d),limestone,.042f);
            if(turn==1)box(V(0,a+h*.5f,.501f*d),V(.51f*d,h-.18f,.057f),ashlar);
            box(V(.5f*d*side,a+h*.5f,0),V(.07f,h-.18f,.46f*d),ashlar);
            box(V(0,c-.162f,0),V(1.098f*d,.136f,1.098f*d),granite,.021f);
            box(V(0,c-.064f,0),V(1.223f*d,.121f,1.223f*d),pale,.026f);
        }
        if(turn==1){
            shield(V(0,5.63f,.405f),1.36f);
            lantern(V(0,1.91f,.43f),1.23f);
            for(int i=0;i<9;i++)gem(V(0,7.57f+.36f*i,.308f),.113f,.048f,i%2?gold:pale);
        }
        move(0,13.68f,0);finial(1.05f);pop();
    }
    for(int side=0;side<4;side++){
        push();ry(.5f*PI*side);
        float z=side%2?2.261f:2.081f;
        for(int j=0;j<3;j++)lancet(V((j-1)*.983f,11.274f,z+.035f),.769f,1.91f,true,j);
        if(side>0){
            for(int j=0;j<3;j++){
                lancet(V((j-1)*.968f,7.741f,z+.049f),.717f,2.696f,false,j+1);
                lancet(V((j-1)*.968f,3.904f,z+.049f),.717f,2.696f,false,j);
            }
            for(int j=0;j<2;j++)lancet(V((j-.5f)*1.48f,.469f,z+.034f),.86f,2.471f,false,j);
        }
        for(int j=0;j<5;j++){
            float x=(j-2)*.737f;
            box(V(x,13.602f,z-.116f),V(.494f,.36f,.395f),limestone,.022f);
            box(V(x,13.794f,z-.116f),V(.542f,.072f,.409f),pale,.017f);
            gem(V(x,13.571f,z+.102f),.121f,.040f,granite);
        }
        pop();
    }
    box(V(0,13.495f,0),V(4.026f,.067f,3.74f),slate);
    for(int h:{-1,1})for(int k:{-1,1}){
        push();move(h*1.38f,9.08f+1.475f*k,2.119f);
        gem(V(),.312f,.069f,granite);
        gem(V(0,0,.038f),.239f,.068f,brass);
        gem(V(0,0,.064f),.163f,.051f,shadow);
        gem(V(0,0,.093f),.098f,.032f,warm);
        pop();
    }
    stainedGlass();clockwork();
}

static void hall(){
    // A pitched copper roof behind each run of the open arcade.
    box(V(0,2.842f,-2.178f),V(14.92f,5.684f,3.23f),granite);
    for(int s:{-1,1}){
        for(int j=0;j<9;j++){
            float u=(j+.5f)/9;
            box(V(7.456f*s,5.658f+1.782f*u,-2.178f),V(.134f,.206f,3.31f*(1-u)),granite);
        }
        push();move(0,6.516f,-2.178f+.884f*s);rx(.812f*s);
        box(V(),V(15.32f,.14f,2.614f),slate,.042f);
        for(int i=0;i<=20;i++)box(V((i-10)*.738f,.074f,0),V(.039f,.036f,2.568f),copper);
        for(int i=0;i<4;i++)box(V(0,.069f,(i-1.5f)*.60f),V(15.32f,.032f,.027f),granite);
        pop();
    }
    rod(V(-7.70f,7.456f,-2.178f),V(7.70f,7.456f,-2.178f),.082f,brass);
    box(V(0,5.604f,-.51f),V(15.12f,.138f,.254f),pale,.026f);
    box(V(0,3.411f,-.5f),V(15.07f,.226f,.323f),limestone,.034f);
    for(int i=0;i<5;i++){
        float x=3.f*(i-2);
        for(int j=0;j<3;j++){
            lancet(V(x+.789f*(j-1),3.64f,-.514f),.601f,1.763f,false,i*3+j);
            box(V(x+.79f*(j-1),1.563f,-.514f),V(.503f,1.804f,.117f),i%3?warm:cold);
            for(int s:{-1,1})box(V(x+.79f*(j-1),1.563f+.412f*s,-.445f),V(.548f,.077f,.054f),granite);
        }
        if(i<4){
            box(V(x+1.51f,2.782f,-.476f),V(.316f,5.564f,.535f),ashlar,.029f);
            push();move(x+1.5f,6.45f,-2.48f);
            box(V(0,.746f,0),V(.529f,1.492f,.431f),ashlar,.024f);
            box(V(0,1.54f,0),V(.638f,.117f,.568f),limestone,.029f);
            for(int s:{-1,1})rod(V(.159f*s,1.60f,0),V(.159f*s,1.766f,0),.102f,bronze);
            pop();
        }
    }
}
static void arcade(int s){
    push();move(s*9.704f,0,0);hall();pop();
    box(V(8.224f*s,3.041f,.115f),V(11.97f,.293f,1.671f),granite,.017f);
    for(int i=0;i<4;i++){
        push();move(s*(3.738f+3.f*i),0,1.363f);
        portal(3.003f,1.062f,1.188f,1.47f,1.329f,false);
        box(V(0,3.004f,0),V(3.005f,.412f,1.067f),ashlar);
        box(V(0,3.235f,0),V(3.021f,.126f,1.267f),limestone,.021f);
        for(int j=0;j<3;j++){
            float x=(j-1)*.839f;
            box(V(x,3.392f,.36f),V(.542f,.226f,.356f),limestone,.018f);
            box(V(x,3.521f,.36f),V(.571f,.066f,.394f),pale,.016f);
        }
        if(i<3){
            move(1.5f*s,0,.521f);
            box(V(0,1.692f,0),V(.424f,3.384f,.488f),limestone,.022f);
            box(V(0,.309f,0),V(.653f,.618f,.661f),granite,.03f);
            box(V(0,3.38f,0),V(.595f,.142f,.669f),pale,.021f);
            lantern(V(0,1.781f,.29f),1.12f);
            move(0,3.448f,0);finial(.551f);
        }
        pop();
    }
    push();move(15.76f*s,0,1.006f);
    box(V(0,2.994f,0),V(3.137f,5.988f,2.606f),ashlar,.054f);
    for(float y:{.31f,3.491f,5.825f})box(V(0,y,0),V(3.328f,.231f,2.815f),limestone,.023f);
    for(int z:{-1,1})for(int x:{-1,1}){
        push();move(1.459f*x,0,1.209f*z);
        box(V(0,3.048f,0),V(.417f,6.096f,.417f),limestone,.024f);
        move(0,6.087f,0);finial(.81f);pop();
    }
    for(int j=0;j<3;j++){
        lancet(V(.793f*(j-1),3.845f,1.347f),.568f,1.641f,false,j);
        box(V(.85f*(j-1),6.13f,1.109f),V(.513f,.326f,.373f),pale,.019f);
    }
    shield(V(0,2.02f,1.369f),1.46f);
    pop();
}
} // namespace Campus
void campus(){
    Campus::tower();
    Campus::arcade(1);Campus::arcade(-1);
}
