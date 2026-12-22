#pragma once
struct SPISettings { SPISettings(int, int, int) {} };
struct FakeSpi { void beginTransaction(SPISettings) {} void transfer(uint8_t b); void endTransaction() {} };
extern FakeSpi SPI;
