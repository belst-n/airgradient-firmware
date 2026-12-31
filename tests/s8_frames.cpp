#include "../S8Frame.h"
#include <cassert>

int main() {
    const uint8_t request[] = {0xfe, 4, 0, 3, 0, 1};
    assert(senseairFrame::crc(request, 6) == 0xc5d5);
    uint8_t reply[] = {0xfe, 4, 2, 3, 0xe8, 0, 0};
    const uint16_t check = senseairFrame::crc(reply, 5);
    reply[5] = check;
    reply[6] = check >> 8;
    assert(senseairFrame::decode(reply, 7, 4) == 1000);
    assert(senseairFrame::decode(reply, 6, 4) == -1);
    assert(senseairFrame::decode(reply, 7, 3) == -1);
    const uint8_t abcRequest[] = {0xfe, 3, 0, 31, 0, 1};
    assert(senseairFrame::crc(abcRequest, 6) == 0xc3a1);
    reply[1] = 3;
    reply[3] = 0;
    reply[4] = 180;
    uint16_t abcCheck = senseairFrame::crc(reply, 5);
    reply[5] = abcCheck;
    reply[6] = abcCheck >> 8;
    assert(senseairFrame::decode(reply, 7, 3) == 180);
    reply[4] = 0;
    abcCheck = senseairFrame::crc(reply, 5);
    reply[5] = abcCheck;
    reply[6] = abcCheck >> 8;
    assert(senseairFrame::decode(reply, 7, 3) == 0);
    for (int i = 0; i < 7; ++i) {
        reply[i] ^= 1;
        assert(senseairFrame::decode(reply, 7, 3) == -1);
        reply[i] ^= 1;
    }
}
