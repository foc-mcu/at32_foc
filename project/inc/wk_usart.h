/* add user code begin Header */
/**
  **************************************************************************
  * @file     wk_usart.h
  * @brief    header file of work bench config
  **************************************************************************
  *
  * Copyright (c) 2025, Artery Technology, All rights reserved.
  * SPDX-License-Identifier: BSD-3-Clause
  *
  **************************************************************************
  */
/* add user code end Header */

/* define to prevent recursive inclusion -----------------------------------*/
#ifndef __WK_USART_H
#define __WK_USART_H
#endif
#ifdef __cplusplus
extern "C" {
#endif

/* includes -----------------------------------------------------------------------*/
#include "at32f403a_407_wk_config.h"

/* private includes -------------------------------------------------------------*/
/* add user code begin private includes */
#include "at32f403a_407.h"
#include <stdint.h>

#define TX_BUF_SIZE  128

void uart1_dma_init(void);
void uart_send_uint16(uint16_t val);   // 追加一个数到缓冲区         
/* add user code end private includes */

/* exported types -------------------------------------------------------------*/
/* add user code begin exported types */

/* add user code end exported types */

/* exported constants --------------------------------------------------------*/
/* add user code begin exported constants */

/* add user code end exported constants */

/* exported macro ------------------------------------------------------------*/
/* add user code begin exported macro */

/* add user code end exported macro */

/* exported functions ------------------------------------------------------- */

  /* init usart1 function. */
  void wk_usart1_init(void);

/* add user code begin exported functions */

/* add user code end exported functions */

#ifdef __cplusplus
}
#endif

