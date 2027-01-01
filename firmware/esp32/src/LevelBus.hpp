#pragma once
// Routine level traffic only. The ESP-IDF 4.4 master can wait a full second
// on a lost interrupt even with a short timeout. Use open-drain GPIO here,
// and reserve the hardware controller for exclusive display updates.
namespace LevelBus {
constexpr uint8_t dataPin=GYRO_SDA_PIN, clockPin=GYRO_SCL_PIN;
static_assert(dataPin==15 && clockPin==2,"Check the shared OAE level bus pins");
static void releaseLines() {
    digitalWrite(dataPin,HIGH);
    digitalWrite(clockPin,HIGH);
}
static void begin() {
    releaseLines();
    pinMode(dataPin,OUTPUT_OPEN_DRAIN|PULLUP);
    pinMode(clockPin,OUTPUT_OPEN_DRAIN|PULLUP);
    releaseLines();
}
static void hold() { delayMicroseconds(16); }
static bool highClock() {
    digitalWrite(clockPin,HIGH);
    const uint32_t start=micros();
    while(!digitalRead(clockPin)) {
        if(micros()-start>=600U) return false;
    }
    hold();
    return true;
}
static bool stop() {
    digitalWrite(clockPin,LOW);
    digitalWrite(dataPin,LOW);
    hold();
    const bool ok=highClock();
    releaseLines();
    hold();
    return ok && digitalRead(dataPin);
}
static bool start(bool recover) {
    digitalWrite(dataPin,HIGH);
    hold();
    if(!highClock()) return false;
    if(!digitalRead(dataPin)) {
        if(!recover) return false;
        for(int i=0;i<9 && !digitalRead(dataPin);++i) {
            digitalWrite(clockPin,LOW);
            hold();
            if(!highClock()) return false;
        }
        if(!stop()) return false;
    }
    digitalWrite(dataPin,LOW);
    hold();
    digitalWrite(clockPin,LOW);
    return true;
}
static bool bitCycle(bool release, bool &sample) {
    digitalWrite(dataPin,release?HIGH:LOW);
    hold();
    if(!highClock()) return false;
    // Majority sample to reject a short glitch while SCL is high.
    int votes=digitalRead(dataPin);
    delayMicroseconds(1);
    votes+=digitalRead(dataPin);
    delayMicroseconds(1);
    sample=(votes+digitalRead(dataPin))>=2;
    digitalWrite(clockPin,LOW);
    delayMicroseconds(2);
    return true;
}
static esp_err_t put(uint8_t value) {
    bool sample=false;
    for(unsigned mask=128;mask;mask>>=1)
        if(!bitCycle((value&mask)!=0,sample)) return ESP_ERR_TIMEOUT;
    if(!bitCycle(true,sample)) return ESP_ERR_TIMEOUT;
    return sample?ESP_FAIL:ESP_OK;
}
static esp_err_t transfer(uint8_t addr,const uint8_t *tx,size_t n,uint8_t *rx=nullptr,size_t count=0,uint32_t budget=9000U) {
    const uint32_t since=micros();
    const bool readOnly=!n && count;
    esp_err_t result=start(true)?put((addr<<1)|(readOnly?1:0)):ESP_ERR_TIMEOUT;
    for(size_t i=0;i<n && result==ESP_OK;++i)
        result=micros()-since<budget?put(tx[i]):ESP_ERR_TIMEOUT;
    if(n && count && result==ESP_OK)
        result=start(false)?put((addr<<1)|1):ESP_ERR_TIMEOUT;
    for(size_t i=0;i<count && result==ESP_OK;++i) {
        bool b=false;
        uint8_t value=0;
        for(unsigned k=0;k<8;++k) {
            if(micros()-since>=budget || !bitCycle(true,b)) {
                result=ESP_ERR_TIMEOUT;
                break;
            }
            value=(value<<1)|(b?1:0);
        }
        if(result==ESP_OK && !bitCycle(i+1==count,b)) result=ESP_ERR_TIMEOUT;
        rx[i]=value;
    }
    if(!stop()) return ESP_ERR_TIMEOUT;
    return result;
}
}
