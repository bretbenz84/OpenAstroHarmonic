// Included inside OaeUsb. Blocks the normal main-loop level writer during maintenance.
namespace Relay {
using namespace Dial;
static Status st;
static bool status() {
    size_t n=0;
    return i2cRead(0,0x42,(uint8_t*)&st,sizeof st,60,&n)==ESP_OK &&
        n==sizeof st && st.tag==0xd7 && st.version==1 && st.crc==crc32(&st,12);
}
static bool waitFor(uint8_t state,uint32_t pos,uint32_t id,uint32_t timeout) {
    uint32_t start=millis();
    do {
        delay(state==RECEIVING?4:25);
        if(status() && st.state==state && st.pos==pos && st.id==id) return true;
    } while(millis()-start<timeout);
    return false;
}
static bool send(uint8_t op,uint32_t pos,const uint8_t* data=nullptr,uint32_t n=0) {
    Packet p={};
    p.tag=0xd6; p.op=op; p.pos=pos;
    if(n) memcpy(p.data,data,n);
    p.crc=crc32(&p,24);
    return i2cWrite(0,0x42,(const uint8_t*)&p,sizeof p,100)==ESP_OK;
}
static bool transfer(uint32_t size,mbedtls_sha256_context& sha,uint32_t& id) {
    if(!status()) return false;
    if(st.state==ACTIVE && (!send(RECOVER,magic) || !waitFor(FACTORY,0,0,6000))) return false;
    if(!send(BEGIN_IMAGE,size) || !waitFor(RECEIVING,0,0,700)) return false;
    for(uint32_t pos=0;pos<size;) {
        Serial.printf("NEXT,%u#",pos);
        uint32_t n=size-pos;
        if(n>192) n=192;
        if(!decode(n+4) || word(frame)!=pos ||
           (!pos && !vectorOK(word(frame+4),word(frame+8),size)) ||
           mbedtls_sha256_update_ret(&sha,frame+4,n)) return false;
        for(uint32_t i=0;i<n;i+=16) {
            uint32_t len=n-i>16?16:n-i;
            id=crc32(frame+4+i,len,id);
            if(!send(DATA,pos+i,frame+4+i,len) || !waitFor(RECEIVING,pos+i+len,id,500)) return false;
        }
        pos+=n;
    }
    return true;
}
static const char* run() {
    if(trial || !correctBoard() || !parked() || !status()) return "ERR,DIAL#";
    Serial.print("HEADER#");
    if(!decode(108) || !authentic("XIAOI2C1")) return "ERR,SIGNATURE#";
    uint32_t size=word(frame+8),id=0;
    if(size<4096 || size>limit || !parked()) return "ERR,BOUNDS#";
    uint8_t expected[32],digest[32];
    memcpy(expected,frame+12,32);
    mbedtls_sha256_context sha;
    mbedtls_sha256_init(&sha);
    bool ok=!mbedtls_sha256_starts_ret(&sha,0) && transfer(size,sha,id) &&
        !mbedtls_sha256_finish_ret(&sha,digest) && !memcmp(expected,digest,32);
    mbedtls_sha256_free(&sha);
    if(!ok || !send(VERIFY,id) || !waitFor(READY_IMAGE,size,id,2500)) return "ERR,DIAL_VERIFY#";
    Serial.print("VERIFIED#");
    if(!readLine() || strcmp(line,"!COMMIT") || !parked()) return "ERR,CANCEL#";
    if(!send(COMMIT,id) || !waitFor(ACTIVE,size,id,8000)) return "ERR,DIAL_BOOT#";
    Serial.printf("DISPLAY,%08X#",id);
    return "";
}
}
