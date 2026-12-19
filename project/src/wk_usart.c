/* add user code begin Header */
/**
  **************************************************************************
  * @file     wk_usart.c
  * @brief    work bench config program
  **************************************************************************
  *
  * Copyright (c) 2025, Artery Technology, All rights reserved.
  * SPDX-License-Identifier: BSD-3-Clause
  *
  **************************************************************************
  */
/* add user code end Header */

/* Includes ------------------------------------------------------------------*/
#include "wk_usart.h"
#include <string.h>
/* add user code begin 0 */

/* add user code end 0 */

/**
  * @brief  init usart1 function
  * @param  none
  * @retval none
  */
void wk_usart1_init(void)
{
  /* add user code begin usart1_init 0 */

  /* add user code end usart1_init 0 */

  gpio_init_type gpio_init_struct;
  gpio_default_para_init(&gpio_init_struct);

  /* add user code begin usart1_init 1 */

  /* add user code end usart1_init 1 */

  /* configure the TX pin */
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
  gpio_init_struct.gpio_out_type = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
  gpio_init_struct.gpio_pins = GPIO_PINS_6;
  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
  gpio_init(GPIOB, &gpio_init_struct);

  /* configure the RX pin */
  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_MODERATE;
  gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_INPUT;
  gpio_init_struct.gpio_pins = GPIO_PINS_7;
  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;
  gpio_init(GPIOB, &gpio_init_struct);

  gpio_pin_remap_config(USART1_GMUX_0001, TRUE);

  /* configure param */
  usart_init(USART1, 115200, USART_DATA_8BITS, USART_STOP_1_BIT);
  usart_transmitter_enable(USART1, TRUE);
  usart_receiver_enable(USART1, TRUE);
  usart_parity_selection_config(USART1, USART_PARITY_NONE);

  usart_dma_transmitter_enable(USART1, TRUE);

  usart_hardware_flow_control_set(USART1, USART_HARDWARE_FLOW_NONE);

  /* add user code begin usart1_init 2 */

  /* add user code end usart1_init 2 */

  usart_enable(USART1, TRUE);

  /* add user code begin usart1_init 3 */

  /* add user code end usart1_init 3 */
}

/* add user code begin 1 */


/* ============ 全局缓冲区，不动 ============ */
static uint8_t tx_buf[2][TX_BUF_SIZE];
static volatile uint8_t buf_idx  = 0;   // 当前写入的缓冲区
static volatile uint16_t data_len = 0;  // 当前缓冲区已写入长度
static volatile uint8_t dma_busy  = 0;  // DMA 是否正在发送

/* ============ 追加一个 uint16（除以10取余） ============ */
void uart_send_uint16(uint16_t val)
{
    uint8_t temp[6];
    uint8_t t = 0;

    if (val == 0) {
        while(usart_flag_get(USART1,USART_TDBE_FLAG)==RESET);
        usart_data_transmit(USART1,'0');
    }

    while (val > 0) {
        temp[t++] = '0' + (val % 10U);
        val /= 10U;
    }

    while (t > 0) {
        while(usart_flag_get(USART1,USART_TDBE_FLAG)==RESET);
        usart_data_transmit(USART1,temp[--t]);
    }
    while(usart_flag_get(USART1,USART_TDBE_FLAG)==RESET);
    usart_data_transmit(USART1,'\n');
}

/* ============ 触发 DMA 发送 ============ */


/* ============ DMA 完成中断 ============ */

