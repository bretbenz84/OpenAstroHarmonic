#pragma once
#include "DialProtocol.h"
namespace Dial {
// SAMD21G18A. Bootloader 0..1fff, resident 2000..1feff. No writes to either.
// Only aligned 256-byte erases and 64-byte writes in metadata or remote slot.
constexpr uint32_t meta=base-256, attempted=meta+64, confirmed=meta+128;
struct Record {uint32_t tag,size,id,check;};
static const Record& rec=*(const Record*)meta;
static uint32_t read32(uint32_t address){return *(volatile const uint32_t*)address;}
static bool command(uint16_t op) {
    NVMCTRL->CTRLA.reg=NVMCTRL_CTRLA_CMDEX_KEY|op;
    while(!NVMCTRL->INTFLAG.bit.READY){}
    return !(NVMCTRL->STATUS.reg & (NVMCTRL_STATUS_PROGE|NVMCTRL_STATUS_LOCKE|NVMCTRL_STATUS_NVME));
}
static bool flash(uint32_t addr,const void *src=nullptr) {
    if(addr<meta || addr>=base+limit || (addr&(src?63:255))) return false;
    uint32_t mask=__get_PRIMASK();
    __disable_irq();
    while(!NVMCTRL->INTFLAG.bit.READY){}
    uint32_t saved=NVMCTRL->CTRLB.reg;
    NVMCTRL->CTRLB.reg=saved|NVMCTRL_CTRLB_MANW|NVMCTRL_CTRLB_CACHEDIS;
    NVMCTRL->STATUS.reg=NVMCTRL_STATUS_PROGE|NVMCTRL_STATUS_LOCKE|NVMCTRL_STATUS_NVME;
    NVMCTRL->ADDR.reg=addr/2;
    bool ok;
    if(!src) ok=command(NVMCTRL_CTRLA_CMD_ER);
    else {
        ok=command(NVMCTRL_CTRLA_CMD_PBC);
        if(ok) {
            for(int i=0;i<16;i++) ((volatile uint32_t*)addr)[i]=((const uint32_t*)src)[i];
            NVMCTRL->ADDR.reg=addr/2;
            ok=command(NVMCTRL_CTRLA_CMD_WP);
        }
    }
    command(NVMCTRL_CTRLA_CMD_INVALL);
    NVMCTRL->CTRLB.reg=saved;
    __DSB(); __ISB();
    __set_PRIMASK(mask);
    if(src) return ok && !memcmp((const void*)addr,src,64);
    for(int i=0;i<256;i+=4) if(read32(addr+i)!=0xffffffffu) return false;
    return ok;
}
static bool mark(uint32_t addr,uint32_t a,uint32_t b=0,uint32_t c=0) {
    uint32_t buf[16]={a,b,c};
    buf[3]=crc32(buf,12);
    return flash(addr,buf);
}
#ifndef REMOTE_DIAL
// Enter the second image before Arduino initializes peripherals or interrupts.
// A failed trial cannot be selected again after a power cycle.
extern "C" void __real_SystemInit();
extern "C" void __wrap_SystemInit() {
    if(rec.tag==magic && rec.check==crc32(&rec,12) && rec.size>=4096 && rec.size<=limit &&
       vectorOK(read32(base),read32(base+4),rec.size) && crc32((const void*)base,rec.size)==rec.id &&
       (read32(confirmed)==magic || (read32(attempted)==0xffffffffu && mark(attempted,magic)))) {
        uint32_t pc=read32(base+4), sp=read32(base);
        SCB->VTOR=base;
        __DSB(); __ISB();
        asm volatile("msr msp, %0\n bx %1" :: "r"(sp),"r"(pc):"memory");
        __builtin_unreachable();
    }
    __real_SystemInit();
}
#endif
static Status report;
static Packet inboxPacket;
static volatile bool queued=false;
static uint32_t count=0,total=0,id=0,lastPacket=0;
static uint8_t state=FACTORY;
static void publish(uint8_t newState) {
    state=newState;
    Status s={0xd7,state,1,0,count,id,0};
    s.crc=crc32(&s,12);
    noInterrupts(); report=s; interrupts();
}
static void request(){Wire.write((const uint8_t*)&report,sizeof report);}
static void receive() {
    if(queued) {while(Wire.available()) Wire.read();return;}
    for(unsigned i=0;i<sizeof(Packet);i++) ((uint8_t*)&inboxPacket)[i]=Wire.read();
    __DMB(); queued=true;
}
static void startup() {
#ifdef REMOTE_DIAL
    if(read32(confirmed)!=magic && !mark(confirmed,magic)) NVIC_SystemReset();
    count=rec.size;id=rec.id;
    publish(ACTIVE);
#else
    publish(FACTORY);
#endif
}
static void process(const Packet& p) {
    if(p.tag!=0xd6 || p.crc!=crc32(&p,24)) return;
    lastPacket=millis();
#ifdef REMOTE_DIAL
    if(p.op==RECOVER && p.pos==magic && flash(meta)) NVIC_SystemReset();
#else
    static uint32_t page[16];
    if(p.op==BEGIN_IMAGE && p.pos>=4096 && p.pos<=limit) {
        if(!flash(meta)){publish(FAILED);return;}
        count=id=0;total=p.pos;publish(RECEIVING);
    } else if(p.op==DATA && state==RECEIVING && p.pos==count && count<total) {
        unsigned len=total-count<16?total-count:16;
        if(!(count%64)) memset(page,0xff,sizeof page);
        memcpy((uint8_t*)page+count%64,p.data,len);
        id=crc32(p.data,len,id);
        uint32_t addr=base+(count&~63u);
        count+=len;
        if((!(count%64) || count==total) &&
           ((!(addr%256) && !flash(addr)) || !flash(addr,page))) {publish(FAILED);return;}
        publish(RECEIVING);
    } else if(p.op==VERIFY && state==RECEIVING && count==total && p.pos==id) {
        publish(vectorOK(read32(base),read32(base+4),total) &&
                crc32((const void*)base,total)==id ? READY_IMAGE : FAILED);
    } else if(p.op==COMMIT && state==READY_IMAGE && p.pos==id) {
        if(mark(meta,magic,total,id)) NVIC_SystemReset();
        publish(FAILED);
    }
#endif
}
static void service() {
    if(queued) {
        noInterrupts(); Packet p=inboxPacket;queued=false;interrupts();
        process(p);
    }
    if((state==RECEIVING || state==READY_IMAGE || state==FAILED) && millis()-lastPacket>18000) {
        count=id=0;publish(FACTORY);
    }
    // Read-only USB diagnostics for bench checks.
    if(Serial.available() && Serial.read()=='?') {
        Serial.print("XIAOI2C1 ");Serial.print(state);Serial.print(' ');Serial.println(id,HEX);
    }
}
}
