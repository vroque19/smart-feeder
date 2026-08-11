#ifndef __RFID_H__
#define __RFID_H__

#include "stdint.h"

#define UART_BAUD 9600   // MFRC522 UART default after reset; raise via SerialSpeedReg later
#define BUFF_SIZE 1024

int RFID_Init(void);
int RFID_read_reg(uint8_t address, uint8_t *tx_data, uint8_t *rx_data);

#endif