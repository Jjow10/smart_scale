#ifndef INC_TSC_TOUCH_H_
#define INC_TSC_TOUCH_H_

#include "main.h"
#include <stdint.h>
#include <stdbool.h>

#define TSC_TOUCH_NUM_KEYS  3

typedef struct {
    uint32_t raw;   // Latest touch count
    uint32_t baseline;  // Untouched value
    int32_t delta;  // Baseline - Raw
    bool touched;
} tsc_key_t;

extern tsc_key_t tsc_keys[TSC_TOUCH_NUM_KEYS];

extern volatile int32_t tsc_touch_threshold;
extern volatile int32_t tsc_release_threshold;

// Measures untouched values
HAL_StatusTypeDef tsc_touch_init(TSC_HandleTypeDef *htsc);

// One acquisition on one key. Returns 0 on error (max count reached). 
uint32_t tsc_touch_read_raw(uint8_t key);

// Read all keys and update raw/delta/touched. Call every ~20 ms. 
void tsc_touch_update(void);

bool tsc_touch_is_touched(uint8_t key);

#endif /* INC_TSC_TOUCH_H_ */
