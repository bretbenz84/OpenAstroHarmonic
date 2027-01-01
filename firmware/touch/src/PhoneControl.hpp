#pragma once
#include "../../esp32/src/TouchLink.hpp"
#include "PanelPrefs.hpp"

namespace Phone {
using namespace TouchLink;
// Keep BLE opcodes separate from the I2C action enum. Only expose panel keys.
inline uint8_t action(const PhoneData &f,const Status &s) {
    if(f.id==s.ack || s.token-f.challenge>24) return Idle;
    if(f.mode<=3) return f.allowed(s.token,s.flags) && !(f.mode!=1 && (s.flags&Fix)) ? PhoneSync : Idle;
    if(f.mode==32+Halt) return Halt;
    if(s.flags&(Moving|Remote)) return Idle;
    if(f.mode==32+TrackOff) return (s.flags&Tracking)?TrackOff:Idle;
    if(s.flags&Tracking) return Idle;
    switch(f.mode) {
        case 32+Mark: return Mark;
        case 32+ReturnHome: return (s.flags&Referenced)?ReturnHome:Idle;
        case 32+TrackOn: return TrackOn;
        case 32+SyncGPS: return (s.flags&Fix) && !(s.flags&Referenced)?SyncGPS:Idle;
        case 32+Calibrate: return (s.flags&LevelOK)?Calibrate:Idle;
        default: return f.mode>=32+RaMinus && f.mode<=32+AzPlus ? f.mode-32 : Idle;
    }
}
inline bool change(PanelPrefs &p,uint8_t mode,int32_t value) {
    if(mode<64 || mode>69 || value<0) return false;
    const uint8_t count[]={3,4,3,3,2,2};
    int index=mode-64;
    if(value>=count[index]) return false;
    int shift=index<4?2*index:index+4;
    return p.load((p.pack()&~((index<4?3U:1U)<<shift)) | (uint32_t(value)<<shift));
}
}
