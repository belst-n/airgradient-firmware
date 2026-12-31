#pragma once
#include <stdint.h>

namespace room {
inline bool validWord(const uint8_t *bytes) {
    uint8_t crc = 0xff;
    for (int i = 0; i < 2; ++i) {
        crc ^= bytes[i];
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : crc << 1;
    }
    return crc == bytes[2];
}

struct Climate {
    uint16_t temperature = 0x6666;  // 25 C fallback for SGP41
    uint16_t humidity = 0x8000;     // 50% RH
    bool valid = false;

    void decode(const uint8_t *bytes, int length) {
        valid = length == 6 && validWord(bytes) && validWord(bytes + 3);
        if (!valid) return;
        temperature = (bytes[0] << 8) | bytes[1];
        humidity = (bytes[3] << 8) | bytes[4];
    }
    float celsius() const { return 175.0f * temperature / 65535 - 45; }
    float percent() const { return 100.0f * humidity / 65535; }
    uint16_t gasTemperature() const { return valid ? temperature : 0x6666; }
    uint16_t gasHumidity() const { return valid ? humidity : 0x8000; }
};
}
