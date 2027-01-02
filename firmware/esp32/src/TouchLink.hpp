#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>

// Both targets are little endian. No native pointers, enums or bools on the wire.
namespace TouchLink {
#ifdef OAE_PHONE
constexpr uint8_t address = 0x43, version = 0xB4;
struct __attribute__((packed)) PhoneData {
    uint8_t mode, id;
    uint32_t challenge;
    int32_t latitude, longitude;
    uint8_t year, month, day, hour, minute, second;
    bool allowed(uint32_t token,uint8_t flags) const;
};
static_assert(sizeof(PhoneData)==20,"BLE write");
#else
constexpr uint8_t address = 0x43, version = 0xB3;
#endif
enum Action : uint8_t {
    Idle, Halt, Mark, ReturnHome, ParkMount, TrackOn, TrackOff, SyncGPS, Calibrate,
    RaMinus, RaPlus, DecMinus, DecPlus, AltMinus, AltPlus, AzMinus, AzPlus
#ifdef OAE_PHONE
    , PhoneSync
#endif
};
enum Flag : uint8_t {
    LevelOK=1, Receiver=2, Fix=4, Synced=8, Referenced=16, Moving=32, Tracking=64, Remote=128
};
enum Result : uint8_t { Done, Busy, NeedHome, NeedFix, NeedLevel, Invalid, StopTracking };
struct __attribute__((packed)) Status {
    uint32_t token;
    uint8_t tag, ack, result, flags;
    int16_t pitch, roll;
    uint8_t hour, minute, second, day, month, year, satellites;
    int8_t offset; // mount clock offset in whole hours
    uint8_t zone; // civil label for synced date/time, 0 for UTC fallback
    // Rotate between equatorial coordinates, GPS site and adjustment counts.
    uint8_t page;
    int32_t a, b;
    uint8_t crc;
};
// Page 0 RA is seconds in [0,86400). Keep the low 17 bits for RA and
// tag the optional GSV count above them. Older panels ignore this word.
inline int32_t withView(int32_t ra,int count) {
    if(ra<0 || ra>=86400 || count<0 || count>=255) return ra;
    return int32_t(0x56000000U | (uint32_t(count)<<17) | uint32_t(ra));
}
// B4 page 0 leaves 7 tag bits above RA and satellite count. Legacy
// 0x56 means no park telemetry. A count of 255 means no fresh GSV.
enum ParkState : uint8_t { ParkUnknown=0, NotParked=1, ParkingNow=2, ParkComplete=3 };
inline ParkState parkState(int32_t word) {
    const uint32_t tag=uint32_t(word)>>25;
    return tag>=44 && tag<=46 ? ParkState(tag-43) : ParkUnknown;
}
inline uint8_t viewCount(int32_t word) {
    uint32_t v=uint32_t(word);
    return (v>>25)==43 || parkState(word)!=ParkUnknown ? uint8_t(v>>17) : 255;
}
inline int32_t withPark(int32_t word,ParkState state) {
    return int32_t(((43U+state)<<25) | (uint32_t(viewCount(word))<<17) |
                   (uint32_t(word)&0x1ffffU));
}
// Page 1 with Fix uses signed 1e-5 degrees. Without Fix, send the
// saved hundredths, biasing latitude so legacy (0,0) means no site.
// Older panels ignore all page 1 packets without Fix.
inline void savedSite(Status &s,int16_t lat100,int16_t lon100) {
    s.a=lat100+9001;
    s.b=lon100;
}
struct Site {
    enum Source { Empty, MountSite, GPS } source=Empty;
    int32_t lat=0,lon=0;
    void update(const Status &s) {
        if(s.page!=1) return;
        if(s.flags&Fix) {
            if(s.a< -9000000 || s.a>9000000 || s.b< -18000000 || s.b>18000000) return;
            lat=s.a; lon=s.b; source=GPS;
        } else if(source!=GPS) {
            if(s.a<1 || s.a>18001 || s.b< -18000 || s.b>18000) {
                source=Empty;
                return;
            }
            lat=(s.a-9001)*1000; lon=s.b*1000; source=MountSite;
        }
    }
};
// Page 3 carries the mount version digits in the two payload words.
inline void setVersion(Status &s,const char *text) {
    if(*text=='V') ++text;
    char value[8]={};
    for(size_t i=0;i<sizeof(value) && text[i];++i) value[i]=text[i];
    memcpy(&s.a,value,4);
    memcpy(&s.b,value+4,4);
}
// Allow 125 ms for renewed targets, plus room to decelerate to a stop.
// Start with a short move. Only fresh requests at speed extend the runout.
inline long coarseSpan(float speed,float limit,float accel) {
    if (limit<=0 || accel<=0) return 0;
    const float t=0.125f;
    float v=speed<0?-speed:speed;
    if(v>limit) v=limit;
    float next=v+accel*t;
    if(next>limit) next=limit;
    return long(next*t + next*next/(2*accel))+1;
}
inline int jogSpan(bool equatorial,uint8_t rate) {
    static const int spans[2][3]={{2,5,10},{6,20,48}};
    return rate<3?spans[equatorial][rate]:0;
}
struct __attribute__((packed)) Request {
    uint32_t token;
    uint8_t tag, id, action, rate;
    int8_t reserved;
#ifdef OAE_PHONE
    PhoneData phone;
#endif
    uint8_t crc;
};
#ifdef OAE_PHONE
inline bool PhoneData::allowed(uint32_t token,uint8_t flags) const {
    return !(flags&(Tracking|Moving|Remote|Referenced)) && token-challenge<=24 &&
        (mode>=1 && mode<=3) && latitude>=-9000000 && latitude<=9000000 &&
        longitude>=-18000000 && longitude<=18000000 &&
        hour<24 && minute<60 && second<60 && year>=20 && year<=99;
}
static_assert(sizeof(Status)==31 && sizeof(Request)==30,"Phone protocol layout");
constexpr uint8_t lastAction=PhoneSync;
#else
constexpr uint8_t lastAction=AzPlus;
static_assert(sizeof(Status)==31 && sizeof(Request)==10,"Touch protocol layout");
#endif
template<class T> uint8_t checksum(const T &packet) {
    const uint8_t *bytes=reinterpret_cast<const uint8_t*>(&packet);
    uint8_t c=0;
    for (size_t i=0;i<sizeof(T)-1;++i) {
        c^=bytes[i];
        for(int bit=0;bit<8;++bit) c=(c&128)?(c<<1)^7:c<<1;
    }
    return c;
}
template<class T> bool valid(const T &packet) {
    return packet.tag==version && packet.crc==checksum(packet);
}
inline bool jog(uint8_t action) { return action>=RaMinus && action<=AzPlus; }

// A fresh idle exchange arms one gesture. Repeating a held command cannot
// repeat one-shot actions. A stale response cannot renew the motion lease.
struct Gate {
    bool armed=false, holding=false;
    uint8_t id=0, action=Idle, rate=0;
    uint32_t renewed=0, started=0;
    void cancel() { armed=holding=false; }
    bool expired(uint32_t now) const {
        return holding && (now-renewed>=220 || now-started>=10000);
    }
    bool accept(const Request &r,uint32_t expected,uint32_t now) {
        if (!valid(r) || r.token!=expected || r.action>lastAction || r.rate>2 ||
            r.reserved!=0) return false;
        if (r.action==Idle) { holding=false; armed=true; return false; }
        if (r.action==Halt) { cancel(); return true; }
        if (holding && !expired(now) && r.id==id && r.action==action && r.rate==rate) {
            renewed=now;
            return true;
        }
        if (!armed || holding) return false;
        armed=false;
        id=r.id; action=r.action; rate=r.rate;
        holding=jog(action);
        started=renewed=now;
        return true;
    }
};
}

namespace TouchLink {
// Shift a civil date by one day when the UTC and local clocks straddle midnight.
inline void shiftDate(int &year,int &month,int &day,int delta) {
    if (!delta || month<1 || month>12) return;
    static const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    day+=delta;
    if (day==0 && --month==0) { month=12; --year; }
    int last=days[month-1]+(month==2 && year%4==0 && (year%100!=0 || year%400==0));
    if(day==0) day=last;
    else if(day>last) { day=1; if(++month==13) {month=1; ++year;} }
}
}
