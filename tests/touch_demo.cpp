#include <cassert>
#include <initializer_list>
#include <cstdio>
#include "../firmware/touch/src/DemoMount.hpp"
#include "../firmware/touch/src/Orientation.hpp"
#include "../firmware/xiao/src/Tripod.hpp"
#include "../firmware/xiao/src/Fixed.hpp"
using namespace TouchLink;

int main() {
    Demo::Mount demo;
    uint32_t now=0;
    Status s=demo.poll(now,Request{});
    Site site;
    site.update(s);
    assert(site.source==Site::MountSite && site.lat==3858000 && site.lon==-12149000);
    assert(!(s.flags&(Fix|Synced)));
    Status fallback=s;
    Status legacy=s;
    legacy.a=legacy.b=0;
    site.update(legacy);
    assert(site.source==Site::Empty);
    savedSite(legacy,0,0);
    site.update(legacy);
    assert(site.source==Site::MountSite && site.lat==0 && site.lon==0);
    auto step=[&](Action op,unsigned elapsed=50) {
        Request r={s.token,version,7,op,0,0,0};
        r.crc=checksum(r);
        now+=elapsed;
        s=demo.poll(now,r);
        assert(valid(s));
    };
    assert(!(s.flags&Fix) && s.hour==19 && s.day==31);
    step(Idle); step(SyncGPS); assert(s.result==NeedFix);
    step(Idle,4000); assert((s.flags&Synced) && s.offset==-8 && s.zone);
    step(SyncGPS);
    site.update(s);
    assert(site.source==Site::GPS && site.lat==3858160 && site.lon==-12149440);
    site.update(fallback);
    assert(site.source==Site::GPS && site.lat==3858160 && site.lon==-12149440);
    assert((s.flags&Synced) && s.hour==19 && s.day==31 && s.year==26);
    step(Idle); step(TrackOn);
    assert(s.result==Done && (s.flags&Tracking) && !(s.flags&Referenced));
    step(Idle); step(TrackOff);
    assert(s.result==Done && !(s.flags&(Tracking|Referenced)));
    const int initial=demo.axis[0];
    step(Idle); step(RaPlus); assert(demo.axis[0]!=initial);
    step(Idle); step(ParkMount); assert(s.result==Done);
    step(Idle,2300); assert(demo.axis[0]==initial && !(s.flags&Referenced));
    step(Idle); step(ReturnHome); assert(s.result==Done);
    step(Idle,2300);
    step(Idle); step(Mark); assert(s.flags&Referenced);
    for(int i=0;i<8;++i) {
        int before=demo.axis[i/2];
        step(Idle); step(Action(RaMinus+i));
        assert((s.flags&Moving) && ((demo.axis[i/2]-before)*(i%2?1:-1)>0));
        step(Idle); assert(!(s.flags&Moving));
    }
    step(RaPlus); step(Idle); step(ReturnHome);
    assert(s.flags&Moving);
    step(Idle,2300); assert(demo.axis[0]==demo.home[0] && !(s.flags&Moving));
    step(TrackOn); step(Idle); step(DecMinus); assert(s.result==StopTracking);
    step(Idle); step(ParkMount); assert(!(s.flags&Tracking) && (s.flags&Moving));
    step(Halt); assert(!(s.flags&Moving));
    demo.tilt(84,120); step(Idle); assert(s.pitch==50 && !s.roll);
    demo.tilt(120,180); step(Idle); assert(!s.pitch && s.roll==-100);
    demo.tilt(204,120); step(Idle); assert(s.pitch==-200 && !s.roll);
    demo.tilt(120,12); step(Idle); assert(!s.pitch && s.roll==400);
    int x=30,y=80;
    Panel::orientTouch(x,y);
#ifdef OAE_TOUCH_LEFT
    assert(Panel::rotation==3 && x==159 && y==30);
    assert(Panel::badge(Panel::legX[0])==42 && Panel::badge(Panel::legY[1])==208);
    assert(Panel::badge(Panel::legX[2])==171 && Panel::badge(Panel::legY[2])==32);
    assert(Panel::sensorSign==-1);
#else
    assert(Panel::rotation==0 && x==30 && y==80 && Panel::sensorSign==1);
#endif
    for(int i=0;i<3;++i) {
        int dx=Panel::badge(Panel::legX[i])-120,dy=Panel::badge(Panel::legY[i])-120;
        for(int sign : {-1,1}) {
            demo.tilt(120+sign*dx,120+sign*dy); step(Idle);
            assert(Panel::bubbleOffset(s.pitch)*sign*dx>0);
            if(dy) assert(Panel::bubbleOffset(s.roll)*sign*dy>0);
            LegCue cue=chooseLeg(Panel::sensorSign*s.pitch,Panel::sensorSign*s.roll,-1);
            assert(cue.leg==i && cue.correction*sign>0);
        }
    }
    step(Calibrate); assert(!s.pitch && !s.roll);
    step(Idle); step(SyncGPS); assert(!(s.flags&Referenced));
    puts("Touch demo tests passed");
}
