// Inside OaeUsb. The sensor worker has relinquished the bus.
namespace ScreenRelay {
using namespace C3Link;
static Report reply;
static uint32_t rate=50000, lastRate=0, retries=0, elapsed=0;
static unsigned recent=0;
static bool setRate(uint32_t hz) {
    if(i2cSetClock(0,hz)!=ESP_OK) return false;
    rate=hz;
    return true;
}
static void lowerRate() {
    for(uint32_t hz=rate/2; hz>=50000; hz/=2)
        if(setRate(hz)) break;
}
static void stats() {
    Serial.printf("C3FAST,%lu,%lu,%lu#", (unsigned long)lastRate,
                  (unsigned long)retries,(unsigned long)elapsed);
}
static bool send(Op op,uint32_t pos=0,const uint8_t *p=nullptr,size_t n=0) {
    Packet msg={};
    msg.tag=0xC3;msg.op=op;msg.pos=pos;
    if(n) memcpy(msg.data,p,n);
    msg.crc=check(msg);
    return i2cWrite(0,address,(const uint8_t*)&msg,sizeof(msg),100)==ESP_OK;
}
static bool readStatus() {
    if(!send(Query)) return false;
    delay(rate==50000 ? 4 : 2);
    size_t n=0;
    Report sample{};
    if(i2cRead(0,address,(uint8_t*)&sample,sizeof(sample),100,&n)!=ESP_OK ||
       n!=sizeof(sample) || sample.tag!=0xC4 || sample.crc!=check(sample)) return false;
    reply=sample;
    return true;
}
static bool waitFor(State state,uint32_t pos,uint32_t ms) {
    const uint32_t start=millis();
    unsigned misses=0;
    do {
        if(readStatus()) {
            misses=0;
            if(reply.state==Failed) return false;
            if(reply.state==state && reply.pos==pos) return true;
            if(reply.state==Loading && reply.pos<pos) return false;
        }
        // A sector erase can briefly stall the slave task. Re-query before replay.
        else if(rate>50000 && ++misses>=4) return false;
        delay(8);
    } while(millis()-start<ms);
    return false;
}
static bool block(Op op,const uint8_t *p,uint32_t base,size_t len,State goal,uint32_t end) {
    // Resends use absolute offsets. The screen never writes a block twice.
    for(unsigned attempt=0;attempt<8;attempt++) {
        for(size_t i=0;i<len;i+=20) {
            if(!send(op,base+i,p+i,len-i>20?20:len-i)) break;
            if(rate==50000) delay(1);
            else delayMicroseconds(350);
        }
        // OTA_WITH_SEQUENTIAL_WRITES erases sectors on demand.
        const bool erase=op==Data && (!base || (base-1)/4096!=(end-1)/4096);
        delay(erase ? 16 : 3);
        if(waitFor(goal,end,goal==Verified?7500:1800)) {
            if(recent) --recent;
            return true;
        }
        if(reply.state==Failed) break;
        ++retries;
        // Tolerate an occasional flash erase. Two misses within 12 blocks
        // reduce the clock for the rest of this image, including this retry.
        if(rate>50000 && recent) { lowerRate(); recent=0; }
        else recent=12;
    }
    return false;
}
static const char* run(bool probe) {
    if(!readStatus() && !readStatus()) return "ERR,C3_LINK#";
    if(probe) {
        Serial.printf("C3,%u,%u,%u,%u,",reply.state,reply.slot,reply.error,reply.pos);
        for(auto b:reply.mac) Serial.printf("%02X",b);
        Serial.print(",");
        for(auto b:reply.id) Serial.printf("%02X",b);
        return "#";
    }
    if(reply.state!=Ready && reply.state!=Failed) return "ERR,C3_BUSY#";
    Serial.print("SWITCH460800#");Serial.flush();delay(25);
    Serial.updateBaudRate(460800);fastLink=true;
    if(!readLine() || strcmp(line,"!FAST")) return "ERR,SPEED#";
    Serial.print("HEADER#");
    if(!decode(108) || !authentic("OAEC3V01")) return "ERR,SIGNATURE#";
    const uint32_t size=word(frame+8);
    if(size<65536 || size>slotSize) return "ERR,SIZE#";
    if(!block(Header,frame,0,108,Loading,0)) return "ERR,C3_HEADER#";
    retries=recent=elapsed=0;
    if(!setRate(400000) && !setRate(200000)) setRate(100000);
    const uint32_t start=millis();
    for(uint32_t pos=0;pos<size;) {
        Serial.printf("NEXT,%u#",pos);
        size_t n=size-pos>chunk?chunk:size-pos;
        if(!decode(n+4) || word(frame)!=pos) return "ERR,FRAME#";
        if(!block(Data,frame+4,pos,n,pos+n==size?Verified:Loading,pos+n)) return "ERR,C3_DATA#";
        pos+=n;
    }
    elapsed=millis()-start;
    lastRate=rate;
    if(!setRate(50000)) return "ERR,C3_CLOCK#";
    Serial.print("VERIFIED#");
    if(!readLine() || strcmp(line,"!COMMIT") || !send(Commit,size)) return "ERR,C3_COMMIT#";
    // Hold the sensor lock across the C3 reboot. Wire.begin checks that
    // SDA/SCL are idle and can fail if it starts during a sensor transfer.
    delay(3200);
    return "REBOOT#";
}
static void handlePanel(bool probe) {
    if(trial || !correctBoard() || !parked() || !Gyro::beginDisplayUpdate()) {
        Serial.print("ERR,C3_NOT_IDLE#");return;
    }
    rate=50000; // beginDisplayUpdate initializes a dedicated 50 kHz session
    const char *msg=run(probe);
    if(rate!=50000) setRate(50000);
    if(!probe && fastLink && !strncmp(msg,"ERR,",4)) send(Abort);
    Gyro::endDisplayUpdate();
    Serial.print(msg);
    normalRate();
}
}
