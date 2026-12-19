/* add user code begin Header */
/**
  **************************************************************************
  * @file     main.c
  * @brief    main program
  **************************************************************************
  *
  * Copyright (c) 2025, Artery Technology, All rights reserved.
  * SPDX-License-Identifier: BSD-3-Clause
  *
  **************************************************************************
  */
/* add user code end Header */

/* Includes ------------------------------------------------------------------*/
extern "C"{
  #include "at32f403a_407_wk_config.h"
  #include "wk_can.h"
  #include "wk_tmr.h"
  #include "wk_usart.h"
  #include "wk_dma.h"
  #include <math.h>
  #include "wk_system.h"
}
#include "pwm_gpio.hpp"
#include "svpwm_at32.hpp"
#include "encoder.hpp"
At32Svpwm pwm;
Encoder g_enc;
/* private includes ----------------------------------------------------------*/
/* add user code begin private includes */

/* add user code end private includes */

/* private typedef -----------------------------------------------------------*/
/* add user code begin private typedef */

/* add user code end private typedef */

/* private define ------------------------------------------------------------*/
/* add user code begin private define */

/* add user code end private define */

/* private macro -------------------------------------------------------------*/
/* add user code begin private macro */

/* add user code end private macro */

/* private variables ---------------------------------------------------------*/
/* add user code begin private variables */
float theta=0.0f;
float freq_e=0.0f;
const float V_MAX=3.0f;
const float FREQ_TARGET=23.0F;
const float FREQ_RAMP=2.0f;
static uint32_t dbg_tick=0;
/* add user code end private variables */

/* private function prototypes --------------------------------------------*/
/* add user code begin function prototypes */

/* add user code end function prototypes */

/* private user code ---------------------------------------------------------*/
/* add user code begin 0 */

/* add user code end 0 */

/**
  * @brief main function.
  * @param  none
  * @retval none
  */
int main(void)
{
  /* add user code begin 1 */

  /* add user code end 1 */

  /* system clock config. */
  wk_system_clock_config();

  /* config periph clock. */
  wk_periph_clock_config();

  /* nvic config. */
  wk_nvic_config();

  /* timebase config for
     void wk_delay_us(uint32_t delay);
     void wk_delay_ms(uint32_t delay); */
  wk_timebase_init();

  /* init dma1 channel1 */
  wk_dma1_channel1_init();
  /* config dma channel transfer parameter */
  /* user need to modify define values DMAx_CHANNELy_XXX_BASE_ADDR 
     and DMAx_CHANNELy_BUFFER_SIZE in at32xxx_wk_config.h */
  wk_dma_channel_config(DMA1_CHANNEL1, 
                        (uint32_t)&USART1->dt, 
                        DMA1_CHANNEL1_MEMORY_BASE_ADDR, 
                        DMA1_CHANNEL1_BUFFER_SIZE);
  //dma_channel_enable(DMA1_CHANNEL1, TRUE);

  /* init usart1 function. */
  wk_usart1_init();

  /* init tmr1 function. */
  wk_tmr1_init();

  /* init tmr2 function. */
  wk_tmr3_init();
  g_enc.init();
  /* init can1 function. */
  wk_can1_init();

  /* add user code begin 2 */
  pwm_enable_gpio_init();
  pwm.enable();
  wk_delay_ms(100);
  pwm_enable_on();
  /* add user code end 2 */
  float theta=0.0f;
  while(1)
  {
    if (tmr_flag_get(TMR1,TMR_OVF_FLAG)!=RESET)
    {
      tmr_flag_clear(TMR1, TMR_OVF_FLAG);
      g_enc.update();
      if (freq_e<FREQ_TARGET)
      {
        freq_e+=FREQ_RAMP/10000.0f;
      }
      theta+=2.0f*M_PI*freq_e/10000.0f;
      if (theta > 2.0f * M_PI) theta -= 2.0f * M_PI;
      float u_alpha = V_MAX * cosf(theta);
      float u_beta  = V_MAX * sinf(theta);
      pwm.update(u_alpha, u_beta);
    }
    if (++dbg_tick>=1000)
    {
      dbg_tick=0;
      uart_send_uint16((uint16_t)TMR3->cval);
      
    }
    
    
    /* add user code begin 3 */

    /* add user code end 3 */
  
  }
}
  /* add user code begin 4 */

  /* add user code end 4 */
