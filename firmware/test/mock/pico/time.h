#pragma once
#include <cstdint>
typedef int32_t alarm_id_t; typedef int64_t (*alarm_callback_t)(alarm_id_t, void *);
alarm_id_t add_alarm_in_us(uint64_t, alarm_callback_t, void *, bool); bool cancel_alarm(alarm_id_t); void busy_wait_us_32(uint32_t);
