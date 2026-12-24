#include "tsc_touch.h"

// released up to ~80
// pressed ~225-340
#define TOUCH_THRESHOLD 150  // Above this = pressed
#define RELEASE_THRESHOLD 100  // Below this = released
#define BASELINE_SAMPLES 16

static const uint32_t key_io[TSC_TOUCH_NUM_KEYS] = {
    TSC_GROUP1_IO2,   /* PB13 */
    TSC_GROUP1_IO3,   /* PB14 */
    TSC_GROUP1_IO4,   /* PB15 */
};

// Live Threshold Variables
volatile int32_t tsc_touch_threshold = TOUCH_THRESHOLD;
volatile int32_t tsc_release_threshold = RELEASE_THRESHOLD;

tsc_key_t tsc_keys[TSC_TOUCH_NUM_KEYS];
static TSC_HandleTypeDef *s_htsc;

uint32_t tsc_touch_read_raw(uint8_t key){
    TSC_IOConfigTypeDef io = {
        .ChannelIOs = key_io[key],
        .ShieldIOs = 0,
        .SamplingIOs = TSC_GROUP1_IO1,  // Capacitor Pin
    };
    uint32_t value = 0;

    // Select only passed key
    HAL_TSC_IOConfig(s_htsc, &io);

    // Discharge Cap 
    HAL_TSC_IODischarge(s_htsc, ENABLE);
    HAL_Delay(1);
    HAL_TSC_IODischarge(s_htsc, DISABLE);

    HAL_TSC_Start(s_htsc);
    HAL_TSC_PollForAcquisition(s_htsc);

    if(__HAL_TSC_GET_FLAG(s_htsc, TSC_FLAG_MCE) == RESET && HAL_TSC_GroupGetStatus(s_htsc, TSC_GROUP1_IDX) == TSC_GROUP_COMPLETED){
        value = HAL_TSC_GroupGetValue(s_htsc, TSC_GROUP1_IDX);
    }

    // Clean up 
    __HAL_TSC_CLEAR_FLAG(s_htsc, TSC_FLAG_EOA | TSC_FLAG_MCE);
    HAL_TSC_Stop(s_htsc);
    return value;
}

HAL_StatusTypeDef tsc_touch_init(TSC_HandleTypeDef *htsc){
    s_htsc = htsc;

    for(uint8_t k = 0; k < TSC_TOUCH_NUM_KEYS; k++){
        uint32_t sum = 0;
        (void)tsc_touch_read_raw(k);
        for (uint8_t i = 0; i < BASELINE_SAMPLES; i++){
            uint32_t v = tsc_touch_read_raw(k);
            if (v == 0) return HAL_ERROR;
            sum += v;
        }
        tsc_keys[k].baseline = sum / BASELINE_SAMPLES;
        tsc_keys[k].raw = tsc_keys[k].baseline;
        tsc_keys[k].delta = 0;
        tsc_keys[k].touched = false;
    }
    return HAL_OK;
}

void tsc_touch_update(void){
    for(uint8_t k = 0; k < TSC_TOUCH_NUM_KEYS; k++){
        tsc_key_t *key = &tsc_keys[k];
        uint32_t v = tsc_touch_read_raw(k);
        if (v == 0) continue;

        key->raw = v;
        key->delta = (int32_t)key->baseline - (int32_t)v;

        if(!key->touched && key->delta > tsc_touch_threshold)
            key->touched = true;
        else if (key->touched && key->delta < tsc_release_threshold)
            key->touched = false;
    }
}

bool tsc_touch_is_touched(uint8_t key){
    return (key < TSC_TOUCH_NUM_KEYS) && tsc_keys[key].touched;
}
