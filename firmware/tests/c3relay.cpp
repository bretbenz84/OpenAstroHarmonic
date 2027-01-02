// Host-side relay test. Simulate a C3 that ignores repeated absolute offsets.
#include <cassert>
#include <cstdio>
#include "../esp32/src/C3Link.hpp"
using namespace C3Link;
constexpr int ESP_OK=0;
uint32_t now,clockHz,limit,pos;
bool corrupt,fail;
uint32_t millis(){return now;}
void delay(unsigned ms){now+=ms;}
void delayMicroseconds(unsigned){}
int i2cSetClock(int,uint32_t hz){clockHz=hz;return ESP_OK;}
int i2cWrite(int,int,const uint8_t *buf,size_t len,int){
    Packet p{};
    assert(len==sizeof p);
    memcpy(&p,buf,len);
    assert(check(p)==p.crc);
    if(p.op==Data && p.pos==pos && pos<chunk) pos+=20;
    return ESP_OK;
}
int i2cRead(int,int,uint8_t *buf,size_t len,int,size_t *n){
    Report r{};
    r.tag=0xc4;r.state=fail?Failed:Loading;r.pos=pos==chunk?chunk:0;
    r.crc=check(r);
    if(clockHz>limit || corrupt){r.state=Failed;r.crc^=1;corrupt=false;}
    assert(len==sizeof r);
    memcpy(buf,&r,len);*n=len;
    return ESP_OK;
}
struct {void printf(const char*,...){} void print(const char*){}
void flush(){} void updateBaudRate(int){} } Serial;
namespace Gyro {bool beginDisplayUpdate(){return true;} void endDisplayUpdate(){}}
bool trial,fastLink;
bool parked(){return false;}
bool correctBoard(){return true;}
void normalRate(){}
bool authentic(const char*){return false;}
bool readLine(){return false;}
bool decode(size_t){return false;}
uint32_t word(uint8_t*){return 0;}
char line[16];
uint8_t frame[196];
constexpr unsigned slotSize=0x140000;
#include "../esp32/src/C3Relay.hpp"
int main(){
    using namespace ScreenRelay;
    handlePanel(true); stats();
    for(limit=400000;limit>=50000;limit/=2){
        pos=recent=retries=0;
        assert(setRate(400000));
        assert(block(Data,frame,0,chunk,Loading,chunk));
        assert(rate==limit && pos==chunk);
        printf("PASS %u Hz, %u retries\n",rate,retries);
    }
    limit=400000;pos=recent=retries=0;corrupt=true;
    assert(setRate(400000) && block(Data,frame,0,chunk,Loading,chunk));
    assert(rate==400000 && retries==0);
    fail=true;
    assert(!block(Data,frame,0,chunk,Loading,chunk));
    fail=false;limit=0;
    assert(!block(Data,frame,0,chunk,Loading,chunk));
    puts("PASS transient CRC, terminal failure and disconnected bus");
}
