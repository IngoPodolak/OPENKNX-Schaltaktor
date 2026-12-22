#pragma once
#include "hardware/pio.h"
struct dma_channel_config {}; enum { DMA_SIZE_8 };
inline int dma_claim_unused_channel(bool) { return 0; } inline dma_channel_config dma_channel_get_default_config(uint) { return {}; }
inline void channel_config_set_transfer_data_size(dma_channel_config *, int) {} inline void channel_config_set_read_increment(dma_channel_config *, bool) {} inline void channel_config_set_write_increment(dma_channel_config *, bool) {} inline void channel_config_set_dreq(dma_channel_config *, uint) {}
void dma_channel_configure(uint, const dma_channel_config *, volatile void *, const volatile void *, uint, bool); void dma_channel_abort(uint); bool dma_channel_is_busy(uint);
