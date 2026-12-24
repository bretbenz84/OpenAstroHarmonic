#pragma once
#include <stdint.h>
namespace Dial {
constexpr uint32_t base=0x20000, limit=0x1ff00, magic=0x31554158;
enum Op:uint8_t {BEGIN_IMAGE=1,DATA=2,VERIFY=3,COMMIT=4,RECOVER=5};
enum State:uint8_t {FACTORY=1,ACTIVE=2,RECEIVING=3,READY_IMAGE=4,FAILED=5};
struct Packet { uint8_t tag,op,reserved[2]; uint32_t pos; uint8_t data[16]; uint32_t crc; };
struct Status { uint8_t tag,state,version,reserved; uint32_t pos,id,crc; };
static_assert(sizeof(Packet)==28 && sizeof(Status)==16,"wire sizes");
inline uint32_t crc32(const void *v,uint32_t n,uint32_t prev=0) {
    auto p=(const uint8_t*)v;
    uint32_t c=~prev;
    while(n--) {
        c^=*p++;
        for(int j=0;j<8;j++) c=(c>>1)^((0u-(c&1))&0xedb88320u);
    }
    return ~c;
}
inline bool vectorOK(uint32_t sp,uint32_t pc,uint32_t size) {
    return sp==0x20008000 && (pc&1) && pc>=base+128 && pc<base+size;
}
}
