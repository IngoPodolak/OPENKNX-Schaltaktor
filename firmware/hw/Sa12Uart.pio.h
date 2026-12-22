#pragma once
// Zwei kleine PIO-Programme (8 Takte je Bit, 8N1): Anfrage an die Messchips senden, Antwort empfangen.
// Nötig, weil MOSI (GPIO 7) und MISO (GPIO 4) an keinem Hardware-UART des RP2040 liegen.
#include "hardware/pio.h"

static const uint16_t sa12_tx_instructions[] = {
    0x9fa0, // 0: pull   block           side 1 [7]
    0xf727, // 1: set    x, 7            side 0 [7]
    0x6001, // 2: out    pins, 1
    0x0642, // 3: jmp    x--, 2          [6]
};
static const struct pio_program sa12_tx_program = {.instructions = sa12_tx_instructions, .length = 4, .origin = -1, .pio_version = 0};

static const uint16_t sa12_rx_instructions[] = {
    0x2020, // 0: wait   0 pin, 0
    0xea27, // 1: set    x, 7            [10]
    0x4001, // 2: in     pins, 1
    0x0642, // 3: jmp    x--, 2          [6]
};
static const struct pio_program sa12_rx_program = {.instructions = sa12_rx_instructions, .length = 4, .origin = -1, .pio_version = 0};
