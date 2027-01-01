#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#define GYRO_SDA_PIN 15
#define GYRO_SCL_PIN 2
#define OUTPUT_OPEN_DRAIN 19
#define PULLUP 4
#define HIGH 1
#define LOW 0
typedef int esp_err_t;
enum {ESP_OK,ESP_FAIL,ESP_ERR_TIMEOUT};
static bool pins[16],stuckClock,stuckData,ack;
static unsigned tick,pulses;
static bool panelWrite=false,panelRead=false;
void digitalWrite(unsigned n,int v) {
    if(n==2 && !pins[n] && v) ++pulses;
    pins[n]=v;
}
bool digitalRead(unsigned n) {
    if(n==2) return !stuckClock && pins[2];
    if(stuckData) return false;
    if(panelWrite && pulses>0 && pulses%9==0) return false;
    if(panelRead && pulses==9) return false;
    if(ack && (pulses==9 || pulses==18 || pulses==28)) return false;
    return pins[n];
}
void pinMode(int,int mode){assert(mode==23);}
uint32_t micros(){return ++tick;}
void delayMicroseconds(unsigned t){tick+=t;}
#include "../esp32/src/LevelBus.hpp"
int main() {
    LevelBus::begin();
    uint8_t reg=59,buf[8]={};
    stuckClock=true;
    assert(LevelBus::transfer(104,&reg,1,buf,8)==ESP_ERR_TIMEOUT);
    assert(tick<2000 && pins[15] && pins[2]);
    stuckClock=false; stuckData=true; pulses=tick=0;
    assert(LevelBus::transfer(104,&reg,1,buf,8)==ESP_ERR_TIMEOUT);
    assert(pulses>=9 && tick<2000 && pins[15] && pins[2]);
    stuckData=false; pulses=tick=0;
    assert(LevelBus::transfer(104,&reg,1,buf,8)==ESP_FAIL);
    assert(pins[15] && pins[2]);
    ack=true; pulses=tick=0;
    assert(LevelBus::transfer(104,&reg,1,buf,8)==ESP_OK);
    assert(buf[7]==255 && tick<9000 && pins[15] && pins[2]);
    // Full status write exceeds the original sensor transaction budget.
    uint8_t packet[31]={};
    ack=false; panelWrite=true; pulses=tick=0;
    assert(LevelBus::transfer(0x43,packet,31,nullptr,0,25000U)==ESP_OK);
    assert(tick>9000 && tick<25000);
    panelWrite=false; panelRead=true; pulses=tick=0;
    assert(LevelBus::transfer(0x43,nullptr,0,packet,10)==ESP_OK);
    assert(packet[0]==255 && packet[9]==255 && pulses==100);
}
