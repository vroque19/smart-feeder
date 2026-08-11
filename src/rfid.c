#include "rfid.h"
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "mxc_device.h"
#include "uart.h"

#include "uart.h"

// MFRC522 rfid reader

// he default transfer speed is 9.6 kBd. To change the transfer speed, the host controller 
// must write a value for the new transfer speed to the SerialSpeedReg register. 0x&A = 115200
int RFID_Init(void) {
    int error = 0;
    if((error = MXC_UART_Init(MXC_UART0, UART_BAUD, MXC_UART_IBRO_CLK))) {
        printf("-->Error initializing UART: %d\n", error);
        printf("-->Example Failed\n");
    }
    printf("UART initialized\n");
    int f = MXC_UART_GetFrequency(MXC_UART0);
    printf("frequency: %d\n", f);
    return error;
}

// int RFID_send
// LSB = 0
int RFID_write_reg(uint8_t address, uint8_t data);

// Reverse the bit order of a byte (bit0<->bit7, bit1<->bit6, ...).
// NOTE: standard UART framing already transmits each byte LSB-first in
// hardware. Only use this if you have verified the wire order actually
// needs the logical bits reversed; otherwise it double-inverts to MSB-first.
static uint8_t reverse_bits(uint8_t b) {
    b = (uint8_t)(((b & 0xF0) >> 4) | ((b & 0x0F) << 4));
    b = (uint8_t)(((b & 0xCC) >> 2) | ((b & 0x33) << 2));
    b = (uint8_t)(((b & 0xAA) >> 1) | ((b & 0x55) << 1));
    return b;
}

// address: 1F/ 0001 1111;  data: 01111010, 11111001
// LSB = 1
int RFID_read_reg(uint8_t address, uint8_t *tx_data, uint8_t *rx_data) {
    tx_data[0] = reverse_bits(address | 0x80);
    // tx_data[0] = 0xf9;
    printf("Reading reg %0x\n", address);
    printf("Sending data %0x\n", tx_data[0]);
    struct _mxc_uart_req_t uart_req = {
        MXC_UART0,
        (uint8_t*) tx_data,
        (uint8_t*)rx_data,
        8,
        8,
        8,
        8,
        NULL
    };
    // MXC_UART_Write(mxc_uart_regs_t *uart, const uint8_t *byte, int *len)
// MXC_UART_Read()
    int res = MXC_UART_Transaction(&uart_req);
    if (res != E_NO_ERROR)
    {
        printf("Error in transaction %d\n", res);
    }
    rx_data[0] = reverse_bits(rx_data[0]);
    printf("Uart baud: %0x", rx_data[0]);

    // print_buff_received(rx_data, len);
    return res;

    return 0;
}
