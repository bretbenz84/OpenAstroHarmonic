#pragma once
#include <stdint.h>
namespace LevelLink {
constexpr uint8_t address=0x42, length=8;
struct Frame {
    uint8_t bytes[length];
    uint8_t check() const {
        uint8_t c=0;
        for (int i=0;i<7;i++) {
            c ^= bytes[i];
            for(int j=0;j<8;j++) c=(c&128) ? (c<<1)^7 : c<<1;
        }
        return c;
    }
    void set(bool valid, int16_t pitch, int16_t roll, bool motion=false) {
        bytes[0]=0xA7; bytes[1]=1; bytes[2]=(valid?1:0)|(motion?2:0);
        bytes[3]=pitch; bytes[4]=uint16_t(pitch)>>8;
        bytes[5]=roll; bytes[6]=uint16_t(roll)>>8;
        bytes[7]=check();
    }
    bool intact() const {
        return bytes[0]==0xA7 && bytes[1]==1 && bytes[2]<=3 && bytes[7]==check();
    }
    int16_t pitch() const {return int16_t(bytes[3]|(uint16_t(bytes[4])<<8));}
    int16_t roll() const {return int16_t(bytes[5]|(uint16_t(bytes[6])<<8));}
};
}
