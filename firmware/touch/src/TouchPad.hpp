#pragma once
#include <Arduino.h>

// CST816 at 0x15. Open drain on the board's existing traces leaves the
// hardware I2C controller free for peripheral mode on the external socket.
namespace Pad {
constexpr int dataPin=4, clockPin=5, resetPin=1;
inline void line(int pin,bool high) {
    digitalWrite(pin,high);
    delayMicroseconds(5);
}
inline void start() {
    line(dataPin,true); line(clockPin,true);
    line(dataPin,false); line(clockPin,false);
}
inline void stop() {
    line(dataPin,false); line(clockPin,true); line(dataPin,true);
}
inline bool bitIO(bool out) {
    line(dataPin,out); line(clockPin,true);
    bool value=digitalRead(dataPin);
    line(clockPin,false);
    return value;
}
inline bool send(uint8_t value) {
    for(int i=7;i>=0;--i) bitIO(value&(1<<i));
    return !bitIO(true);
}
inline uint8_t readByte(bool last) {
    uint8_t v=0;
    for(int i=0;i<8;++i) v=(v<<1)|bitIO(true);
    bitIO(last);
    return v;
}
inline void begin() {
    pinMode(dataPin,OUTPUT_OPEN_DRAIN);
    pinMode(clockPin,OUTPUT_OPEN_DRAIN);
    stop();
    pinMode(resetPin,OUTPUT);
    digitalWrite(resetPin,LOW); delay(15);
    digitalWrite(resetPin,HIGH); delay(100);
    start();
    if(send(0x2A) && send(0xFE)) send(1); // Disable automatic sleep for polling.
    stop();
}
// -1 means bus fault, 0 means confirmed release, 1 means one contact.
inline int sample(int &x,int &y) {
    start();
    if(!send(0x2A) || !send(2)) { stop(); return -1; }
    start();
    if(!send(0x2B)) { stop(); return -1; }
    uint8_t n=readByte(false),xh=readByte(false),xl=readByte(false);
    uint8_t yh=readByte(false),yl=readByte(true);
    stop();
    x=((xh&15)<<8)|xl;
    y=((yh&15)<<8)|yl;
    if(n==0 || (xh>>6)==1) return 0;
    return n==1 && x<240 && y<240 ? 1 : -1;
}
}
