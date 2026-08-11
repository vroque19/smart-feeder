/******************************************************************************
 *
 * Copyright (C) 2022-2023 Maxim Integrated Products, Inc. (now owned by 
 * Analog Devices, Inc.),
 * Copyright (C) 2023-2024 Analog Devices, Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 ******************************************************************************/

/**
 * @file    main.c
 * @brief   rfid via uart
 * @details This example demonstrates the UART communication betweern an rfid module and max78000
 */

/***** Includes *****/
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "mxc_device.h"
#include "led.h"
#include "board.h"
#include "mxc_delay.h"
#include "uart.h"
#include "dma.h"
#include "nvic_table.h"
#include "rfid.h"

/***** Definitions *****/
#define DMA



/***** Globals *****/
volatile int READ_FLAG;

#if defined(BOARD_EVKIT_V1)
#define READING_UART MXC_UART1
#define WRITING_UART MXC_UART2
#elif defined(BOARD_FTHR_REVA)
#define READING_UART MXC_UART2
#define WRITING_UART MXC_UART3
#else
#warning "This example has been written for the MAX78000 Ev Kit or FTHR board."
#endif


/******************************************************************************/
int main(void)
{
    if(RFID_Init()) {
        return 1;
    }

    uint8_t add = 0x1f;
    uint8_t tx_data[1];
    uint8_t rx_data[1];
    int res = RFID_read_reg(add, tx_data, rx_data);
    if (!res) {
        printf("error setting uart baud\n");
    }
    printf("Uart baud: %0x", rx_data[0]);

    LED_On(LED1); // indicates SUCCESS
    printf("\n-->Example Succeeded\n");
    return E_NO_ERROR;
}
