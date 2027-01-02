#pragma once
#include "../../esp32/src/TouchLink.hpp"
#include "PanelPrefs.hpp"
#include "PanelText.hpp"

namespace Phone {
using namespace TouchLink;
constexpr uint8_t unitsMode=71, languageMode=72, unitsCapability=0x80;
// Keep BLE opcodes separate from the I2C action enum. Only expose panel keys.
inline uint8_t action(const PhoneData &f,const Status &s) {
    if(f.id==s.ack || s.token-f.challenge>24) return Idle;
    if(f.mode<=3) return f.allowed(s.token,s.flags) && !(f.mode!=1 && (s.flags&Fix)) ? PhoneSync : Idle;
    if(f.mode==32+Halt) return Halt;
    if(s.flags&(Moving|Remote)) return Idle;
    if(f.mode==32+TrackOff) return (s.flags&Tracking)?TrackOff:Idle;
    if(f.mode==32+ParkMount) return ParkMount;
    if(s.flags&Tracking) return Idle;
    switch(f.mode) {
        case 32+Mark: return Mark;
        case 32+ReturnHome: return ReturnHome;
        case 32+TrackOn: return TrackOn;
        case 32+SyncGPS: return (s.flags&Fix) && !(s.flags&Referenced)?SyncGPS:Idle;
        case 32+Calibrate: return (s.flags&LevelOK)?Calibrate:Idle;
        default: return f.mode>=32+RaMinus && f.mode<=32+AzPlus ? f.mode-32 : Idle;
    }
}
struct ParkReport {
    ParkState value=ParkUnknown;
    uint32_t token=0;
    uint8_t ack=0;
    ParkState update(const Status &s,uint8_t pages) {
        if(!(pages&1) || ack!=s.ack) value=ParkUnknown;
        ack=s.ack;
        if(s.page==0) { value=parkState(s.a); token=s.token; }
        if(s.token-token>8) value=ParkUnknown;
        // Never carry an earlier completion through motion or a fresh park.
        if(value==ParkComplete && (s.flags&(Moving|Tracking))) value=ParkUnknown;
        return value;
    }
};
inline bool change(PanelPrefs &p,uint8_t mode,int32_t value) {
    if(mode==unitsMode) {
        if(value!=0 && value!=1) return false;
        p.metric=value==1;
        return true;
    }
    if(mode==70) return p.setRadius(value);
    if(mode<64 || mode>69 || value<0) return false;
    const uint8_t count[]={3,4,3,3,2,2};
    int index=mode-64;
    if(value>=count[index]) return false;
    int shift=index<4?2*index:index+4;
    return p.load((p.pack()&~((index<4?3U:1U)<<shift)) | (uint32_t(value)<<shift));
}
}
