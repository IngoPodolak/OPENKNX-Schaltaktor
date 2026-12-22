#pragma once
#include "OpenKNX.h"
typedef volatile uint8_t io_rw_8;
struct FakePio { uint32_t rxf[4]; }; typedef FakePio *PIO; extern PIO pio1;
struct pio_program { const uint16_t *instructions; uint8_t length; int8_t origin; uint8_t pio_version; };
struct pio_sm_config {}; enum { PIO_FIFO_JOIN_TX, PIO_FIFO_JOIN_RX };
int pio_claim_unused_sm(PIO, bool); inline bool pio_can_add_program(PIO, const pio_program *) { return true; } inline uint pio_add_program(PIO, const pio_program *) { return 0; }
inline void pio_sm_set_consecutive_pindirs(PIO, uint, uint, uint, bool) {} inline pio_sm_config pio_get_default_sm_config() { return {}; }
inline void sm_config_set_wrap(pio_sm_config *, uint, uint) {} inline void sm_config_set_sideset(pio_sm_config *, uint, bool, bool) {} inline void sm_config_set_sideset_pins(pio_sm_config *, uint) {}
inline void sm_config_set_out_pins(pio_sm_config *, uint, uint) {} inline void sm_config_set_in_pins(pio_sm_config *, uint) {} inline void sm_config_set_out_shift(pio_sm_config *, bool, bool, uint) {}
inline void sm_config_set_in_shift(pio_sm_config *, bool, bool, uint) {} inline void sm_config_set_fifo_join(pio_sm_config *, int) {} inline void sm_config_set_clkdiv(pio_sm_config *, float) {}
inline void pio_sm_init(PIO, uint, uint, const pio_sm_config *) {} inline void pio_sm_set_pins_with_mask(PIO, uint, uint32_t, uint32_t) {} inline void pio_sm_set_pindirs_with_mask(PIO, uint, uint32_t, uint32_t) {}
void pio_sm_set_enabled(PIO, uint, bool); void pio_sm_clear_fifos(PIO, uint); inline void pio_sm_restart(PIO, uint) {} inline void pio_sm_exec(PIO, uint, uint) {} inline uint pio_encode_jmp(uint) { return 0; }
inline uint pio_get_dreq(PIO, uint, bool) { return 0; } void pio_gpio_init(PIO, uint); void pio_sm_put(PIO, uint, uint32_t); void pio_sm_put_blocking(PIO, uint, uint32_t);
bool pio_sm_is_tx_fifo_full(PIO, uint); bool pio_sm_is_tx_fifo_empty(PIO, uint);
enum { GPIO_FUNC_SPI }; void gpio_set_function(uint, int); void gpio_init(uint); void gpio_put(uint, int); void gpio_set_dir(uint, int); enum { GPIO_OUT = 1 };
