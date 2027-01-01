#pragma once
#include <NimBLEDevice.h>
#include "TouchLink.hpp"
#include "ZoneLabels.hpp"

namespace Phone {
using namespace TouchLink;
static NimBLECharacteristic *status;
static NimBLEServer *server;
static uint32_t pin;
static portMUX_TYPE lock=portMUX_INITIALIZER_UNLOCKED;
static PhoneData queued={};
static bool enabled=false, pending=false;
static uint32_t queuedAt;
struct __attribute__((packed)) Report {
    uint8_t protocol,flags;
    uint32_t token;
    uint8_t ack,result;
    int16_t pitch,roll;
    uint8_t satellites,hour,minute,second;
    int16_t offsetMinutes;
    uint8_t month,day;
};
static_assert(sizeof(Report)==20,"BLE status");

struct Writer: NimBLECharacteristicCallbacks {
    void onWrite(NimBLECharacteristic *c) override {
        auto bytes=c->getValue();
        if(bytes.size()!=sizeof(PhoneData)) return;
        portENTER_CRITICAL(&lock);
        if(enabled && !pending) {
            memcpy(&queued,bytes.data(),sizeof queued);
            queuedAt=millis();
            pending=true;
        }
        portEXIT_CRITICAL(&lock);
    }
};
static void begin() {
    constexpr char name[]="OpenAstroWedgePA";
    NimBLEDevice::init(name);
    NimBLEDevice::setSecurityAuth(true,true,true);
    NimBLEDevice::setSecurityIOCap(BLE_HS_IO_DISPLAY_ONLY);
    server=NimBLEDevice::createServer();
    server->advertiseOnDisconnect(false);
    auto svc=server->createService("94db7a00-eb23-440c-a312-32af1aca3600");
    status=svc->createCharacteristic("94db7a01-eb23-440c-a312-32af1aca3600",
        NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::READ_ENC | NIMBLE_PROPERTY::READ_AUTHEN,20);
    auto write=svc->createCharacteristic("94db7a02-eb23-440c-a312-32af1aca3600",
        NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_ENC | NIMBLE_PROPERTY::WRITE_AUTHEN,20);
    write->setCallbacks(new Writer());
    svc->start();
    auto adv=NimBLEDevice::getAdvertising();
    // The 128-bit service plus flags and the full name exceed 31 bytes.
    // Keep the service in the primary packet for filtered iPhone scans.
    NimBLEAdvertisementData primary, response;
    primary.setFlags(BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP);
    primary.setCompleteServices(svc->getUUID());
    response.setName(name);
    adv->setAdvertisementData(primary);
    adv->setScanResponseData(response);
}
// Called only from the panel loop. Leaving About ends the setup session.
static bool tick(bool open,const TouchLink::Status &s,PhoneData &out) {
    if(!open && !enabled) return false;
    if(!server) begin();
    auto adv=NimBLEDevice::getAdvertising();
    if(open && !enabled) {
        do { pin=100000+esp_random()%900000; } while(pin==123456);
        NimBLEDevice::setSecurityPasskey(pin);
    }
    portENTER_CRITICAL(&lock);
    enabled=open;
    bool take=open && pending && millis()-queuedAt<250;
    if(take) out=queued;
    pending=false;
    portEXIT_CRITICAL(&lock);
    if(!open) {
        if(adv->isAdvertising()) adv->stop();
        for(auto id:server->getPeerDevices()) server->disconnect(id);
        return false;
    }
    if(!server->getConnectedCount() && !adv->isAdvertising()) adv->start();
    int zone=s.offset*60;
    if((s.flags&Synced) && s.zone<sizeof(Civil::labels)/sizeof(Civil::labels[0]))
        zone=Civil::labels[s.zone].minutes;
    Report r={1,s.flags,s.token,s.ack,s.result,s.pitch,s.roll,s.satellites,
              s.hour,s.minute,s.second,int16_t(zone),s.month,s.day};
    status->setValue(reinterpret_cast<uint8_t*>(&r),sizeof r);
    return take && server->getConnectedCount() && out.id!=s.ack && out.allowed(s.token,s.flags);
}
}
