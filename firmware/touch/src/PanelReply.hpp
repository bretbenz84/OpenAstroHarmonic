#pragma once
#include "TouchLink.hpp"

namespace PanelReply {
// Only a UI sample from the immediately preceding poll may supply a command.
// A missed UI refresh must never renew a held slew or rearm a one-shot action.
inline TouchLink::Request prepare(TouchLink::Request sample, uint32_t token,
                                  uint32_t age, bool continuous) {
    using namespace TouchLink;
    if(!continuous || age>130 || sample.token+1U!=token || !valid(sample))
        return Request{};
    sample.token=token;
    sample.crc=checksum(sample);
    return sample;
}
}
