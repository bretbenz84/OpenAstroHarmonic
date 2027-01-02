#pragma once
#include "TouchLink.hpp"
#include "CivilTime.hpp"
#include "../Version.h"

// Included in Core.cpp after the GPS decoder. Only the mount loop owns motion.
namespace Panel {
using namespace TouchLink;
static Gate gate;
static uint32_t usbAt=0, lastPoll=0, token=0;
static bool desktopControl=false, usbSeen=false, referenced=false, synced=false, pending=false;
static uint8_t ack=0, result=Done, siteRule=0;

static bool busy() {
    return mount.isGuiding() || mount.isFindingHome() || mount.isSlewingRAorDEC()
        || mount.isRunningAZ() || mount.isRunningALT();
}
static bool remote() { return usbSeen && millis()-usbAt<2000U; }
// Input includes the colon but the serial reader has removed '#'. Mirror
// the parser's handling of spaces. Unknown command families claim control.
static bool preservesAutoSync(const char *raw) {
    char cmd[20];
    size_t n=0;
    for(;*raw;++raw) {
        if(*raw==' ') continue;
        if(n>=sizeof(cmd)-1) return false;
        cmd[n++]=*raw;
    }
    cmd[n]=0;
    if(!strncmp(cmd,":G",2) || !strncmp(cmd,":XG",3) || !strncmp(cmd,":XLG",4))
        return true;
    if(n==3 && cmd[0]==':' && cmd[1]=='g' && strchr("DHSEIBMVR",cmd[2]))
        return true;
    // Firmware confirmation and screen maintenance do not configure pointing or time.
    return !strcmp(cmd,":D") || !strcmp(cmd,":Fp") || !strcmp(cmd,":FB")
        || !strcmp(cmd,":XUF") || !strcmp(cmd,":XUT") || !strcmp(cmd,":XUP") || !strcmp(cmd,":XUI") || !strcmp(cmd,":XUC");
}
static const char *syncState() {
    if(synced) return "SYNCED#";
    if(desktopControl) return "DESKTOP#";
    if(referenced) return "HOME#";
    return "ARMED#";
}
static void serialActivity(const char *cmd) {
    if(!preservesAutoSync(cmd)) desktopControl=true;
    usbAt=millis();
    usbSeen=true;
    if(gate.holding) mount.panelStop();
    gate.cancel();
}
static bool hasFix() {
    auto date=gps.date;
    auto time=gps.time;
    return gps.location.isValid() && gps.location.age()<2500 &&
           gps.time.isValid() && gps.time.age()<2500 &&
           gps.date.isValid() && gps.date.age()<2500 && Civil::validDate(date.year(),date.month(),date.day()) &&
           time.hour()<24 && time.minute()<60 && time.second()<60;
}
static uint8_t execute(const Request &r,bool repeat,bool automatic=false) {
    if(r.action==Halt) { mount.panelStop(); return Done; }
#ifdef OAE_PHONE
    // Recheck at execution, even if tracking started after the C3 status sample.
    if(r.phone.mode>=32) {
        if(r.phone.mode!=32+r.action || r.phone.id!=r.id || token-r.phone.challenge>24) return Invalid;
        if(desktopControl || (r.action==SyncGPS && referenced)) return Busy;
        if(r.action==ParkMount && (mount.isAxisRunning(RA_STEPS) ||
           mount.isAxisRunning(DEC_STEPS) || mount.isParking())) return Busy;
        if(mount.isSlewingTRK() && r.action!=TrackOff && r.action!=ParkMount) return StopTracking;
    }
#endif
    if(remote() && !(automatic && r.action==SyncGPS && !desktopControl)) return Busy;
    if(busy() && !repeat) return Busy;
    if(r.action==TrackOff) { mount.stopSlewing(TRACKING); return Done; }
    if(mount.isSlewingTRK() && r.action!=ReturnHome && r.action!=ParkMount) return StopTracking;
#ifdef OAE_PHONE
    // Only the mount loop can commit a phone request. Never displace a saved
    // home reference or a desktop session, even after the USB timeout.
    if(r.action==PhoneSync) {
        const auto &f=r.phone;
        if(busy() || mount.isAxisRunning(RA_STEPS) || mount.isAxisRunning(DEC_STEPS)) return Busy;
        if(desktopControl || referenced || !f.allowed(token,0) || f.id!=r.id ||
           !Civil::validDate(2000+f.year,f.month,f.day)) return Invalid;
        // Location-only updates leave the current UTC instant and offset alone.
        if(f.mode!=1 && hasFix()) return Busy;
        if(f.mode==3) {
            mount.setLatitude(f.latitude/100000.0);
            mount.setLongitude(f.longitude/100000.0);
            siteRule=Civil::locate(f.latitude,f.longitude);
            synced=true;
            return Done;
        }
        int y=2000+f.year,m=f.month,d=f.day,minutes=f.hour*60+f.minute;
        int offset=mount.getLocalUtcOffset();
        if(f.mode==2) {
            siteRule=Civil::locate(f.latitude,f.longitude);
            offset=Civil::mountHours(Civil::at(siteRule,y,m,d,f.hour,f.minute));
            if(mount.getLocalUtcOffset()!=offset) mount.setLocalUtcOffset(offset);
        }
        Civil::shift(y,m,d,minutes,60*offset);
        mount.setLocalStartTime(DayTime(minutes/60,minutes%60,f.second));
        mount.setLocalStartDate(y,m,d);
        if(f.mode==2) {
            mount.setLatitude(f.latitude/100000.0);
            mount.setLongitude(f.longitude/100000.0);
            synced=true;
        }
        return Done;
    }
#endif
    if(jog(r.action)) {
        const StepperAxis axes[]={RA_STEPS,DEC_STEPS,ALTITUDE_STEPS,AZIMUTH_STEPS};
        unsigned i=(r.action-RaMinus)/2;
        // Never queue multiple increments. One segment remains bounded even
        // during blocking desktop commands or a stalled I2C transaction.
        long steps=jogSpan(i<2,r.rate);
        if(repeat && busy() && !mount.isAxisRunning(axes[i])) return Busy;
        mount.panelJog(axes[i],(r.action-RaMinus)%2?steps:-steps,i<2 && r.rate==2);
    } else if(r.action==SyncGPS) {
        if(!hasFix()) return NeedFix;
        // Copies avoid consuming TinyGPS++ update flags needed by desktop sync.
        auto date=gps.date;
        auto time=gps.time;
        auto site=gps.location;
        double lat=site.lat(),lon=site.lng();
        if(!isfinite(lat) || !isfinite(lon) || fabs(lat)>90 || fabs(lon)>180) return NeedFix;
        int y=date.year(),m=date.month(),d=date.day();
        siteRule=Civil::locate(lround(lat*100000),lround(lon*100000));
        int offset=Civil::mountHours(Civil::at(siteRule,y,m,d,time.hour(),time.minute()));
        if(mount.getLocalUtcOffset()!=offset) mount.setLocalUtcOffset(offset);
        int minutes=time.hour()*60+time.minute();
        Civil::shift(y,m,d,minutes,60*offset);
        mount.setLocalStartTime(DayTime(minutes/60,minutes%60,time.second()));
        mount.setLocalStartDate(y,m,d);
        mount.setLatitude(lat);
        mount.setLongitude(lon);
        synced=true;
        referenced=false;
    } else if(r.action==Calibrate) {
        auto a=Gyro::getCurrentAngles();
        if(!isfinite(a.pitchAngle) || !isfinite(a.rollAngle) ||
           fabsf(a.pitchAngle)>5 || fabsf(a.rollAngle)>5) return NeedLevel;
        mount.setPitchCalibrationAngle(a.pitchAngle);
        mount.setRollCalibrationAngle(a.rollAngle);
    } else if(r.action==Mark) {
        mount.setHome(false);
        referenced=true;
    // Use the native axis zero just like desktop Home and Park. Referenced
    // records an explicit Mark for sync protection, not a motion prerequisite.
    } else if(r.action==ReturnHome) mount.panelHome();
    else if(r.action==ParkMount) mount.park();
    else if(r.action==TrackOn) mount.startSlewing(TRACKING);
    else return Invalid;
    return Done;
}

static Status telemetry() {
    Status s={};
    s.tag=version; s.token=++token; s.ack=ack; s.result=result;
    auto a=Gyro::getCurrentAngles();
    float p=a.pitchAngle-mount.getPitchCalibrationAngle();
    float r=a.rollAngle-mount.getRollCalibrationAngle();
    if(isfinite(p) && isfinite(r) && fabsf(p)<=180 && fabsf(r)<=180) {
        s.flags|=LevelOK; s.pitch=lroundf(-100*p); s.roll=lroundf(-100*r);
    }
    if(gpsByteSeen && millis()-lastGpsByteMs<2500) s.flags|=Receiver;
    if(hasFix()) s.flags|=Fix;
    if(synced) s.flags|=Synced;
    if(referenced) s.flags|=Referenced;
    if(busy()) s.flags|=Moving;
    if(mount.isSlewingTRK()) s.flags|=Tracking;
    if(remote()) s.flags|=Remote;
#ifdef OAE_PHONE
    if(desktopControl) s.flags|=Remote;
    if(mount.isAxisRunning(RA_STEPS) || mount.isAxisRunning(DEC_STEPS)) s.flags|=Moving;
#endif
    s.satellites=gps.satellites.isValid() && gps.satellites.age()<3000 ? gps.satellites.value():255;
    auto t=mount.getLocalTime();
    auto date=mount.getLocalDate();
    s.hour=t.getHours(); s.minute=t.getMinutes(); s.second=t.getSeconds();
    s.year=date.year%100; s.month=date.month; s.day=date.day;
    s.offset=mount.getLocalUtcOffset();
    if(synced) Civil::display(s,siteRule);
    s.page=token%4;
    if(s.page==0) {
        int32_t age;
        const int count=gpsInView(age);
        s.a=withView(mount.currentRA().getTotalSeconds(),(s.flags&Receiver)?count:-1);
#ifdef OAE_PHONE
        const auto park=mount.isParking()?ParkingNow:
            (mount.panelParkComplete() && !(s.flags&(Moving|Tracking)))?ParkComplete:NotParked;
        s.a=withPark(s.a,park);
#endif
        s.b=lroundf((90-fabsf(mount.currentDEC().getTotalDegrees()))*(inNorthernHemisphere?3600:-3600));
    } else if(s.page==1 && (s.flags&Fix)) {
        auto site=gps.location; // Preserve TinyGPS++ isUpdated for desktop sync.
        s.a=lround(site.lat()*100000); s.b=lround(site.lng()*100000);
    } else if(s.page==1) {
        int16_t lat100,lon100;
        if(EEPROMStore::readSavedSite(lat100,lon100)) savedSite(s,lat100,lon100);
    } else if(s.page==2) {
        s.a=mount.getCurrentStepperPosition(ALTITUDE_STEPS);
        s.b=mount.getCurrentStepperPosition(AZIMUTH_STEPS);
    }
    if(s.page==3) setVersion(s,VERSION);
    s.crc=checksum(s);
    return s;
}
static void tick() {
    uint32_t now=millis();
    if(gate.expired(now)) {
        mount.panelStop();
        gate.cancel();
        result=Busy;
    }
    if(now-lastPoll<50) return;
    if(pending && now-lastPoll<90) {
        Request r={};
        bool held=gate.holding;
        // The worker may still be completing a panel write/read pair at 50 ms.
        // Keep the current token outstanding without blocking other loop work.
        if(!Gyro::takePanel(r)) return;
        if(gate.accept(r,token,now)) {
            ack=r.id; result=execute(r,held);
            if(result!=Done) gate.cancel();
        } else if(held && !gate.holding) mount.panelStop();
    }
    // Leave desktop-controlled sessions alone even after the USB lock expires.
    // Run once per boot, independently of whether the panel is connected.
    if(!synced && !desktopControl && !referenced && !gate.holding && hasFix() &&
       !busy() && !mount.isSlewingTRK()) {
        Request automatic={};
        automatic.action=SyncGPS;
        execute(automatic,false,true);
    }
    auto s=telemetry();
    lastPoll=millis();
    Gyro::postPanel(s);
    pending=true;
}
}
