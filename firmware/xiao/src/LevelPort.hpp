#pragma once
// XIAO SAMD21 D4/D5. No polling inside the interrupt. In particular,
// a missing STOP must never prevent screen refresh or the next address.
namespace LevelPort {
static uint8_t rx[sizeof(Dial::Packet)], tx[sizeof(Dial::Status)];
static uint8_t used=0, sent=0;
static bool receiving=false;
static void finish() {
    if(receiving && used==LevelLink::length) {
        LevelLink::Frame f;
        memcpy(f.bytes,rx,sizeof f.bytes);
        if(f.intact()) {
            for(unsigned i=0;i<sizeof f.bytes;i++) inbox[i]=rx[i];
            __DMB();
            pending=true;
        }
    } else if(receiving && used==sizeof(Dial::Packet) && !Dial::queued) {
        // Dial::process checks the packet CRC in the main loop before acting.
        memcpy(&Dial::inboxPacket,rx,used);
        __DMB();
        Dial::queued=true;
    }
    receiving=false;
    used=0;
}
static void begin() {
    static_assert(PIN_WIRE_SDA==4 && PIN_WIRE_SCL==5,"XIAO bus pins changed");
    sercom2.initSlaveWIRE(LevelLink::address,false);
    sercom2.enableWIRE();
    pinPeripheral(PIN_WIRE_SDA,g_APinDescription[PIN_WIRE_SDA].ulPinType);
    pinPeripheral(PIN_WIRE_SCL,g_APinDescription[PIN_WIRE_SCL].ulPinType);
}
}
extern "C" void SERCOM2_Handler() {
    using namespace LevelPort;
    auto &bus=SERCOM2->I2CS;
    const uint8_t flags=bus.INTFLAG.reg;
    if(flags & SERCOM_I2CS_INTFLAG_ERROR) {
        receiving=false;
        bus.STATUS.reg=SERCOM_I2CS_STATUS_BUSERR|SERCOM_I2CS_STATUS_COLL;
        bus.INTFLAG.reg=SERCOM_I2CS_INTFLAG_ERROR;
    }
    if(flags & SERCOM_I2CS_INTFLAG_PREC) {
        bus.INTFLAG.reg=SERCOM_I2CS_INTFLAG_PREC;
        finish();
    }
    if(flags & SERCOM_I2CS_INTFLAG_AMATCH) {
        // Start a clean frame even if a previous transfer ended mid-byte.
        used=sent=0;
        receiving=!bus.STATUS.bit.DIR;
        if(!receiving) memcpy(tx,&Dial::report,sizeof tx);
        bus.CTRLB.reg=SERCOM_I2CS_CTRLB_CMD(3);
    } else if(flags & SERCOM_I2CS_INTFLAG_DRDY) {
        if(bus.STATUS.bit.DIR) {
            if(sent && bus.STATUS.bit.RXNACK) {
                bus.CTRLB.reg=SERCOM_I2CS_CTRLB_CMD(2);
            } else {
                bus.DATA.reg=sent<sizeof tx?tx[sent++]:0xff;
            }
        } else {
            const uint8_t data=bus.DATA.reg;
            if(receiving && used<sizeof rx) rx[used++]=data;
            else receiving=false;
            bus.CTRLB.reg=SERCOM_I2CS_CTRLB_CMD(3) |
                (receiving?0:SERCOM_I2CS_CTRLB_ACKACT);
        }
    }
}
