#pragma once
#include "CivilTime.hpp"
#include <math.h>

// In-memory hand-controller peer. No GPIO, persistent storage or mount transport.
namespace Demo {
using namespace TouchLink;
struct Mount {
    Status s={};
    Gate gate;
    int32_t axis[4]={5*3600+35*60+17, -5*3600-23*60,0,0};
    int32_t home[2]={}, from[2]={};
    uint32_t last=0, departure=0;
    uint8_t siteRule=0;
    static constexpr int32_t latitude=3858160, longitude=-12149440;
    bool returning=false, autoTilt=true;

    Mount() {
        s.tag=version;
        s.offset=-8;
        s.flags=LevelOK|Receiver;
    }
    void tilt(int x,int y) {
        autoTilt=false;
        // Invert the XIAO dial scale so a tap lands on the indicated ring.
        float radius=hypotf(120-x,120-y);
        float angle=radius<=36 ? radius/0.72f :
                    radius<=60 ? 50+(radius-36)/0.48f :
                    radius<=84 ? 100+(radius-60)/0.24f :
                    radius<=108 ? 200+(radius-84)/0.12f : 400+(radius-108)*15;
        float scale=radius>0 ? angle/radius : 0;
        s.pitch=lroundf((120-x)*scale);
        s.roll=lroundf((120-y)*scale);
    }
    uint8_t execute(const Request &r,uint32_t now) {
        if(r.action==Halt) {
            returning=false;
            s.flags&=~Tracking;
            return Done;
        }
        if(returning) return Busy;
        if(r.action==TrackOff) {s.flags&=~Tracking; return Done;}
        if((s.flags&Tracking) && r.action!=ReturnHome && r.action!=ParkMount) return StopTracking;
        if(jog(r.action)) {
            int i=(r.action-RaMinus)/2;
            int span=jogSpan(i<2,r.rate);
            int step=i==0?span/3:i==1?span*3:span;
            axis[i]+=((r.action-RaMinus)%2?step:-step);
            axis[0]=(axis[0]+86400)%86400;
            if(axis[1]>324000) axis[1]=324000;
            if(axis[1]<-324000) axis[1]=-324000;
        } else if(r.action==Calibrate) tilt(120,120);
        else if(r.action==SyncGPS) {
            if(!(s.flags&Fix)) return NeedFix;
            siteRule=Civil::locate(latitude,longitude);
            s.offset=Civil::mountHours(Civil::at(siteRule,2027,1,1,3,0));
            s.flags=(s.flags|Synced)&~Referenced;
        } else if(r.action==Mark) {
            home[0]=axis[0]; home[1]=axis[1];
            s.flags|=Referenced;
        } else if((r.action==ReturnHome || r.action==ParkMount) && !(s.flags&Referenced)) return NeedHome;
        else if(r.action==TrackOn) s.flags|=Tracking;
        else if(r.action==ReturnHome || r.action==ParkMount) {
            if(r.action==ParkMount) s.flags&=~Tracking;
            from[0]=axis[0]; from[1]=axis[1];
            departure=now;
            returning=true;
        } else return Invalid;
        return Done;
    }

    Status poll(uint32_t now,const Request &r) {
        if(s.token && now-last<50) return s;
        last=now;
        if(now>=4000) s.flags|=Fix;
        s.satellites=(s.flags&Fix)?10+(now/5000)%4:0;
        if(gate.expired(now)) {gate.cancel(); s.result=Busy;}
        if(gate.accept(r,s.token,now)) {
            s.ack=r.id;
            s.result=execute(r,now);
            if(s.result!=Done) gate.cancel();
        }
        if(returning) {
            uint32_t elapsed=now-departure;
            if(elapsed>=2200) {returning=false; elapsed=2200;}
            for(int i=0;i<2;++i)
                axis[i]=from[i]+(home[i]-from[i])*int32_t(elapsed)/2200;
        }
        if(gate.holding || returning) s.flags|=Moving;
        else s.flags&=~Moving;
        if(Civil::mayAutoSync(s.flags)) {
            Request automatic={};
            automatic.action=SyncGPS;
            execute(automatic,now);
        }
        if(autoTilt) {
            s.pitch=lroundf(105*sinf(now/1900.f));
            s.roll=lroundf(78*cosf(now/1400.f));
        }
        // Sample UTC epoch 2027-01-01 03:00. Advance the date at local midnight.
        int seconds=10800+int(now/1000)+s.offset*3600;
        int year=2027,month=1,day=1;
        if(seconds<0) {shiftDate(year,month,day,-1); seconds+=86400;}
        while(seconds>=86400) {shiftDate(year,month,day,1); seconds-=86400;}
        s.year=year%100; s.month=month; s.day=day;
        s.hour=seconds/3600; s.minute=seconds/60%60; s.second=seconds%60;
        if(s.flags&Synced) Civil::display(s,siteRule);
        s.page=++s.token%4;
        if(s.page==0) {s.a=withView(axis[0],(s.flags&Fix)?s.satellites+3:now/700); s.b=axis[1];}
        if(s.page==1) {
            if(s.flags&Fix) {s.a=latitude; s.b=longitude;}
            else savedSite(s,3858,-12149);
        }
        if(s.page==2) {s.a=axis[2]; s.b=axis[3];}
        if(s.page==3) setVersion(s,"SIM");
        s.crc=checksum(s);
        return s;
    }
};
}
