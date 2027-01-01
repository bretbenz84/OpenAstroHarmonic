#pragma once
#include "TouchLink.hpp"
#include "ZoneLabels.hpp"
#include "ZoneData.hpp"

namespace Civil {
inline int32_t deltaValue(const uint8_t *&ptr) {
    uint32_t value=0;
    unsigned shift=0;
    uint8_t part;
    do {
        part=*ptr++;
        value|=uint32_t(part&127)<<shift;
        shift+=7;
    } while(part&128);
    return (value&1)?-int32_t(value/2)-1:int32_t(value/2);
}

// GPS and vertices use integer coordinates. Keep the GPS precision at
// the crossing test, using 64-bit products even at the date line.
inline bool contains(const Ring &ring,int32_t lat,int32_t lon) {
    if(lat<ring.south*100 || lat>ring.north*100 ||
       lon<ring.west*100 || lon>ring.east*100) return false;
    const uint8_t *ptr=points+ring.start;
    int32_t x=deltaValue(ptr)*100,y=deltaValue(ptr)*100;
    const int32_t firstX=x,firstY=y;
    bool inside=false;
    for(int i=1;i<=ring.count;++i) {
        int32_t u=i==ring.count?firstX:x+deltaValue(ptr)*100;
        int32_t v=i==ring.count?firstY:y+deltaValue(ptr)*100;
        if((y>lat)!=(v>lat)) {
            int64_t a=int64_t(lon-x)*(v-y), b=int64_t(u-x)*(lat-y);
            if(v>y?a<b:a>b) inside=!inside;
        }
        x=u; y=v;
    }
    return inside;
}
// Only called at sync. Holes belong to the preceding exterior.
inline uint8_t lookup(int32_t lat,int32_t lon) {
    uint8_t found=0;
    for(const Ring &ring:rings) {
        if(!ring.hole) {
            if(found) return found;
            if(contains(ring,lat,lon)) found=ring.rule;
        } else if(found && contains(ring,lat,lon)) found=0;
    }
    return found;
}

// Simplifying adjacent coastlines can leave sub-kilometre gaps. Only
// extend a zone into a gap when all nearby land samples agree.
inline uint8_t locate(int32_t lat,int32_t lon) {
    uint8_t rule=lookup(lat,lon);
    if(rule) return rule;
    const int32_t around[][2]={{500,0},{-500,0},{0,500},{0,-500}};
    for(const auto &p:around) {
        uint8_t other=lookup(lat+p[0],lon+p[1]);
        if(other && rule && rule!=other) return 0;
        if(other) rule=other;
    }
    return rule;
}

inline bool validDate(int year,int month,int day) {
    static const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return year>=2020 && year<=2099 && month>=1 && month<=12 && day>=1 &&
        day<=days[month-1]+(month==2 && year%4==0);
}
// Date and time are UTC, so the repeated hour at fall-back is unambiguous.
inline uint8_t at(uint8_t rule,int year,int month,int day,int hour,int minute) {
    if(!rule || year>2050 || !validDate(year,month,day)) return 0;
    static const int before[]={0,31,59,90,120,151,181,212,243,273,304,334};
    int years=year-2020;
    int days=365*years+(years+3)/4+before[month-1]+(month>2 && year%4==0)+day-1;
    uint32_t stamp=(days*24+hour)*60+minute;
    int lo=starts[rule],hi=starts[rule+1];
    while(hi-lo>1) {
        int mid=(lo+hi)/2;
        if(changes[mid].minute<=stamp) lo=mid;
        else hi=mid;
    }
    return changes[lo].label;
}
inline int mountHours(uint8_t label) {
    int mins=labels[label].minutes;
    return mins%60==0?mins/60:0;
}
inline void shift(int &y,int &m,int &d,int &minutes,int amount) {
    minutes+=amount;
    if(minutes<0) { TouchLink::shiftDate(y,m,d,-1); minutes+=1440; }
    if(minutes>=1440) { TouchLink::shiftDate(y,m,d,1); minutes-=1440; }
}
// Re-evaluate at the current UTC minute even after GPS loss. The raw
// mount clock and its offset stay paired throughout a tracking session.
inline void display(TouchLink::Status &s,uint8_t rule) {
    int y=2000+s.year,m=s.month,d=s.day,minutes=s.hour*60+s.minute;
    shift(y,m,d,minutes,-60*s.offset);
    s.zone=at(rule,y,m,d,minutes/60,minutes%60);
    shift(y,m,d,minutes,labels[s.zone].minutes);
    s.year=y%100; s.month=m; s.day=d;
    s.hour=minutes/60; s.minute=minutes%60;
}
inline bool mayAutoSync(uint8_t flags) {
    using namespace TouchLink;
    return (flags&Fix) && !(flags&(Synced|Referenced|Moving|Tracking|Remote));
}
}
