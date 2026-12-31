#pragma once
#include <stdint.h>

namespace senseairFrame {
inline uint16_t crc(const uint8_t *data, int length) {
    uint16_t value = 0xffff;
    while (length--) {
        value ^= *data++;
        for (int i = 0; i < 8; ++i)
            value = (value & 1) ? (value >> 1) ^ 0xa001 : value >> 1;
    }
    return value;
}

inline int decode(const uint8_t *data, int length, uint8_t function) {
    if (length != 7 || data[0] != 0xfe || data[1] != function || data[2] != 2) return -1;
    if (crc(data, 5) != (data[5] | (data[6] << 8))) return -1;
    return (data[3] << 8) | data[4];
}
}
