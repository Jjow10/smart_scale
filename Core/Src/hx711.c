/*
 * hx711.c
 */

#include "hx711.h"
#include "cmsis_os.h"

/* Debug: watch these in the debugger (Live Expressions) */
volatile int32_t  hx711_dbg_raw   = 0;   // last raw 24-bit reading
volatile uint32_t hx711_dbg_reads = 0;   // number of completed reads

static inline void SCK_HIGH(void){
    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_SET);
}
static inline void SCK_LOW(void){
    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_RESET);
}
static inline bool DOUT_READ(void){
    return HAL_GPIO_ReadPin(HX711_DOUT_PORT, HX711_DOUT_PIN) == GPIO_PIN_SET;
}


int32_t hx711_Read(void){
    uint32_t raw = 0;

    /* Wait for conversion ready (DOUT low; ~100 ms at 10 SPS). Once the
     * scheduler runs, sleep instead of spinning so other tasks get the CPU. */
    while(DOUT_READ()){
        if (osKernelGetState() == osKernelRunning)
            osDelay(1);
    }

    /* No interrupts or task switches while clocking bits out: if SCK stays
     * high > 60 us the HX711 powers down and the rest of the word reads as 1s.
     * PRIMASK (not taskENTER_CRITICAL) so this also works before the
     * scheduler starts. Blocks IRQs for ~15 us at 80 MHz. */
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    for(int i = 0; i < 24; i++){
		SCK_HIGH();
		__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();
		raw = (raw << 1) | (DOUT_READ() ? 1U : 0U);  // back to reading while SCK is HIGH
		SCK_LOW();
		__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();
		__NOP();__NOP();__NOP();__NOP();__NOP();
	}

    // 25th pulse (HX711 needs SCK high >= 0.2 us; 15 NOPs ~190 ns + call overhead at 80 MHz)
    SCK_HIGH();
    __NOP();__NOP();__NOP();__NOP();__NOP();
    __NOP();__NOP();__NOP();__NOP();__NOP();
    __NOP();__NOP();__NOP();__NOP();__NOP();
    SCK_LOW();

    __set_PRIMASK(primask);

    // Sign-extend 24-bit two's complement to 32-bit
    if(raw & 0x800000)
        raw |= 0xFF000000;

    hx711_dbg_raw = (int32_t)raw;
    hx711_dbg_reads++;

    return (int32_t)raw;
}

/*
 * Configure SCK as output (idle low) and DOUT as input.
 * Done here so the driver does not depend on CubeMX's GPIO config.
 * SCK must idle low: holding it high > 60 us powers the HX711 down.
 */
static void hx711_GPIO_Init(void)
{
    GPIO_InitTypeDef gpio = {0};

    __HAL_RCC_GPIOA_CLK_ENABLE();

    SCK_LOW();
    gpio.Pin   = HX711_SCK_PIN;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(HX711_SCK_PORT, &gpio);

    gpio.Pin  = HX711_DOUT_PIN;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(HX711_DOUT_PORT, &gpio);
}

void hx711_Init(void){
    hx711_GPIO_Init();
    for(int i = 0; i < 10; i++){
        hx711_Read();
        HAL_Delay(10); // HX711 outputs ~10 SPS at default rate
    }
}

