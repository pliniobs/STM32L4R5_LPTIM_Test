
/*
 * App.c
 *
 *  Created on: Jun 10, 2026
 *      Author: plinio
 */
#include "App.h"

#include <stdio.h>

#include "lptim.h"
#include "main.h"
#include "stm32l4xx_hal.h"

void lptim_tick_callback(LPTIM_HandleTypeDef *hlptim);

uint16_t Counter = 0;
uint8_t LED_State = 0;
// char Str_Name[32] = {0};

void App_Init(void) {
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = BSP_GPIO_Debug1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BSP_GPIO_Debug1_GPIO_Port, &GPIO_InitStruct);

  HAL_LPTIM_RegisterCallback(&hlptim1, HAL_LPTIM_COMPARE_MATCH_CB_ID,
                             lptim_tick_callback);

  HAL_LPTIM_TimeOut_Start_IT(&hlptim1, 0xFFFF, 32);
}

void App_Run(void) {
  Counter++;
  if (Counter >= 100) {
    Counter = 0;
    LED_State ^= 1;
  }
  // snprintf((char *)Str_Name, sizeof(Str_Name), "Counter: %u", Counter);
  HAL_Delay(100);
}

void lptim_tick_callback(LPTIM_HandleTypeDef *hlptim) {
  HAL_LPTIM_TimeOut_Start_IT(&hlptim1, 0xFFFF, 32);

  HAL_GPIO_TogglePin(BSP_GPIO_Debug1_GPIO_Port, BSP_GPIO_Debug1_Pin);
}
