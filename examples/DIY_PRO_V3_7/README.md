# DIY Pro 3.7

This branch targets the pre-soldered Pro 3.7 with a 4 MB ESP8266 D1 mini, S8,
PMS5003, SHT3x, SGP41 and SH1106 display. It is based on AirGradient 2.4.1.

The display dims from 23:00 to 09:00 Eastern local time, including daylight
saving. It starts dim until network time is available. Adjust nightContrast
in the sketch if needed.

The startup screen reports the S8 automatic baseline interval in hours.
Off means zero. Unavailable means the sensor did not return a valid reply.
The firmware does not change calibration or the baseline interval.

Sensor reads reject invalid frames. Missing readings are omitted from the
upload. The SGP41 uses full-resolution temperature and humidity compensation
and samples once per second when the main loop can keep up. Network requests
can still delay sampling. Gas indices remain unavailable during warm-up.

## Build

Run from the repository root with PlatformIO.

```sh
pio run -e pro37
```

The output is .pio/build/pro37/firmware.bin. Write the complete image at
address 0x0 through the D1 USB connector. A full-chip erase is unnecessary.
Wi-Fi settings normally remain, but the setup portal may be needed again.

## Checks

```sh
g++ -std=c++11 tests/s8_frames.cpp -o s8_frames
./s8_frames
g++ -std=c++11 tests/sensor_frames.cpp -o sensor_frames
./sensor_frames
```

The build and host tests pass. Physical sensor operation, display readability,
network time and dashboard delivery still need testing on this build.
