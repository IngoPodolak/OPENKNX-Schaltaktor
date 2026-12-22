#pragma once
#include <cstdint>
// DS2484 mit einem DS18B20 (für Sa12Temp.h): merkt sich 1-Wire-Befehle, liefert den Speicher des Fühlers
struct WireMock { float celsius = 30; bool sensor = true; uint8_t buf[4], n = 0, cmdLast = 0, idx = 0, pad[9] = {}; bool data = false; int converts = 0;
  void setTimeout(int) {} void beginTransmission(int) { n = 0; } void write(const uint8_t *d, uint8_t c) { for (uint8_t i = 0; i < c && n < 4; i++) buf[n++] = d[i]; }
  static uint8_t crc(const uint8_t *d, int c) { uint8_t r = 0; while (c--) { uint8_t b = *d++; for (int i = 0; i < 8; i++, b >>= 1) r = ((r ^ b) & 1) ? (r >> 1) ^ 0x8C : r >> 1; } return r; }
  int endTransmission() { if (buf[0] == 0xA5) { if (buf[1] == 0x44) { converts++; const int16_t r = (int16_t)(celsius * 16); pad[0] = r; pad[1] = r >> 8; pad[6] = 0x10; pad[4] = 0x7F; pad[8] = crc(pad, 8); } if (buf[1] == 0xBE) idx = 0; }
    if (buf[0] == 0xE1) data = buf[1] == 0xE1; return 0; }
  int requestFrom(int, int) { return 1; } int read() { if (data) return pad[idx++ % 9]; return sensor ? 0x02 : 0x00; } };
extern WireMock Wire;
