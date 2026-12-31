#include "../examples/DIY_PRO_V3_7/Climate.h"
#include "../S8Frame.h"
#include <cassert>
#include <cstdio>
#include <initializer_list>

int main() {
    const uint8_t co2[] = {0xfe,4,0,3,0,1};
    assert(senseairFrame::crc(co2,6)==0xc5d5);
    uint8_t reply[] = {0xfe,3,2,0,180,0,0};
    for (int hours : {0, 180, 720}) {
        reply[3]=hours>>8;
        reply[4]=hours;
        uint16_t check=senseairFrame::crc(reply,5);
        reply[5]=check;
        reply[6]=check>>8;
        assert(senseairFrame::decode(reply,7,3)==hours);
        assert(senseairFrame::decode(reply,6,3)<0);
        assert(senseairFrame::decode(reply,7,4)<0);
        reply[5]^=1;
        assert(senseairFrame::decode(reply,7,3)<0);
    }
    room::Climate climate;
    uint8_t frame[] = {0xbe,0xef,0x92,0xbe,0xef,0x92};
    climate.decode(frame,6);
    assert(climate.valid && climate.gasTemperature()==0xbeef && climate.gasHumidity()==0xbeef);
    assert(climate.percent()>74 && climate.percent()<75);
    assert(climate.celsius()>85 && climate.celsius()<86);
    for(int i=0;i<6;++i) {
        frame[i]^=1;
        climate.decode(frame,6);
        assert(!climate.valid && climate.gasTemperature()==0x6666 && climate.gasHumidity()==0x8000);
        frame[i]^=1;
    }
    climate.decode(frame,5);
    assert(!climate.valid);
    puts("Passed S8 and SHT3x frame tests");
}


