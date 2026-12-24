#include "scale.h"
#include <math.h>   // fabsf, roundf

static int32_t tare_offset = 0;
static float scale_factor = 393.9f; // Hard coded

/* ---------- Filter settings ---------- */
#define ALPHA_SLOW    0.08f   // heavy smoothing when steady
#define ALPHA_FAST    0.6f    // light smoothing during a pour
#define JUMP_G        0.8f    // change bigger than this = "weight is moving"
#define DEADBAND_G    0.15f   // ignore display changes smaller than this
#define ZERO_SNAP_G   0.2f    // show 0.0 when this close to zero

static float filtered  = 0.0f;
static float displayed = 0.0f;

static float filter_weight(float raw_g)
{
    float diff  = raw_g - filtered;
    float alpha = (fabsf(diff) > JUMP_G) ? ALPHA_FAST : ALPHA_SLOW;
    filtered += alpha * diff;
    return filtered;
}

static float display_weight(float w)
{
    if (fabsf(w - displayed) >= DEADBAND_G)
        displayed = roundf(w * 10.0f) / 10.0f;

    if (fabsf(displayed) < ZERO_SNAP_G)
        displayed = 0.0f;

    return displayed;
}

/* ---------- Public functions ---------- */
void scale_Tare(void){
    int64_t sum = 0;
    for(int i = 0; i < 16; i++)
        sum += hx711_Read();
    tare_offset = (int32_t)(sum / 16);

    /* Reset the filter so the reading jumps straight to 0 */
    filtered  = 0.0f;
    displayed = 0.0f;
}

void scale_UpdateWeight(void){
    int32_t raw = hx711_Read();
    float raw_g = ((float)raw - (float)tare_offset) / scale_factor;

    stateSetWeight(display_weight(filter_weight(raw_g)));
}