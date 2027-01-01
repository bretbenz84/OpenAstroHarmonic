#pragma once
#include <stdint.h>

struct PanelPrefs {
    uint8_t brightness=1, dim=1, sleep=2, rate=2;
    bool twelveHour=false, trackingSleep=true;

    // One NVS key, with a schema tag. Ignore corrupt or newer layouts.
    uint32_t pack() const {
        return 0x4f410400U | brightness | (dim<<2) | (sleep<<4) | (rate<<6)
               | (uint32_t(twelveHour)<<8) | (uint32_t(trackingSleep)<<9);
    }
    bool load(uint32_t word) {
        if((word & 0xfffffc00U)!=0x4f410400U || (word&3)==3 ||
           ((word>>4)&3)==3 || ((word>>6)&3)==3) return false;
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
