#pragma once
#import <AVFoundation/AVFoundation.h>
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <memory>
#include <vector>

// Background music uses the supplied recording. All other sounds are built here.
// Only the audio thread touches voices. UI events are coalesced into a bit mask.
namespace AudioGame {
constexpr int rate=44100, count=19;
constexpr float tau=6.28318530718f;
struct Clip {
    std::vector<float> pcm;
    unsigned interval=0;
    void build(int id) {
        // Song's E-flat / B-flat ostinato, used again by the menu and fanfares.
        constexpr float Eb=311.127f, Bb=466.164f, G=391.995f;
        static const float durations[]={.27,.20,.32,.28,.25,.34,.18,.45,.24,.32,.70,.52,.98,.56,.39,1.05,2.05,1.42,.127};
        static const float throttle[]={.11,.078,.127,.1,.135,.12,.05,.18,.144,.16,.25,.22,.36,.32,.08,.35,.65,.65,.095};
        static const float peak[]={.195,.16,.186,.159,.214,.233,.16,.21,.215,.285,.28,.312,.313,.264,.225,.295,.344,.317,.118};
        const float duration=durations[id];
        interval=(unsigned)(rate*throttle[id]);
        pcm.resize((int)(rate*duration));
        unsigned seed=24311+id;
        float low=0, previous=0, biggest=.001f;
        for (int i=0;i<(int)pcm.size();i++) {
            float t=float(i)/rate, x=t/duration;
            seed=1664525u*seed+1013904223u;
            float n=(seed>>8)*(2.f/16777216.f)-1;
            low+=(n-low)*.098f;
            float hiss=n-previous;
            previous=n;
            auto sweep=[&](float a,float b,float phase=0.f) {
                return sinf(tau*t*(a+.5f*(b-a)*x)+phase);
            };
            auto note=[&](float f,float at=0.f,float decay=8.f) {
                float u=t-at;
                if (u<0)return 0.f;
                return fminf(1,330*u)*expf(-decay*u)*(sinf(tau*f*u)+.26f*sinf(tau*2.005f*f*u)+.105f*sinf(tau*3*f*u));
            };
            float y=0;
            switch (id) {
             case 0: // Oscillating shank and a struck, inharmonic ring.
                y=(.56f+.44f*sweep(19,9))*(sweep(375,165)+low)+.84f*note(1090,0,10)+.56f*note(1763,0,15)+.28f*note(2730,.002f,16);
                break;
             case 1: // Stepper motor, then a print confirmation chirp.
                y=.65f*sweep(540,1430,.58f*sweep(107,51))+.17f*hiss*expf(-t*50)+.6f*note(1244,.066f,18);
                break;
             case 2: // Staggered pick and soft-clipped guitar fifth.
                y=tanhf(2.22f*(note(Eb/2,0,7)+note(Bb/2,.008f,7)+note(Eb,.017f,9)))+.31f*hiss*expf(-60*t);
                break;
             case 3: // Bright overtone sweep with bowed vibrato.
                y=.73f*sweep(Bb,2*Bb,.47f*sweep(8,12))+.36f*sweep(2*Bb,4*Bb)+.22f*sweep(3*Bb,6*Bb)+.29f*low;
                break;
             case 4: { // Squeaky two-stage quack. Bend both harmonics together.
                float p=tau*(726*t-1.7f*(1-expf(-205*t))-476*t*t)+.19f*sweep(22,16);
                y=tanhf(1.5f*sinf(p)+.87f*sinf(p*2.017f)+.39f*sinf(3.1f*p)+.17f*low)*(.64f+.36f*sweep(7,3));
                break;
             }
             case 5: // Cork pop and fizz.
                y=1.61f*sweep(297,49)*expf(-t*9)+.85f*note(930,.051f,19)+.76f*note(1540,.113f,27)+.51f*note(714,.151f,18)+.5f*low+.13f*hiss;
                break;
             case 6: y=note(Bb*2)+.61f*note(Eb*4,.047f);break;
             case 7: y=note(Eb)+note(G,.063f)+note(Bb,.125f)+note(2*Eb,.188f);break;
             case 8: y=sinf(3.14159265f*x)*(low*2.8f+.54f*sweep(142,1152)+.09f*hiss);break;
             case 9: y=tanhf(2.1f*(sweep(243,64,.72f*sweep(37,22))+low*1.5f))*expf(-t*5);break;
             case 10: // An ascending alarm before a breath attack.
                y=.43f*sweep(145,333)+note(Bb,0,15)+note(Bb,.21f,13)+note(Bb*2,.42f,12);break;
             case 11:
                y=(sweep(157,44,1.5f*sweep(42,28))+low*1.8f+.12f*n)*(.95f-.4f*x);break;
             case 12:
                y=tanhf(2*(sweep(166,43)+.56f*sweep(172,37)+1.6f*low))*(1-x)+note(Eb,.2f)+note(Bb,.41f);break;
             case 13:
                y=sweep(1199,350,1.19f*sweep(16,8))*expf(-4*t)+note(Eb*3,.15f)+note(Eb*2,.26f);break;
             case 14: y=note(G*2)+note(Bb*2,.071f)+note(Eb*4,.144f);break;
             case 15:
                y=.63f*sweep(156,1208,.75f*sweep(23,63))*(1-x)+note(Eb)+note(Bb,.114f)+note(Eb*2,.216f)+note(Bb*2,.349f)+note(Eb*4,.44f);break;
             case 16: {
                float tune[]={Eb,G,Bb,2*Eb,2*G,2*Bb,4*Eb};
                for (int j=0;j<7;j++) y+=note(tune[j],j*.121f,4.6f);
                y+=note(Eb,.727f,2.9f)+note(G,.727f,2.9f)+note(Bb,.727f,2.9f)+.45f*low*expf(-t*3);
                break;
             }
             case 17:
                y=note(Eb,0,5)+note(277,.213f,5)+note(Bb/2,.419f,5)+note(Eb/2,.671f,4)+.35f*sweep(163,71)*(1-x);break;
             case 18: y=sweep(720,160)*expf(-34*t)+.41f*hiss*expf(-56*t);break;
            }
            float edge=fminf(1.f,(duration-t)/(id<6?.078f:.062f));
            y*=fminf(1.f,t*550)*edge*edge;
            pcm[i]=y;
            biggest=fmaxf(biggest,fabsf(y));
        }
        for (auto &v:pcm)v*=peak[id]/biggest;
    }
};
struct Bank {
    std::array<Clip,count> clips;
    std::atomic<unsigned> requests{0};
    std::atomic<bool> quiet{false};
    struct Voice { int id=-1; float offset=0, step=1; };
    unsigned variation=0;
    std::array<Voice,16> voices;
    unsigned delay[count]={};
    float level=1;
    Bank(){for (int i=0;i<count;i++)clips[i].build(i);}
    void render(float *out,unsigned n) {
        auto bits=requests.exchange(0,std::memory_order_relaxed);
        for (int k=0;k<count;k++) {
            delay[k]=delay[k]>n?delay[k]-n:0;
            if (!(bits&(1u<<k))||delay[k])continue;
            for (auto &v:voices)if (v.id<0) {
                // Subtle pitch changes keep repeated effects from sounding mechanical.
                static constexpr float pitch[]={1,.962f,1.032f,.988f,1.061f,.943f,1.012f};
                bool vary=k==0||k==1||k==4||k==5||k==11||k==18;
                v={k,0,vary?pitch[variation++%7]:1};
                delay[k]=clips[k].interval;
                break;
            }
        }
        std::fill(out,out+n,0.f);
        for (auto &v:voices)if (v.id>=0) {
            auto &clip=clips[v.id].pcm;
            for (unsigned i=0;i<n;i++) {
                auto j=static_cast<unsigned>(v.offset);
                if (j+1>=clip.size()){v.id=-1;break;}
                out[i]+=clip[j]+(clip[j+1]-clip[j])*(v.offset-j);
                v.offset+=v.step;
            }
        }
        const float target=quiet.load(std::memory_order_relaxed)?0:1;
        for (unsigned i=0;i<n;i++) {
            level+=std::clamp(target-level,-.004f,.004f);
            // Smooth saturation leaves headroom for the separate music track.
            float a=out[i];
            out[i]=level*a/sqrtf(1+4*a*a);
        }
    }
};
struct Mixer {
    AVAudioPlayer *song=nil;
    AVAudioEngine *engine=nil;
    std::shared_ptr<Bank> bank;
    bool muted=false;
    int state=-1;
    void init() {
        if (bank)return;
        bank=std::make_shared<Bank>();
        @try {
            NSURL *url=[NSURL fileURLWithPath:@"Song.mp3"];
            song=[[AVAudioPlayer alloc] initWithContentsOfURL:url error:nil];
            song.numberOfLoops=-1;
            song.volume=0;
            [song prepareToPlay];
            engine=[AVAudioEngine new];
            AVAudioFormat *device=[engine.outputNode outputFormatForBus:0];
            if (device.channelCount>0 && device.sampleRate>0) {
                AVAudioFormat *fmt=[[AVAudioFormat alloc] initStandardFormatWithSampleRate:rate channels:1];
                auto samples=bank;
                AVAudioSourceNode *source=[[AVAudioSourceNode alloc] initWithFormat:fmt
                    renderBlock:^OSStatus(BOOL *silent,const AudioTimeStamp *, AVAudioFrameCount n, AudioBufferList *data){
                        samples->render(static_cast<float*>(data->mBuffers[0].mData),n);
                        if(silent)*silent=NO;
                        return 0;
                    }];
                [engine attachNode:source];
                [engine connect:source to:engine.mainMixerNode format:fmt];
                [engine prepare];
                if (![engine startAndReturnError:nil])engine=nil;
            } else engine=nil;
            mode(0);
        } @catch(NSException *exception) {
            engine=nil; song=nil;
        }
    }
    void levels() {
        bool off=muted||state==2;
        if (bank)bank->quiet.store(off,std::memory_order_relaxed);
        static const float gains[]={.19f,.376f,0,.235f,.145f};
        if (off)song.volume=0;
        else if(state>=0)[song setVolume:gains[state] fadeDuration:.16];
    }
    void mode(int m) {
        if (m<0||m>4||m==state)return;
        int old=state;
        state=m;
        if (m==2)[song pause];
        else {
            if (m==1&&old!=2)song.currentTime=7.68;
            if (!song.playing)[song play];
        }
        levels();
    }
    void mute(bool value){muted=value;levels();}
    void play(int cue) {
        if (!muted && state!=2 && bank && cue>=0 && cue<count)
            bank->requests.fetch_or(1u<<cue,std::memory_order_relaxed);
    }
    ~Mixer(){[engine stop]; [song stop];}
};
}
