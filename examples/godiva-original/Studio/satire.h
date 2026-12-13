#pragma once
// The Panic Report.  Clockwork caricatures and miniature practical gags.
namespace Satire {
const M brass(0xffbf4e,.82,.23), gilt(0xffdd87,.74,.21), chrome(0xdce5e6,.9,.17),
        graphite(0x1d2434,.56,.32), bakelite(0x12192a,.28,.23), ink(0x090d1c,.08,.28),
        china(0xffecd1,.17,.29), paper(0xfff5dc,.03,.46), leather(0x54303b,.13,.52),
        spruce(0x137a80,.33,.28), blue(0x235287,.32,.25), wine(0x761633,.27,.38),
        tomato(0xf93438,.29,.21), safety(0xffa827,.29,.27), orchid(0xab66ce,.25,.31),
        money(0x45d097,.32,.28), mint(0xb6ffe1,.04,.28,.5), amber(0xffad36,.06,.24,2),
        red(0xff1b19,.04,.30,2.6), aqua(0x42eaff,.04,.26,2), pearl(0xfff6de,.05,.29,1.1),
        tear(0x36d8ff,.22,.13,.73), glass(0x193150,.31,.19), gum(0xf33569,.04,.32,.3);
enum Role {News,Weather,Nan,Boss,Builder,Electrician,Painter,Geek,Fatalist,Pastor,Investor};
float wave(float r=1,float o=0){ return sinf(TAU*b*r+o); }
float frac(float x){ return x-floorf(x); }
float rnd(int i){ return frac(sinf(i*43.5171f+1.35f)*3723.249f); }
float sc(float u){ return u*u*(3-2*u); }
float hop(float u){ return sinf(PI*sat(u)); }
float spring(float x){ return x<0?0:1-expf(-4.5f*x)*cosf(8*x); }
struct Local {
    Local(V p=V(),float roll=0,float yaw=0,float pitch=0,float size=1){
        push(); move(p); if(roll)rz(roll); if(yaw)ry(yaw); if(pitch)rx(pitch); if(size!=1)scale(size);
    }
    ~Local(){pop();}
};
void disc(V p,float r,float depth,M m){
    rod(p-V(0,0,depth*.5),p+V(0,0,depth*.5),r,m);
}
void bar(V p,V size,float r,M m,float bevel=.015){
    Local l(p,r); box(V(),size,m,bevel);
}
void screw(V p,float size=.028){
    disc(p,size,.024,chrome);
    bar(p+V(0,0,.013),V(1.6*size,.009,.005),.52,graphite,0);
}
void star(V p,float size){
    Local l(p,.72f+t);
    ball(V(),V(size,size*.12,size*.12),pearl);
    ball(V(),V(size*.12,size,size*.12),pearl);
}
void panel(V p,float w,float h,M m,const std::string &title,M text,float textW=0,float textH=0,int font=0){
    Local l(p);
    box(V(0,0,-.09),V(w+.1,h+.1,.15),brass,.05);
    box(V(0,0,-.045),V(w,h,.09),m,.04);
    if(!title.empty())label(title,V(0,0,.014),textW?textW:w*.86,textH?textH:h*.68,text,font);
}
void coin(V p,float r,float a){
    Local l(p,.35*sinf(a),a);
    disc(V(),r,.04,brass);
    for(int s:{-1,1}){
        Local f(V(),0,s<0?PI:0);
        ring(V(0,0,.022),r*.83,.009,gilt);
        label("$",V(0,0,.025),r*.74,r*1.32,gilt);
    }
}
void note(V p,float r,float y,float pitch,float size=1){
    Local l(p,r,y,pitch,size);
    box(V(),V(.71,.345,.024),money,.01);
    for(int s:{-1,1}){
        Local f(V(),0,s<0?PI:0);
        box(V(0,0,.013),V(.656,.298,.006),mint);
        box(V(0,0,.018),V(.62,.26,.006),spruce);
        for(int j:{-1,1})disc(V(j*.24,0,.025),.049,.008,money);
        disc(V(0,0,.025),.118,.01,money);
        label("$",V(0,0,.033),.103,.179,paper);
    }
}
// Head hinge mounted above separate suit so the screen can double take.
struct Face {
    Role role;
    V p;
    float roll,yaw,pitch,shock,lookX,lookY,talk,greed,size;
    Face(Role name,V xyz,float rz=0,float ry=0,float rx=0,float alarm=0,float gaze=0,float gazeY=0,float speech=1,float dollars=0,float scale=1)
    : role(name),p(xyz),roll(rz),yaw(ry),pitch(rx),shock(alarm),lookX(gaze),lookY(gazeY),talk(speech),greed(dollars),size(scale){}
    V at(V q)const{
        float c=cosf(pitch),s=sinf(pitch);
        q=V(q.x,q.y*c-q.z*s,q.z*c+q.y*s);
        c=cosf(yaw);s=sinf(yaw);
        q=V(q.x*c+q.z*s,q.y,q.z*c-q.x*s);
        c=cosf(roll);s=sinf(roll);
        return p+V(q.x*c-q.y*s,q.y*c+q.x*s,q.z)*size;
    }
};
M enamel(Role role){
    switch(role){
        case News: return blue;
        case Weather: return tomato;
        case Nan: return orchid;
        case Boss: return graphite;
        case Builder: return safety;
        case Electrician: return spruce;
        case Painter: return wine;
        case Geek: return M(0x574fc0);
        case Fatalist: return tomato;
        case Pastor: return M(0x42275b);
        default:return spruce;
    }
}
void cabinet(Role role){
    M paint=enamel(role);
    box(V(),V(2.36,1.74,1.26),paint,.23);
    box(V(0,0,.26),V(2.395,1.765,.16),brass,.078);
    box(V(0,0,.355),V(2.39,1.765,.076),paint,.036);
    box(V(0,0,.517),V(2.31,1.705,.327),brass,.15);
    box(V(0,0,.598),V(2.24,1.63,.25),ink,.122);
    box(V(0,.01,.664),V(2.142,1.53,.186),glass,.091);
    for(int i:{-1,1}){
        for(int j:{-1,1})screw(V(i*1.079,j*.738,.674),.026);
        Local ear(V(i*1.17,-.026,-.066),0,i*PI*.5);
        for(int j=-2;j<=2;j++)bar(V(j*.11,-.44,0),V(.044,.32,.04),0,bakelite);
        disc(V(0,.135,.02),.318,.09,graphite);
        disc(V(0,.135,.07),.267,.085,brass);
        disc(V(0,.135,.12),.205,.07,paint);
        bar(V(0,.135,.163),V(.076,.336,.035),-.5,chrome);
    }
    for(int i=-4;i<=4;i++)box(V(i*.152,0,-.633),V(.058,.77,.028),ink,.013);
}
void hat(Role role){
    switch(role){
    case News:
    case Weather:
        for(int i:{-1,1}){
            V p(.17*i,.82,-.06),q(.63*i,.82+(i<0?.71:.53)+.044*wave(.5f),-.025);
            ball(p,.14,bakelite);rod(p,q,.028,chrome);ball(q,.077,i<0?red:amber);
        }
        if(role==Weather){
            Local l(V(.91,.798,.345),-.43);
            for(int i:{-1,1})ball(V(i*.22,0,0),V(.26,.192,.125),tomato);
            ball(V(0,0,.072),.154,gilt);
        }
        break;
    case Nan:
        for(int i=-5;i<=5;i++){
            float a=i*.28f;
            V p(sinf(a)*1.15,.12f+cosf(a),.045f);
            ball(p,V(.316,.31,.51),M(0xd4c5e0,.24,.49));
            // Little silver perm curls
            disc(p+V(0,0,.478),.192,.045,chrome);
            ring(p+V(0,0,.522),.147,.055,china);
            ball(p+V(0,0,.516),.089,orchid);
        }
        for(int i:{-1,1}){
            rod(V(i*1.212,-.15,.32),V(i*1.25,-.64,.35),.024,brass);
            ball(V(i*1.25,-.65,.374),.126,gilt);
        }
        break;
    case Boss:
    case Investor:{
        Local h(V(.09,.807,.01),-.083);
        ball(V(),V(1.1,.103,.786),ink);
        cone(V(0,0,0),V(0,.77,0),.625,.72,graphite);
        rod(V(0,.724,0),V(0,.81,0),.745,bakelite);
        rod(V(0,.037,0),V(0,.22,0),.654,role==Boss?tomato:money);
        disc(V(0,.316,.68),.198,.061,brass);
        label("$",V(0,.316,.72),.184,.283,bakelite,1);
        break;}
    case Builder:
    case Electrician:{
        M helm=role==Builder?safety:china;
        ball(V(0,.711,.028),V(1.16,.649,.845),helm);
        ball(V(0,.782,.19),V(1.31,.116,1.068),helm);
        ball(V(0,1.047,.141),V(.158,.394,.832),helm);
        disc(V(0,1.042,.892),.208,.075,graphite);
        disc(V(0,1.042,.944),.156,.068,chrome);
        disc(V(0,1.042,.981),.124,.028,pearl);
        break;}
    case Painter:{
        Local h(V(-.07,.902,.08),.15);
        ball(V(),V(1.229,.312,.915),tomato);
        ball(V(-.22,.076,0),V(.945,.309,.822),tomato);
        tube(V(-.21,.34,0),V(-.275,.488,.067),.073,wine);
        break;}
    case Geek:
        for(int i:{-1,1}){
            bar(V(i*1.252,.535,0),V(.138,1.07,.34),i*.133,bakelite);
            Local h(V(i*1.254,.034,0),0,i*PI*.5);
            disc(V(),.53,.218,bakelite);
            disc(V(0,0,.172),.428,.191,orchid);
            ring(V(0,0,.283),.295,.034,aqua);
            label("+",V(0,0,.278),.262,.251,pearl);
        }
        box(V(0,1.005,0),V(2.56,.184,.35),graphite,.09);
        break;
    case Fatalist:{
        Local h(V(.02,.78,.034),.061);
        // tinfoil hat
        cone(V(0,0,0),V(.21,.945,.055),1.078,.077,chrome);
        cone(V(0,.076,0),V(.02,.21,0),1.21,1.086,chrome);
        ball(V(.21,.979,.04),.105,red);
        break;}
    case Pastor:
        for(int i:{-1,1}){
            bar(V(.12*i,1.076,0),V(.561,.439,.426),i*.785,graphite,.054);
            ball(V(.31*i,.858,0),.196,graphite);
        }
        bar(V(0,.907,.563),V(1.152,.137,.18),0,wine,.063);
        break;
    }
}
void expression(const Face& f){
    Role role=f.role;
    bool grams=role==Nan, glasses=grams||role==Geek||role==Pastor, tache=role==News||role==Boss||role==Painter||role==Investor;
    bool female=role==Nan||role==Weather;
    float s=f.shock;
    float blink=1-.937*hop(frac(.459*t+f.role*.17)/.054f);
    float jaw=sat(f.talk*(.20+.51f*voice+.23f*wave(3.25,role)+.14f*wave(2.51))+.27*s);
    for(int i:{-1,1}){
        Local e(V(i*.451,.142,.764));
        float bulge=(role==Fatalist?.14:0)+s*.145;
        float rr=(.279+bulge*.141)*(1+.057*wave(.87,role));
        {
            Local blinkG;
            scale(1,blink,1);
            ball(V(),V(.316,.291+.037*s,.083),ink);
            ball(V(0,.007,.052),V(rr,rr+.022,bulge+.092),paper);
            V p(.117*f.lookX-.037*i,.092*f.lookY+.004,bulge+.137);
            if(f.greed>.02f){
                disc(p,.204,.037,money);
                label("$",p+V(0,0,.025),.284,.405,mint);
            } else {
                float r=.151-.066*s;
                disc(p,r+.044,.035,role==Painter||female?spruce:blue);
                ball(p+V(0,0,.017),V(r,r,.035),ink);
                ball(p+V(-.39*r,.46*r,.05),r*.332,pearl);
                ball(p+V(.41*r,-.24*r,.05),r*.159,china);
            }
        }
        if(female)for(int k=0;k<3;k++)tube(V(i*(.18+k*.035),.206-.04*k,.102),V(i*(.266+k*.048),.331-.055*k,.118),.018,ink);
        if(glasses){
            M wire=grams?tomato:role==Pastor?chrome:graphite;
            ring(V(0,0,.244),.339,grams?.044:.058,wire);
            if(grams)tube(V(i*.094,.311,.24),V(i*.46,.332,.22),.05,wire);
            float m=(role==Geek?.036:.023);
            rod(V(i*.321,.149,.231),V(i*.71,.122,-.223),m,wire);
        }
        if(role==Investor&&i==1){
            ring(V(0,-.014,.239),.337,.038,gilt);
            for(int k=0;k<9;k++)ball(V(.318+.025*k,-.145-.092*k,.219-.031*k),.034,brass);
        }
        float tilt=i*(.27f-.737f*s+.146f*wave(.5,role));
        if(role==Boss||role==Painter||role==Investor)tilt+=.261*i;
        if(role==Fatalist)tilt+=.38;
        bar(V(.016*i,.389+.093*s+.032*wave(1,role+i*.56)+.053*jaw,.285),V(.627,female?.076:.118,.087),tilt,role==Nan?chrome:ink,.037);
        if(female)ball(V(i*.23,-.353,.012),V(.183,.092,.035),gum);
    }
    if(glasses)rod(V(-.129,.162,1.021),V(.129,.162,1.021),.036,grams?tomato:gilt);
    // Black enamel aperture with separate mechanical teeth and tongue
    {
        Local lip(V(0,-.39-(tache?.067:0)-.028*jaw,.785),.049*wave(.5,role));
        float w=.81-.264*s+.084*wave(.52,role);
        float h=.123+.308*jaw;
        box(V(),V(w+.063,h+.063,.057),female?gum:chrome,.027);
        box(V(0,0,.036),V(w,h,.04),ink,.019);
        if(jaw>.18)ball(V(0,-h*.27,.045),V(w*.306,h*.165,.025),gum);
        box(V(0,h*.5-.044,.062),V(w*.794,.07,.026),paper,.012);
        for(int k=-1;k<=1;k++)box(V(k*w*.198,h*.5-.054,.077),V(.012,.05,.008),graphite);
    }
    if(tache)for(int i:{-1,1}){
        Local side(V(.257*i,-.215+.044*jaw,1.012),i*(-.092+.181*wave(1,role)));
        M hair=role==Boss?china:ink;
        ball(V(),V(.316,.113,.116),hair);
        cone(V(i*.192,0,0),V(i*.48,.138,.026),.095,.012,hair);
    }
    ball(V(0,-.084,.942),V(.125,.088,.127),role==Fatalist?red:brass);
}
void face(const Face &f){
    Local head(f.p,f.roll,f.yaw,f.pitch,f.size);
    cabinet(f.role);hat(f.role);expression(f);
}
void jacket(float x,Role r,float size=1){
    Local l(V(x,1.97,0),0,0,0,size);
    M suit=enamel(r);
    if(r==News)suit=M(0x193762,.18,.45);
    if(r==Boss||r==Pastor)suit=bakelite;
    if(r==Builder||r==Electrician)suit=blue;
    box(V(0,-.68,0),V(1.826,1.86,1.106),suit,.28);
    rod(V(0,.136,0),V(0,.571,0),.32,graphite);
    for(int k=0;k<4;k++)rod(V(0,.179+.117*k,0),V(0,.254+.117*k,0),.366,gilt);
    box(V(0,-.306,.53),V(.866,1.024,.091),paper,.042);
    if(r==Pastor){
        box(V(0,-.182,.543),V(.876,.957,.092),bakelite,.043);
        box(V(0,.082,.615),V(.241,.159,.071),paper,.032);
    }else if(r==Painter){
        for(int k=0;k<4;k++)box(V(0,-.195*k,.595),V(.835,.092,.048),ink,.019);
    }else{
        bar(V(0,-.336,.636),V(.206,.847,.09),0,wine,.04);
        for(int i:{-1,1}){
            M silk=r==Boss||r==Nan?tomato:r==Investor?money:brass;
            cone(V(i*.044,.052,.679),V(i*.326,.052,.684),.063,.155,silk);
        }
        ball(V(0,.052,.684),.113,tomato);
    }
    for(int i:{-1,1}){
        M lapel=r==Builder||r==Electrician?safety:suit;
        bar(V(.427*i,-.332,.575),V(.343,1.354,.149),-.458*i,lapel,.058);
        bar(V(.294*i,-.302,.665),V(.044,1.224,.044),-.458*i,gilt);
        if(r==Nan)for(int k=0;k<7;k++)ball(V(i*(.066+.094*k),-.457+.016*k*k,.745),.076,china);
    }
    for(int k=0;k<3;k++)disc(V(0,-.653-.271*k,.654),.059,.044,brass);
}
void sleeve(Role r,V shoulder,V elbow,V hand){
    auto seg=[](V a,V z,float width,M m){
        V p=mix(a,z,.82f);
        cone(a,p,width*.903,width,m);
        rod(p,mix(a,z,.95f),width*1.02,brass);
        rod(mix(a,z,.95f),z,width*.88,graphite);
    };
    ball(shoulder,.286,enamel(r));seg(shoulder,elbow,.24,enamel(r));
    ball(elbow,.231,graphite);seg(elbow,hand,.197,enamel(r));
    ball(hand,.151,chrome);
}
void glove(V p,int side,bool open=false,float roll=0,float size=1){
    Local l(p,roll,0,0,size);
    box(V(),V(.5,.472,.373),china,.158);
    if(open){
        for(int k=0;k<4;k++){
            float x=(k-1.5f)*.128f;
            V q(x,.109,.026),e(x*1.64,.716-.128*abs(k-1.6),.065);
            tube(q,e,.067,china);
            rod(mix(q,e,.41),mix(q,e,.478),.071,brass);
        }
        tube(V(.144*side,-.045,.051),V(.459*side,.207,.082),.082,china);
    }else{
        for(int k=0;k<4;k++)box(V((k-1.5)*.131,.026,.145),V(.122,.355,.159),paper,.056);
        tube(V(.218*side,-.09,.155),V(.167*side,.157,.225),.097,china);
    }
}
// Fluted brass broadcast counter, with interchangeable inset boards.
void counter(M paint=wine,M top=bakelite,float width=7.78){
    box(V(0,.552,1.006),V(width,1.092,1.367),paint,.176);
    box(V(0,.13,.984),V(width+.04,.195,1.526),brass,.088);
    box(V(0,.951,.984),V(width+.04,.133,1.526),brass,.066);
    box(V(0,1.099,1.015),V(width+.177,.218,1.716),top,.095);
    box(V(0,1.152,1.023),V(width+.188,.044,1.731),gilt,.021);
    for(int i=-20;i<=20;i++)bar(V((width-.506)*i/40,.56,1.683),V(.039,.715,.06),0,brass);
}
void mic(V p,int side){
    Local a(p,0,-side*.33);
    rod(V(),V(0,.079,0),.213,bakelite);
    rod(V(0,.053,0),V(0,.528,0),.038,chrome);
    box(V(0,.617,0),V(.337,.486,.23),chrome,.114);
    for(int k=-2;k<=2;k++)box(V(0,.619+.059*k,.107),V(.263,.033,.028),ink,.012);
    bar(V(.009,.618,.132),V(.027,.336,.014),0,brass);
    disc(V(.004,.466,.127),.033,.026,red);
}
void beer(V p,int side,float froth){
    Local l(p);
    cone(V(0,-.688,0),V(0,-.033,0),.264,.278,M(0xee7b0a,.21,.19,.25));
    rod(V(0,-.736,0),V(0,-.643,0),.305,chrome);
    rod(V(0,-.147,0),V(0,-.066,0),.296,gilt);
    for(int i=-3;i<4;i++){
        V q(.26*sinf(.44*i),0,.26*cosf(.44*i));
        rod(q+V(0,-.662,0),q+V(0,-.178,0),.021,gilt);
    }
    ring(V(.286*side,-.372,0),.216,.063,chrome);
    for(int i=-3;i<=3;i++){
        float st=.937*i;
        V q(.21*sinf(st),-.031+.035*wave(1,i),.218*cosf(st));
        ball(q,V(.126,.093+froth*.093,.129),china);
        if((i&1)==0)ball(V(q.x,q.y-.112*abs(wave(.33,i)),q.z+.017),V(.065,.18*froth+.071,.107),paper);
    }
    ball(V(0,.029,.013),V(.286,.15,.266),paper);
    star(V(-.183,-.15,.237),.079+.044*kick);
}
void newsroom(float u){
    counter(blue);
    panel(V(-2.927,.56,1.841),1.258,.562,tomato,"LIVE",pearl);
    panel(V(.449,.56,1.853),5.259,.562,bakelite,
          u<.481?"THE PANIC REPORT":"DOOMSDAY   (AGAIN)",pearl,4.878,.39);
    disc(V(3.45,.56,1.766),.181,.131,gilt);
    disc(V(3.45,.56,1.852),.143,.073,wave(.5)>.0f?red:tomato);
    float grief=smooth(.175,.287,u);
    for(int i:{-1,1}){
        Role r=i<0?News:Weather;
        float x=1.925*i,turn=smooth(.076,.174,u)-smooth(.28,.34,u)+.8*hop((u-.554)/.203);
        float panic=grief*(.899+.099*wave(.5,i));
        jacket(x,r);
        Face f(r,V(x+.091*wave(.486,i),3.12+.068*wave(1,i)+.12*kick+.124*grief,.068),
               i*(.053+.137*wave(.37,i)+panic*.069*wave(2)),-i*(.038+.326*turn),.068*wave(1)+.096*panic,
               panic,-i*(turn+.246*wave(.5)),panic*(-.54+.23*wave(1)),i<0?1:.5+.5*panic);
        face(f);
        // The two anchors fill their steins with tears.
        V mug(x+.355*i,1.956+.154*grief+.065*wave(.5,i),1.458);
        beer(mug,i,grief);
        V hand=mug+V(i*.482,-.36,.055);
        sleeve(r,V(x+.82*i,1.96,0),V(x+1.397*i,1.572,.681),hand);
        glove(hand,-i,false,.049*i,.884);
        V gest(x-i*(1.08+.29*wave(.5,i)),1.631+.28*wave(.5,i)+.663*kick+.261*panic,1.087);
        sleeve(r,V(x-.824*i,1.938,0),V(x-1.371*i,1.504,.337),gest);
        glove(gest,i,panic>.12,i*(.253+.474*wave(.5,i)),.878);
        if(grief>.01f)for(int j:{-1,1}){
            V start=f.at(V(.611*j,-.065,1.025));
            for(int k=0;k<10;k++){
                float a=frac(k*.1f+t*2.179f+.17f*j);
                V q=mix(start,mug,a*a)+V(j*(.207+.04*wave(2,k)),.125,.324)*sinf(a*PI);
                float rr=grief*(.038+.027*abs(wave(1,k)));
                ball(q,V(rr,rr*(1.267+a),rr),tear);
            }
        }
    }
    mic(V(0,1.21,1.42),0);
}
void handset(V p,float roll){
    Local h(p,roll,.2);
    box(V(),V(.256,1.46,.28),tomato,.109);
    for(int i:{-1,1}){
        V q(0,i*.678,0);
        ball(q,.225,tomato);
        cone(q,q+V(.41,-i*.052,0),.184,.303,tomato);
        rod(q+V(.399,-i*.052,0),q+V(.463,-i*.052,0),.288,bakelite);
    }
}
void phone(V p){
    Local f(p,0,.137);
    box(V(0,.159,0),V(1.068,.307,.793),tomato,.143);
    box(V(0,.296,-.133),V(.963,.376,.567),tomato,.149);
    Local q(V(0,.343,.22),0,0,-.66);
    disc(V(),.334,.096,bakelite);
    disc(V(0,0,.051),.304,.068,brass);
    disc(V(0,0,.095),.134,.025,chrome);
    label("AI",V(0,0,.12),.156,.141,bakelite);
    for(int k=0;k<10;k++){
        float a=.61*k;
        disc(V(.227*sinf(a),.227*cosf(a),.087),.051,.032,ink);
    }
}
void cat(V p,float fear,float progress){
    Local c(p,-.064+.163*fear*wave(.75),.051-.153*hop(progress),0,.912);
    M fur(0xff7b23,.12,.42),stripe(0xb23814,.12,.39);
    ball(V(0,.401,0),V(.584,.765,.446),fur);
    ball(V(0,.384,.268),V(.42,.534,.221),paper);
    for(int i:{-1,1}){
        V q=V(.435*i,.379,.153);
        V paw(.786*i,.275+.687*fear+.207*wave(1,i)*fear,.397);
        tube(q,paw,.161,fur);
        ball(paw,.177,china);
        ball(V(.367*i,.039,.324),V(.204,.118,.225),paper);
    }
    V tail(.307,.192,-.114);
    for(int i=0;i<13;i++){
        V to=V(.45+.677*sinf(.205*i),.17+i*.101,-.118-.118*cosf(i*.17))+V(.22,0,.19)*wave(.52,-i*.21)*(i/12.f);
        tube(tail,to,.102,i%4>1?stripe:fur); tail=to;
    }
    rod(V(0,.492,0),V(0,.709,0),.579,spruce);
    disc(V(0,.56,.607),.108,.057,brass);
    {
        Local h(V(0,1.15+.112*fear+.047*wave(.49),.132),.112*wave(.53f),-.166+.237*fear,-.232*fear);
        ball(V(),V(.778,.608,.557),fur);
        for(int i:{-1,1}){
            cone(V(.478*i,.274,0),V(.667*i,.985-.122*fear,0),.303,.036,fur);
            cone(V(.474*i,.362,.187),V(.638*i,.865-.119*fear,.101),.145,.017,gum);
            for(int j=0;j<2;j++)bar(V(i*(.106+.176*j),.442-.024*j,.354),V(.078,.223,.077),-.315*i,stripe,.037);
            V eye(.307*i,.071,.494);
            ball(eye,V(.194+.042*fear,.194+.042*fear,.107),ink);
            ball(eye+V((-1+fear)*.038,.009+.013*fear,.078),V(.174+.032*fear,.174+.032*fear,.087),mint);
            ball(eye+V(-.033,.018+.033*fear,.161),V(.092,.113,.033),ink);
            ball(eye+V(-.067,.066+.032*fear,.194),.039,pearl);
            ball(V(.185*i,-.193,.475),V(.237,.159,.166),paper);
            for(int j=-1;j<2;j++)rod(V(.262*i,-.182+.031*j,.609),V(.849*i,-.195+.156*j,.543),.013,china);
        }
        ball(V(0,-.312,.493),V(.153,.061+.157*fear,.072),ink);
        ball(V(0,-.382,.551),V(.098,.073*fear+.015,.031),gum);
        ball(V(0,-.106,.623),V(.116,.074,.076),gum);
    }
}
void grandma(float u){
    counter(orchid,leather);
    panel(V(-1.762,.556,1.852),3.459,.548,wine,"GRAN   /   LINE  1",pearl);
    float fear=smooth(.368,.571,u);
    float lift=spring((u-.649)*8);
    float steal=smooth(.802,.942,u);
    float x=-1.701;
    jacket(x,Nan);
    Face f(Nan,V(x+.105*wave(.5),3.056+.129*kick+.179*fear,.098),-.069+.154*wave(.5)+fear*.083,
          -.11+.537*fear,.056*wave(1)-.095*fear,fear,.879*fear,.362*lift,1);
    face(f);
    V h(x-1.553+.068*wave(.5),2.808+.118*wave(.98)+.143*fear,.784);
    handset(h,.113*wave(.5)-.055);
    V grip=h+V(-.044,-.084,.113);
    sleeve(Nan,V(x-.809,1.92,0),V(x-1.578,1.47,.246),grip);
    glove(grip,1,false,.102);
    V gasp(x+.931+.25*wave(.48),1.661+.081*wave(.49)+fear*(.678+.206*wave(1)),1.342);
    sleeve(Nan,V(x+.806,1.9,0),V(x+1.228,1.418,.367),gasp);
    glove(gasp,-1,true,-.358+.327*wave(.5),.947);
    V dial(x-.314,1.213,1.396);
    phone(dial);
    V p=h+V(-.059,-.741,.012);
    for(int k=1;k<=48;k++){
        float a=k/48.f;
        V q=mix(h+V(-.059,-.741,.012),dial+V(-.482,.194,.041),a)+V(-.206*sinf(PI*a)+.055*cosf(49*a),-.373*sinf(PI*a)+.061*sinf(49*a),.454*sinf(PI*a));
        rod(p,q,.036,bakelite);p=q;
    }
    // Paw-shaped aerial extraction by the world's least discreet chatbot.
    float xx=1.892+.287*steal+.069*wave(.5)*lift;
    float yy=1.244+.726*lift;
    cat(V(xx,yy,.574),fear,u);
    float y=4.874-1.566*spring((u-.486)*9)+.736*lift+.047*wave(.5);
    {
        Local grab(V(xx,y,.569),.063*wave(.467));
        rod(V(0,.245,0),V(0,5,0),.096,chrome);
        rod(V(0,.312,0),V(0,.512,0),.199,brass);
        box(V(),V(1.377,.586,.745),safety,.187);
        box(V(0,.018,.37),V(1.21,.409,.133),bakelite,.066);
        label("CHATBOT",V(0,.018,.445),1.013,.22,aqua);
        for(int i:{-1,1}){
            float close=smooth(.603,.673,u);
            V hinge(.546*i,-.092,0),joint((1.203-.299*close)*i,-.321,0),tip((1.216-.592*close)*i,-.832,.016);
            rod(hinge,joint,.101,graphite);
            disc(joint,.146,.259,brass);
            cone(joint,tip,.109,.071,chrome);
            ball(tip,.119,tomato);
        }
    }
    // The pension gets vacuumed up a beat later.
    float bagY=1.267+.483*steal;
    {
        Local jar(V(2.973-.176*steal,bagY,1.247),-.09+.23*steal);
        M goldBag(0xffb64b,.112,.511);
        ball(V(0,.401,0),V(.486,.49,.386),goldBag);
        cone(V(0,.629,0),V(0,.992,0),.143,.309,goldBag);
        rod(V(0,.748,0),V(0,.82,0),.232,leather);
        label("$",V(0,.379,.396),.299,.448,wine);
    }
    panel(V(1.833,.554,1.852),2.716,.538,spruce,"PENSION",mint);
    if(steal>.001)for(int i=0;i<10;i++){
        float a=sat((u-.792-i*.012)*11);
        if(a>0&&a<1)coin(V(3-.326*a+.185*wave(1,i),bagY+.979+3.712*a,1.166),.118,t*7+i*.94);
    }
}
void teller(int side,float u){
    float rise=spring(max(0.f,u-.504f-.041f*side)*7);
    if(rise<.01)return;
    Local d(V(side*2.624,0,0),0,-side*.149);
    float h=1.035+rise*(1.811+.095*wave(1,side)+.107*kick);
    box(V(0,.596,0),V(1.723,1.171,1.589),spruce,.174);
    box(V(0,1.147,0),V(1.864,.215,1.725),brass,.099);
    rod(V(0,1.219,0),V(0,h+.04,0),.325,chrome);
    for(int k=0;k<7;k++){
        V q(0,mix(1.225f,h,k/7.f),0);
        rod(q,q+V(0,.081,0),.381,bakelite);
    }
    for(int j=0;j<5;j++)bar(V(0,.363+.105*j,.798),V(1.237,.059,.074),0,graphite);
    {
        Local a(V(0,h,0),-.116*side*wave(.52),-.066*side,.083*wave(.98,side),rise);
        box(V(),V(1.697,1.31,1.175),china,.204);
        box(V(0,.175,.558),V(1.468,.614,.17),ink,.084);
        for(int i:{-1,1}){
            label("$",V(.348*i,.19,.661),.359,.406,mint);
            disc(V(i*.772,-.063,.48),.082,.06,brass);
            ball(V(.841*i,.196,-.036),V(.123,.217,.253),tomato);
        }
        box(V(0,-.345,.565),V(1.161,.275,.165),brass,.081);
        box(V(0,-.342,.647),V(.984,.109,.072),ink,.035);
        rod(V(0,.606,0),V(0,.793,0),.193,graphite);
        ball(V(0,.799,0),V(.14,.173,.14),wave(1,side)>.2f?red:tomato);
        if(u>.645f)for(int j=0;j<5;j++){
            float a=frac(t*1.45f+j*.2f);
            float z=.703+1.237*a;
            note(V(.27*sinf(a*6),-.339-3.271*a*a,z),.847*a*wave(1,j),a*1.271,-1.57+2*a,.977);
        }
    }
}
void boss(float u){
    float greed=smooth(.463,.542,u), salute=hop((u-.191)/.392);
    jacket(0,Boss,1.18);
    Face f(Boss,V(.236*wave(.286),2.971+.118*kick+.122*salute,.074),
         .126*wave(.51),.354*wave(.23),.074*wave(1)-.092*greed,.071,.636*wave(.25),-.35,1,greed,1.027);
    face(f);
    for(int i:{-1,1}){
        float raise=(i<0?.113:1)*salute;
        V hand(i*(1.261+.328*raise),1.929+1.254*raise+.132*wave(.5,i)+.328*kick,1.12);
        sleeve(Boss,V(i*.942,2.013,0),V(i*(1.52+.295*raise),1.358+.785*raise,.372),hand);
        glove(hand,-i,true,-i*.427+.263*wave(.48));
        teller(i,u);
    }
    // Executive lectern
    box(V(0,.739,.912),V(2.578,1.478,1.24),wine,.118);
    box(V(0,1.495,.931),V(3.024,.228,1.496),brass,.108);
    box(V(0,.146,.918),V(2.819,.286,1.406),brass,.11);
    for(int i:{-1,1}){
        for(int k=0;k<3;k++)bar(V(i*(.897+.128*k),.83,1.539),V(.066,1.168,.084),0,gilt);
        mic(V(.636*i,1.618,1.237),i);
    }
    panel(V(0,.844,1.666),1.572,.778,bakelite,"CEO",gilt,.984,.497,1);
    if(greed>.3)for(int i=0;i<17;i++){
        float a=frac(.574*t+rnd(i+63));
        float side=i%2?1.f:-1.f;
        coin(V(side*(1.338+2.651*rnd(i+31))+.208*wave(.5,i),5.67-6.053*a,-1.445+.245*wave(.5,i)),.201,t*4.61+i);
    }
}
void workers(float u){
    float inspect=smooth(.408,.57,u);
    float result=smooth(.79,.813,u);
    float wince=hop((u-.192)/.304)+hop((u-.811)/.257);
    counter(graphite);
    panel(V(0,.56,1.837),5.278,.583,ink,inspect>.26?"AUTOMATIC FINGER COUNTER":"DEPARTMENT OF REDUNDANCY",pearl);
    for(int i:{-1,1}){
        Role r=i<0?Builder:Electrician;
        float x=2.109*i;
        jacket(x,r);
        Face f(r,V(x+i*.124*wince+.091*wave(.743,i),3.12+.244*wince+.116*kick,.088),
              i*(.136*wave(.51,i)-wince*.121),-i*(.082+.355*inspect),.069*wave(1)+.106*inspect-.16*wince,
              .36+.62*wince,-i*inspect,-.637*inspect+.272*wave(.5),.95);
        face(f);
        for(int j:{-1,1}){
            bool outer=i==j;
            V hand(x+j*(outer?1.201:1.067)+.105*wave(.5,j*1.2f),1.694+.19*wave(.69,i+j)+.517*wince+.34*kick,1.21);
            V posed(x+j*(outer?1.11:.741),2.121+.079*wave(.5,j*i)+.18*result*kick,1.562);
            hand=mix(hand,posed,inspect);
            sleeve(r,V(x+.847*j,1.941,0),V(x+1.327*j,1.569,.471),hand);
            float roll=-j*(.35+.297*wave(.5,i))*(1-inspect)+.094*wave(.51,j)*inspect;
            glove(hand,-j,true,roll,1+inspect*.325);
        }
    }
    float up=spring((u-.412)*8.91);
    if(up>.02){
        float size=1+.122*hop((u-.785)/.167);
        Local d(V(0,1.28+1.089*up,1.259),.034*wave(.5),0,0,up*size);
        rod(V(0,-1.317,0),V(),.117,brass);
        box(V(),V(1.806,1.399,.54),safety,.189);
        box(V(0,.026,.234),V(1.642,1.162,.221),graphite,.108);
        int n=result>.001?22:1+int(20*sat((u-.482)/.332));
        for(int j:{-1,1}){
            float x=.365*j;
            box(V(x,.042,.357),V(.687,1.009,.141),paper,.069);
            label(std::to_string(j<0?n/10:n%10),V(x,.047,.437),.456,.731,result>.1?tomato:bakelite);
            bar(V(x,.057,.445),V(.681,.021,.018),0,bakelite);
            disc(V(.698*j,.826,0),.081,.186,brass);
            ball(V(.698*j,.826,.097),.087,result>.1?red:aqua);
        }
        if(result>.1){
            for(int i=0;i<16;i++){
                float a=TAU*i/16+.21*t;
                float radius=1.123+.231*wave(.5,i);
                V q(cosf(a)*radius,sinf(a)*radius,0);
                rod(q,q*1.24,.026,amber);
            }
        }
    }
}
void paintBrush(V p,float a){
    Local brush(p,a);
    cone(V(0,-.833,0),V(0,.238,0),.047,.107,tomato);
    ball(V(0,-.829,0),.053,tomato);
    cone(V(0,.227,0),V(0,.506,0),.111,.154,chrome);
    for(int i=0;i<3;i++)rod(V(0,.254+i*.068,0),V(0,.287+i*.068,0),.134+i*.009,brass);
    ball(V(0,.594,0),V(.183,.232,.176),leather);
    ball(V(0,.697,0),V(.187,.147,.176),aqua);
    cone(V(0,.754,0),V(-.119,.942,0),.162,.004,aqua);
    ball(V(.064,.554,.141),V(.051,.119,.052),aqua);
}
void easel(V p,float roll){
    Local canvas(p,roll,-.064);
    box(V(),V(1.403,1.27,.085),brass,.042);
    box(V(0,0,.042),V(1.286,1.15,.041),paper,.02);
    // Wet paint, including a robot self portrait.
    for(int i=0;i<8;i++)ball(V((i%2?1:-1)*(.438+.117*rnd(i)),.392-.245*(i/2),.091),V(.087,.048+.093*rnd(i),.036),i%3==0?gum:i%3==1?safety:spruce);
    bar(V(0,-.012,.087),V(.734,.572,.073),0,blue,.034);
    for(int i:{-1,1}){
        disc(V(.162*i,.041,.126),.105,.032,pearl);
        disc(V(.192*i,.045,.148),.058,.033,graphite);
        rod(V(.103*i,.26,.099),V(.226*i,.422,.102),.018,graphite);
        ball(V(.226*i,.422,.102),.042,tomato);
    }
    bar(V(0,-.169,.138),V(.317,.074,.025),.17,tomato);
}
void art(float u){
    float takeBrush=smooth(.223,.451,u),takeCode=smooth(.642,.903,u);
    counter(wine);
    panel(V(-2.015,.563,1.848),3.193,.586,wine,"MY BRUSH!",pearl);
    panel(V(2.015,.563,1.848),3.193,.586,glass,"MY CODE!",aqua);
    float y=3.912+.057*wave(1)+.271*(takeBrush+takeCode)-.512*hop((u-.482)/.439);
    V mag(-.307+.614*smooth(.36,.59,u)-.306*takeCode,y,1.209);
    {
        Local l(mag,.059*wave(.47));
        rod(V(0,.447,0),V(0,5,0),.047,chrome);
        // Red horseshoe magnet
        box(V(0,.156,0),V(1.013,.561,.472),tomato,.182);
        for(int i:{-1,1}){
            box(V(i*.366,-.116,0),V(.281,.527,.468),tomato,.062);
            box(V(i*.366,-.504,0),V(.286,.275,.466),chrome,.053);
            disc(V(.363*i,-.644,0),.052,.307,aqua);
            if((takeBrush>.04&&takeBrush<1)||(takeCode>.04&&takeCode<1)){
                for(int j=0;j<4;j++){
                    V q(.36*i,-.709-.116*j,0);
                    rod(q+V(j%2?.07:-.07,0,0),q+V(j%2?-.07:.07,-.118,0),.018,aqua);
                }
            }
        }
        label("AI",V(0,.144,.246),.396,.273,pearl);
    }
    for(int i:{-1,1}){
        Role r=i<0?Painter:Geek;
        bool art=i<0;
        float x=2.073*i,terror=art?takeBrush:takeCode;
        jacket(x,r);
        Face f(r,V(x-.068*i*wave(.47),3.153+.096*kick+.144*terror,.031),i*(.157*wave(.5,i)-.167*terror),
            -.227*i, .048*wave(.76)-.141*terror, .122+.86*terror,-i*.781,.893*terror,art?(u<.49?1:.25):(u>.49?1:.25));
        face(f);
        V inner(x-i*(1.377+.216*terror),1.849+.148*wave(1,i)+.774*terror,1.227);
        sleeve(r,V(x-.824*i,1.93,0),V(x-1.298*i,1.428,.416),inner);
        glove(inner,i,terror>.22,i*(.193+.266*terror),.89);
        V outer(x+i*1.364,1.754+.123*wave(.564,i)+.325*terror,1.151);
        sleeve(r,V(x+.824*i,1.93,0),V(x+1.281*i,1.428,.416),outer);
        glove(outer,-i,!art,-i*.205,.884);
        if(art){
            easel(outer+V(.568,-.031,.143),-.203*wave(.52));
            V newBrush=mag+V(-.335,-1.412,.063);
            paintBrush(mix(inner+V(0,.274,.135),newBrush,takeBrush),-.231+.357*wave(.539)*takeBrush);
            if(takeBrush>.03)for(int k=0;k<9;k++){
                float a=frac(t*1.535+k*.117);
                ball(newBrush+V(-.229+.193*wave(.59,k),.613-a*a*3.625,.082),.047*rnd(k)+.024,k%2?tear:tomato);
            }
        }else{
            {
                Local pc(V(x,1.464,1.285),0,.176,-.472);
                box(V(),V(1.923,.836,.167),graphite,.082);
                for(int j=-4;j<=4;j++)for(int k=-1;k<=1;k++)bar(V(j*.192,.214*k,.111),V(.17,.174,.098),0,j%3?china:orchid,.031);
            }
            V lifted=mag+V(.384,-1.053,.083);
            V key=mix(inner+V(.097,.067,.139),lifted,takeCode);
            Local cap(key,.118*wave(.47),-.141);
            box(V(),V(.921,.781,.423),bakelite,.106);
            box(V(0,.018,.173),V(.835,.696,.252),blue,.106);
            label("</>",V(0,.028,.308),.682,.349,aqua,2);
        }
    }
}
void duck(V p,float size){
    Local l(p,.094*wave(.53),-.351+.31*wave(.48),-.077,size);
    M yellow(0xffda12,.08,.21),orange(0xff5b06,.13,.21);
    ball(V(0,-.34,0),V(.887,.597,1.026),yellow);
    ball(V(0,.457,.126),V(.76,.711,.695),yellow);
    for(int i:{-1,1}){
        ball(V(.301*i,.588,.769),V(.09,.115,.093),ink);
        ball(V(.278*i,.649,.843),.036,pearl);
        ball(V(.732*i,-.317,-.104),V(.263,.375,.639),safety);
    }
    ball(V(0,.216,.838),V(.383,.119,.268),orange);
    ball(V(0,.073,.796),V(.278,.081,.249),orange);
}
void earth(V p,float a,float size){
    Local g(p,-.204,a,0,size);
    ball(V(),1,M(0x126ad5,.41,.23,.081));
    for(int i=-2;i<3;i++){
        Local parallel(V(0,.29*i,0),0,0,PI*.5);
        ring(V(),sqrtf(1-.29*.29*i*i),.007,tear);
    }
    for(int i=0;i<6;i++){
        Local meridian(V(),0,i*PI/6);
        ring(V(),1,.007,tear);
    }
    // Raised inlaid continents, longitude / latitude in degrees
    auto land=[](float lon,float lat,float w,float h,float twist=0){
        Local cell(V(),0,lon*PI/180,-lat*PI/180);
        move(0,0,.987);rz(twist);
        ball(V(),V(w,h,.056),M(0x58cf88,.27,.35,.111));
    };
    land(9,17,.31,.259);land(14,3,.229,.292);land(26,-13,.145,.32,-.28);land(43,-2,.116,.163);
    land(-6,48,.176,.123);land(17,54,.319,.173);land(48,51,.204,.243);land(45,25,.132,.126);
    land(28,69,.174,.097);land(70,55,.31,.281);land(89,41,.29,.235);land(103,54,.314,.25);
    land(126,54,.318,.253);land(85,18,.109,.234);land(105,22,.191,.226);land(119,-6,.206,.043);
    land(139,36,.052,.118,-.473);land(141,-23,.202,.229);land(124,-26,.146,.171);
    land(-106,52,.306,.293);land(-121,44,.22,.242);land(-92,39,.201,.178);land(-98,24,.108,.184,.424);
    land(-112,63,.213,.179);land(-88,58,.241,.171);land(-139,68,.224,.183);land(-162,68,.097,.13);
    land(-78,45,.192,.241);land(-46,72,.157,.309);land(-61,-3,.226,.173);land(-54,-14,.249,.286,-.422);
    land(-67,-29,.113,.304,.077);land(-76,-14,.09,.151,.146);land(-69,-49,.052,.122);
    for(int i=0;i<11;i++)land(33*i,-82,.204,.126);
}
void apocalypse(float u){
    float panic=smooth(.059,.642,u),burst=smooth(.731,.809,u);
    counter(tomato);
    panel(V(-1.838,.544,1.847),3.437,.51,bakelite,"THE END IS NIGH",pearl);
    int days=365-int(365*sat(u/.73f));
    std::string countdown=burst>.366?"FALSE ALARM":std::to_string(days)+" DAYS";
    panel(V(1.92,.544,1.847),3.017,.51,bakelite,countdown,burst>.3?mint:red,2.541,.367,2);
    float x=-1.922;
    jacket(x,Fatalist);
    Face f(Fatalist,V(x-.211*burst+.088*wave(.71),2.976+.114*kick+.186*burst,.086),
           -.061+.20*wave(.73)+.118*burst,.257+.163*wave(.51),.044*wave(1)-.107*panic,.371+.608*panic,.787,.41*panic,1);
    face(f);
    for(int i:{-1,1}){
        V hand(x+i*(1.357+.229*wave(.44,i)),2.093+.14*wave(.7,i)+panic*.28+.533*kick,1.086);
        sleeve(Fatalist,V(x+.881*i,1.936,0),V(x+1.401*i,1.613,.469),hand);
        glove(hand,-i,true,-i*(.372+.286*wave(.42,i)));
    }
    V p(1.84+.088*panic*wave(2),2.839+.059*wave(.874),.51);
    rod(V(1.84,1.179,.51),V(1.84,1.32,.51),.824,brass);
    rod(V(1.84,1.292,.51),V(1.84,1.588,.51),.316,graphite);
    ring(p,1.396,.062,brass);
    if(burst<1)earth(p,-.452+u*1.75+u*u*4.27,1.267*(1-burst));
    if(burst>.001){
        duck(p,spring((u-.742)*11)*1.014);
        for(int i=0;i<114;i++){
            float a=TAU*rnd(93+i),q=max(0.f,u-.738f);
            float dr=.707+q*(3.574+15.127*rnd(i+644));
            V pt=p+V(dr*sinf(a),dr*cosf(a)-q*q*49,q*(rnd(i+29)-.41)*9.1);
            float s=.07+.081*rnd(i+121);
            Local flake(pt,i+29*u,i-37*u,i+15*u);
            box(V(),V(s,s*.44,s*.72),i%5==0?money:i%5==1?blue:i%5==2?amber:i%5==3?gum:aqua,.014);
        }
    }else{
        for(int i=0;i<14;i++){
            float a=i*TAU/14;
            V dir(cosf(a),sinf(a),0);
            V q=p+dir*(1.519+.098*wave(1,i));
            rod(q,q+dir*(.098+(.178+.105*wave(1,i))*panic),.031,panic>.63?red:amber);
        }
    }
}
// The preacher and the venture capitalist agree on one point.
void advice(float u){
    counter(spruce);
    float advice=smooth(.45,.548,u), plunge=smooth(.816,.904,u);
    panel(V(-1.819,.554,1.852),3.375,.564,bakelite,"REV. PROFIT",pearl);
    panel(V(1.819,.554,1.852),3.375,.564,bakelite,"PANIC CAPITAL",mint);
    for(int i:{-1,1}){
        Role r=i<0?Pastor:Investor;
        float x=2.022*i;
        float solo=hop((u-(i<0?0.f:.23f))/.26f);
        jacket(x,r);
        Face f(r,V(x-.154*advice*i+.078*wave(.459,i),(i<0?3.126:2.987)+.101*kick+.117*plunge,.076),
               i*(.126*wave(.5)-.133*advice+.242*plunge),-i*(.091+.294*advice),.049*wave(1)+.136*advice-.157*plunge,
               .061+.928*plunge,-i*(.246+.607*advice),-.686*advice,solo+advice,advice*(1-plunge));
        face(f);
        V inner(x-i*(1.067+.17*wave(.74)),1.793+.14*wave(1)+.65*solo+.487*advice,1.073);
        sleeve(r,V(x-i*.836,1.93,0),V(x-1.413*i,1.441,.558),inner);
        glove(inner,i,true,i*(.67+.21*wave(.48)),.892);
        V outer(x+i*1.229,2.037+.122*wave(.49,i)+.43*solo+.364*plunge,1.074);
        sleeve(r,V(x+i*.836,1.93,0),V(x+1.454*i,1.532,.408),outer);
        glove(outer,-i,false,-i*.163,.876);
        if(i<0){
            Local book(outer+V(.164,.03,.132),-.189+.215*wave(.5),.161);
            box(V(),V(.838,1.109,.222),paper,.057);
            for(int k:{-1,1})box(V(0,0,.114*k),V(.918,1.166,.103),wine,.051);
            box(V(-.371,0,0),V(.173,1.166,.341),leather,.086);
            bar(V(.074,.013,.182),V(.113,.773,.049),0,gilt);
            bar(V(.074,.156,.207),V(.53,.103,.048),0,gilt);
            for(int k=-1;k<=1;k++)bar(V(-.367,.363*k,.176),V(.16,.048,.032),0,brass);
        }else{
            for(int k=-2;k<=2;k++){
                Local bills(outer+V(-.077,.055,.051),k*.257-.245*wave(.476));
                note(V(0,.386,.033*k),PI*.5,0,0,1.238);
            }
        }
    }
    if(advice>.001){
        float up=spring((u-.455)*13);
        Local bot(V(0,1.209+up*1.072,1.479),-.063*wave(.538),0,.066,up);
        rod(V(0,-1.072,0),V(),.146,brass);
        box(V(),V(1.996,1.68,.739),china,.227);
        box(V(0,.056,.366),V(1.828,1.367,.142),graphite,.07);
        for(int k=-3;k<=3;k++)bar(V(0,.329+.099*k,.445),V(1.576,.013,.011),0,glass);
        V p(-.806,.157,.472);
        for(int k=1;k<=8;k++){
            float y=.132+k*.046+.086*(k%2);
            y-=smooth(.814,.856,u-.011*k)*(.036f+k*.067f);
            V q(-.806+.197*k,y,.472);
            tube(p,q,.027,plunge>.07?red:aqua);
            p=q;
        }
        ball(p,.056,pearl);
        label(plunge>.07?"SELL!":"BUY!",V(0,-.341,.462),1.249,.321,plunge>.07?red:mint);
        for(int i:{-1,1}){
            disc(V(.81*i,-.685,.388),.061,.039,gilt);
            rod(V(.262*i,.716,0),V(.421*i,1.129,0),.03,chrome);
            ball(V(.421*i,1.129,0),.069,plunge>.07?red:aqua);
        }
    }
}
struct Blast{
    Blast(V p,float dt,int id,float power=1){
        float f=(1-expf(-1.71f*dt))*power;
        V d=norm(V(p.x+.986*rnd(id+576)-.516,p.y+.765*rnd(id+78)-2.336,.262+1.041*rnd(id+95)));
        float speed=5.962+3.216*rnd(id+111);
        push();
        V newP=p+f*speed*d+V(0,2.34*dt-4.52*dt*dt,0);
        move(newP);
        float w=(rnd(id)-.5f)*19*dt;
        rz(w);ry((rnd(id+131)-.553f)*21*dt);rx(w*.595);
    }
    ~Blast(){pop();}
};
void rack(V p,float angle,int id,float hot,float dt){
    Local l(p,0,angle);
    float shake=(.019*wave(4,id)+.021*wave(5,id))*hot;
    float h=id==0?4.34:3.713;
    box(V(0,.192,0),V(2.061,.382,1.417),graphite,.144);
    box(V(0,.323,.015),V(2.109,.153,1.388),brass,.069);
    for(int i:{-1,1}){
        Local post(V(i*.926,.308,-.231),-i*.72*smooth(.016,.643,dt)+shake);
        box(V(0,h*.466,0),V(.18,h*.931,1.056),id==0?tomato:blue,.079);
        box(V(0,h*.466,.515),V(.086,h*.893,.069),gilt,.033);
        for(int k=0;k<13;k++)screw(V(0,h*(.04+.064*k),.576),.029);
        Local pipe(V(.221*i,0,0),-i*.073);
        rod(V(),V(0,h*.846,0),.077,chrome);
        for(int k=0;k<8;k++){
            V q=V(0,.121+h*.104*k,0);
            rod(q,q+V(0,.069,0),.094,brass);
        }
        rod(V(0,h*.821,0),V(-i*.547,h*.821,0),.077,chrome);
    }
    {
        Blast lid(V(0,h+.223,0),dt,id+414,1);
        box(V(),V(2.178,.181,1.454),chrome,.082);
        bar(V(0,0,.728),V(1.773,.053,.046),0,hot>.518?red:aqua);
    }
    for(int k=0;k<7;k++){
        V q(shake,.581+.415*k,-.038);
        Blast module(q,dt,id*19+k*33,.951f);
        box(V(),V(1.837,.392,1.294),graphite,.047);
        box(V(0,0,.607),V(1.693,.306,.191),k%2?glass:bakelite,.064);
        for(int j=0;j<5;j++)bar(V(-.674+.103*j,0,.713),V(.061,.206,.038),.203,ink);
        for(int j=0;j<5;j++){
            bool on=wave(2.716+.214*j,k*3+id)>.137-.694*hot;
            disc(V(.012+.149*j,.034,.708),.047,.029,on?(hot>.37?red:mint):graphite);
        }
        bar(V(.309,-.104,.706),V(.701,.024,.032),0,hot>.546?amber:brass);
    }
    if(id==0){
        Blast meter(V(shake,3.782,0),dt,46,.928);
        box(V(),V(1.868,1.269,1.298),china,.102);
        disc(V(0,.055,.672),.537,.116,brass);
        disc(V(0,.055,.749),.469,.095,ink);
        for(int j=-5;j<=5;j++){
            float a=-.343*j;
            bar(V(-.398*sinf(a),.055+.398*cosf(a),.805),V(.036,.086,.028),a,j<2?mint:red);
        }
        label("LOAD",V(0,-.137,.816),.572,.128,pearl);
        float a=1.764*hot*2-1.659+.081*wave(4);
        tube(V(0,.038,.831),V(.389*sinf(a),.055+.389*cosf(a),.845),.022,tomato);
        disc(V(0,.038,.846),.071,.043,gilt);
        for(int i:{-1,1})for(int k=0;k<4;k++)disc(V(i*.73,-.327+.218*k,.664),.076,.048,hot>.65?red:brass);
    }else{
        Blast fan(V(shake,3.503,0),dt,33+id,.885);
        box(V(),V(1.852,.723,1.298),chrome,.091);
        for(int i:{-1,1}){
            disc(V(.461*i,0,.656),.317,.11,graphite);
            disc(V(.461*i,0,.723),.263,.058,ink);
            disc(V(.461*i,0,.767),.097,.032,hot>.56?red:amber);
            for(int j=0;j<6;j++){
                float a=t*12+TAU*j/6;
                bar(V(.461*i-.168*sinf(a),.168*cosf(a),.772),V(.084,.173,.028),a+.55,chrome);
            }
        }
    }
}
void server(float u){
    float dt=max(0.f,(u-.6f)*9.6f);
    float hot=smooth(.012,.584,u);
    for(int i:{-1,1})rack(V(i*2.488,0,-.421),-i*.293,i,hot,dt);
    rack(V(),0,0,hot,dt);
    if(dt<.018){
        float cpu=1+998*powf(hot,3);
        Local p(V(0,1.967,.938),.046*hot*wave(4));
        box(V(),V(2.746,1.213,.278),brass,.118);
        box(V(0,0,.101),V(2.589,1.056,.182),ink,.09);
        label("SERVER LOAD",V(0,.284,.207),1.977,.221,pearl,2);
        label(std::to_string(int(cpu))+"%",V(0,-.158,.207),1.414,.461,hot>.53?red:mint,2);
        for(int i:{-1,1})for(int j=0;j<3;j++){
            disc(V(i*1.032,-.337+.171*j,.214),.058,.029,hot>.756?red:graphite);
        }
    }
    if(hot>.362&&dt<.29)for(int k=0;k<83;k++){
        float a=frac(t*2.54+rnd(k+3));
        int i=k%2?1:-1;
        V p(1.164*i,1.149+2.18*rnd(k+216),.246);
        V q=p+V(i*1.457*a,a*3.486-4.76*a*a,a*1.089)*hot;
        rod(q,q+V(.078*i,.187-.573*a,.098),.015,k%3?amber:pearl);
    }
    if(dt<=0)return;
    // Expanding pressure rings and a red-hot cloud of loose circuit boards.
    if(dt<.931){
        for(int k=0;k<3;k++){
            Local ringCenter(V(0,2.274,.131),.018,.13*k,.349*k);
            ring(V(),.141+dt*(7.43+2.349*k),.044+.072*(1-dt),k%2?pearl:amber);
        }
    }
    if(dt<1.71){
        for(int k=0;k<43;k++){
            float age=dt-rnd(k+85)*.297;
            if(age<0)continue;
            float a=TAU*rnd(k+11);
            float r=(.054+2.749*rnd(k))*smooth(0,.649,age);
            float width=(.446+.896*rnd(k+92))*(1-expf(-11*age))*(1-.62*smooth(.391,1.591,age));
            V q(r*cosf(a),2.247+r*sinf(a)+2.016*age*age,.348+.752*age+.781*rnd(k+78));
            float burn=expf(-4*age)*(.856+rnd(k+524));
            M m(mix(V(.076,.025,.053),V(1,.311,.042),sat(3*burn)),.01,.72,9.2*burn);
            ball(q,width,m);
        }
    }
    for(int k=0;k<194;k++){
        float a=TAU*rnd(k+35);
        float speed=1.77+14*rnd(k+78);
        V velocity(cosf(a)*speed,sinf(a)*speed+1.616,rnd(k+79)*6-1);
        V q=V(0,2.251,.517)+velocity*dt-V(0,4.91*dt*dt,0);
        if(q.y<0)continue;
        if(k%3)rod(q,q+velocity*.071,.011+.018*rnd(k),k%2?amber:pearl);
        else{
            Local chip(q,dt*16+k,dt*7+k*3,dt*11);
            box(V(),V(.314,.197,.038),k%2?money:spruce,.012);
            box(V(0,0,.022),V(.138,.112,.044),graphite,.006);
            for(int j=-1;j<=1;j++)bar(V(.086*j,-.084,.021),V(.045,.028,.019),0,gilt);
        }
    }
}
}
void skit(int id,float u){
 using namespace Satire;
 switch(id){
 case 0: newsroom(u);break;
 case 1: grandma(u);break;
 case 2: boss(u);break;
 case 3: workers(u);break;
 case 4: art(u);break;
 case 5: apocalypse(u);break;
 case 6: advice(u);break;
 case 7: server(u);break;
 case 8: face(Face(News,V(),.157*wave(.513,u*3),.186*wave(.285,u*4),.094*wave(.936,u),.832,.592*wave(.5,u*7),.264*wave(.79),1));break;
 }
}
namespace Satire {
// Clockwork terrier for the alumni call-and-response.
void paw(V p,bool front,int side,float swing){
    Local l(p,0,.061*side,-.081*swing);
    M tan(0xd4661c,.21,.26);
    ball(V(),V(.218,.152,.257),front?china:tan);
    ball(V(0,-.103,-.014),V(.19,.062,.189),leather);
    for(int k=-1;k<=1;k++){
        ball(V(.107*k,-.022,.118+.025*(k==0)),V(.099,.121,.131),paper);
        ball(V(.108*k,-.04,.22+.027*(k==0)),.026,brass);
    }
}
void dogEar(int side,float flap,float up,float flop){
    Local mount(V((.607-.116*flop)*side,.255,-.006),side*(flap+.696*up+(side<0?-1.472f:.145f)*flop),.21*side,.063*flap);
    M tan(0x92350f,.148,.45);
    ball(V(),V(.198,.188,.158),tan);
    disc(V(0,.016,.143),.123,.059,brass);
    screw(V(0,.016,.179),.066);
    Local pinna(V(.061*side,-.033,.019),-.082*side,0,-.13);
    ball(V(.122*side,-.238,0),V(.221,.387,.127),tan);
    ball(V(.138*side,-.462,.036),V(.239,.302,.147),tan);
    ball(V(.128*side,-.398,.116),V(.151,.266,.083),M(0xe69473,.08,.519));
    for(int k=0;k<4;k++)ball(V(.277*side,-.242-.082*k,.107),.02,gilt);
}
void dogHead(V p,float u,float alive,float shock,float flop,float bounce){
    float alert=hop((u-.701)/.203);
    float listen=hop((u-.213)/.247)+hop((u-.523)/.207);
    float roll=.083*wave(.5)+.197*listen-.106*alert;
    float yaw=-.284*listen+.126*wave(.297)-.181*alert;
    float pitch=.041*wave(1)-.165*listen-.213*alert-.052*shock;
    Local h(p,roll*alive,yaw*alive,pitch*alive);
    M tan(0xc45a18,.219,.279);
    ball(V(),V(.761,.68,.624),china);
    ball(V(.267,.086,.259),V(.443,.493,.368),tan);
    for(int i:{-1,1}){
        float flap=(.16+.273*wave(1,i*.372)-.18*bounce)*alive;
        dogEar(i,flap,shock,flop);
        {
            Local e(V(i*.305,.113,.526));
            float wide=.054*shock+.119*alert;
            float blink=1-.875*hop(frac(t*.682+.048)/.071)*alive*(1-shock);
            disc(V(),.216,.135,i>0?leather:brass);
            if(wide>.017)for(int k=1;k<=4;k++)disc(V(0,0,wide*k*.25),.13,.021,chrome);
            Local eye(V(0,0,wide+.034));
            scale(1+.059*alert,blink,1);
            ball(V(),V(.218,.22,.127),paper);
            V gaze(-.031*i-.062*listen-.032*alert,.023+.057*listen+.031*alert,.084);
            float r=.179-.061*shock;
            ball(gaze,V(r,r,.087),ink);
            if(flop<.85){
                ball(gaze+V(-.05,.06,.059),.048,pearl);
                ball(gaze+V(.054,-.042,.079),.021,china);
            }else{
                for(int j:{-1,1})bar(gaze+V(.004,0,.089),V(.195,.038,.026),.789*j,mint,.012);
            }
        }
        bar(V(i*.311,.348+.071*shock+.046*listen,.481-.034*shock),V(.221,.065,.097),i*(-.302-.182*shock+.209*wave(.48,i)*alive),leather,.032);
        ball(V(i*.477,-.129,.471),V(.119,.047,.042),M(0xf66c69,.11,.43,.125));
    }
    {
        Local mouth(V(0,-.29,.585));
        float jaw=.083+.049*wave(1.006)*alive+.034*shock;
        ball(V(0,-jaw,.053),V(.242,.127+jaw,.116),leather);
        ball(V(0,-jaw,.097),V(.212,.101+jaw,.107),ink);
        {
            Local tongue(V(0,-jaw*1.398,.124+.05*shock),-.132+.188*wave(.699)*alive,.053,0,1-.396*shock);
            ball(V(.022,-.076,.093),V(.111,.187,.043),gum);
            tube(V(.024,-.155,.134),V(.018,-.075,.133),.009,wine);
        }
        for(int i:{-1,1}){
            ball(V(.138*i,.067,.068),V(.228,.181,.162),paper);
            for(int k=0;k<3;k++)ball(V(i*(.184+.058*k),.039+.051*(k%2),.211-.016*k),.018,leather);
        }
        ball(V(0,.196,.144),V(.177,.106,.124),ink);
        ball(V(-.059,.241,.235),V(.052,.019,.025),pearl);
    }
}
void pup(float u){
    u=sat(u);
    float shock=smooth(.777,.854,u);
    float jump=hop((u-.751)/.158);
    float flop=smooth(.861,.931,u);
    float strike=hop((u-.929)/.064);
    float alive=1-flop;
    float happy=(1-smooth(.53,.72,u))*alive;
    float bounce=.5+.5*wave(1);
    float bounding=(.026+.143*happy)*bounce*bounce;
    float lift=alive*(bounding+.234*jump)+.268*hop((u-.865)/.064)+.072*strike;
    float wag=wave(1.256)*.458*alive;
    float tilt=.041*wave(.5)*alive+flop*PI*.573-.157*strike;
    V origin(.095*wave(.516)*alive+.177*flop,1.119-.421*flop+lift,0);
    {
        Local root(origin,tilt,-.277*alive-.083*wave(.503)*alive,.062*wave(1)*happy);
        move(0,-1.115,0);
        float y=.797+.064*wave(1)*alive;
        M tan(0xc65b1d,.227,.298);
        // Wagging segmented tail and wind-up key
        V p(0,y+.039,-.598);
        for(int k=0;k<7;k++){
            float f=(k+1)/7.f;
            V q(.552*f+wag*f,y+.039+.844*f,-.608-.523*sinf(f*1.931));
            cone(p,q,.106-.036*f,.099-.03*f,k==6?china:k%2?brass:tan);
            ball(q,.091-.027*f,k>4?china:tan);
            p=q;
        }
        {
            Local key(V(.393,y+.062,-.264),.086+.083*wave(.5)*alive,.413);
            rod(V(),V(.773,0,0),.058,brass);
            rod(V(.079,0,0),V(.261,0,0),.142,bakelite);
            rod(V(.212,0,0),V(.314,0,0),.129,gilt);
            rx(24*min(.856f,u)+.43f*wave(.5)*alive);
            ball(V(.787,0,0),.097,brass);
            for(int i:{-1,1})ring(V(.816,.198*i,0),.18,.042,gilt);
        }
        ball(V(0,y,-.056),V(.51,.467,.773),tan);
        ball(V(0,y,.346),V(.492,.47,.495),china);
        for(int i:{-1,1}){
            for(int j:{-1,1}){
                float step=i*j*wave(.521)*(1-.636*shock)*alive;
                V pivot(.358*i,y-.024,.416*j);
                V toe(.393*i,.172+.078*max(0.f,step)*happy,.529*j+.161*step+.052);
                V knee=mix(pivot,toe,.51f)+V(.054*i,.051,-.127*j);
                ball(pivot,.195,tan);
                cone(pivot,knee,.154,.119,china);
                ball(knee,.128,graphite);
                rod(knee,toe,.095,brass);
                rod(mix(knee,toe,.23),mix(knee,toe,.73),.116,tan);
                paw(toe,j>0,i,step);
            }
        }
        // Red leather collar with bone-shaped nameplate
        V collar(0,1.124+.044*wave(1)*alive,.371);
        {
            Local neck(collar);
            rod(V(0,-.084,0),V(0,.133,0),.446,tomato);
            for(int i:{-1,1})rod(V(0,.101*i,0),V(0,.101*i+.035,0),.454,gilt);
            for(int i=-4;i<=4;i++)ball(V(.44*sinf(.349*i),.003,.44*cosf(.349*i)),.033,gilt);
            ring(V(0,-.114,.492),.098,.022,gilt);
            Local tag(V(0,-.27,.562),.095*wave(.5)*alive,-.057);
            box(V(),V(.691,.221,.102),brass,.049);
            for(int i:{-1,1})for(int k:{-1,1})ball(V(i*.324,k*.069,0),V(.091,.082,.048),brass);
            label("RYERSON",V(0,0,.059),.558,.125,ink);
        }
        dogHead(V(0,1.784+.066*wave(1)*alive,.477),u,alive,shock,flop,bounce);
    }
    if(flop>.81){
        for(int i=0;i<4;i++){
            float a=t*6+i*PI*.5;
            float size=hop((u-.891)/.165);
            Local spark(V(-.411+.759*cosf(a),1.844+.123*sinf(a),.318+.547*sinf(a)),a*.641,0,0,.84*size);
            bar(V(),V(.118,.381,.112),0,amber,.046);
            bar(V(),V(.36,.113,.113),0,amber,.049);
            star(V(0,0,.061),.104);
        }
    }
}
}
