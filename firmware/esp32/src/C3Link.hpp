#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace C3Link {
constexpr uint8_t address=0x43;
enum Op:uint8_t {Query=1,Header,Data,Commit,Abort};
enum State:uint8_t {Ready=1,Loading,Writing,Verified,Restarting,Trial,Failed};
struct __attribute__((packed)) Packet {
    uint8_t tag,op;
    uint32_t pos;
    uint8_t data[20];
    uint32_t crc;
};
struct __attribute__((packed)) Report {
    uint8_t tag,state;
    uint32_t pos;
    uint8_t id[8],mac[6],slot,error;
    uint32_t crc;
};
static_assert(sizeof(Packet)==30 && sizeof(Report)==26,"C3 wire format");
template<class T> inline uint32_t check(const T& v) {
    uint32_t c=~0U;
    const uint8_t *b=reinterpret_cast<const uint8_t*>(&v);
    for(size_t i=0;i<sizeof(T)-4;i++) {
        c^=b[i];
        for(unsigned j=0;j<8;j++) c=(c>>1)^((c&1)?0xEDB88320U:0U);
    }
    return ~c;
}
constexpr size_t chunk=180;
}
