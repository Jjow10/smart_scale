/*
 * hx711.h
 *
 *  Created on: Apr 21, 2026
 *      Author: joeyw
 */

#ifndef INC_HX711_H_
#define INC_HX711_H_

#include "main.h"
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define HX711_DOUT_PORT GPIOA     // LQFP64 pin 14
#define HX711_DOUT_PIN GPIO_PIN_0

#define HX711_SCK_PORT GPIOA      // LQFP64 pin 15
#define HX711_SCK_PIN GPIO_PIN_1


int32_t hx711_Read(void);

void hx711_Init(void);

#endif /* INC_HX711_H_ */
