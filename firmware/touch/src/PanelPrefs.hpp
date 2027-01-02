#pragma once
#include <stdint.h>

struct PanelPrefs {
    uint8_t brightness=1, dim=1, sleep=2, rate=2;
    bool twelveHour=false, trackingSleep=true;

    // Horizontal radius in tenths of a millimeter. Unit changes preserve length.
    uint16_t radius=4826;
    bool metric=false;
    uint16_t radiusWord() const { return radius | (metric?0x8000:0); }
    bool setRadius(int32_t value) {
        if(value<0 || value>65535 || (value&0x7fff)==0) return false;
        radius=value&0x7fff;
        metric=value&0x8000;
        return true;
    }
    void stepRadius(int step) {
        // Whole/tenth inches or tens/single millimeters.
        int next=int(radius)+step*10;
        if(!metric) {
            // Round the target, not each increment, so ten 0.1 in taps add one inch.
            int hundredths=(int(radius)*100+127)/254+step*10;
            next=(hundredths*254+50)/100;
        }
        if(next>0 && next<=32767) radius=next;
    }
    float length() const { return radius/(metric?10.f:254.f); }
    float lift(int correction) const {
        return length()*0.01745329252f*(correction<0?-correction:correction)/100000.f;
    }

    // One NVS key, with a schema tag. Ignore corrupt or newer layouts.
    uint32_t pack() const {
        return 0x54000000U | (uint32_t(radiusWord())<<10) | brightness | (dim<<2) | (sleep<<4) | (rate<<6)
               | (uint32_t(twelveHour)<<8) | (uint32_t(trackingSleep)<<9);
    }
    bool load(uint32_t word) {
        if((word&3)==3 ||
           ((word>>4)&3)==3 || ((word>>6)&3)==3) return false;
        bool legacy=(word&0xfffffc00U)==0x4f410400U;
        if(!legacy && (word&0xfc000000U)!=0x54000000U) return false;
        if(!setRadius(legacy?4826:((word>>10)&0xffff))) return false;
        brightness=word&3; dim=(word>>2)&3; sleep=(word>>4)&3;
        rate=(word>>6)&3; twelveHour=word&256; trackingSleep=word&512;
        return true;
    }

    enum Power { Awake, Dimmed, Asleep };
    Power power(uint32_t idle,bool tracking) const {
        static const uint32_t dimDelay[]={30000,60000,300000,0};
        static const uint32_t sleepDelay[]={300000,900000,0};
        if((tracking && trackingSleep && idle>=30000) ||
           (sleepDelay[sleep] && idle>=sleepDelay[sleep])) return Asleep;
        if(dimDelay[dim] && idle>=dimDelay[dim]) return Dimmed;
        return Awake;
    }
};
