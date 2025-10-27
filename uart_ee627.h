#ifndef UART_EE627_H_
#define UART_EE627_H_

#include <stdint.h>

// Function to initialize UART0 for 9600 baud, 8N1 configuration
void UART_setup(void);

// Function to send one byte of data over UART0
void UART_send(uint8_t data);

#endif /* UART_EE627_H_ */
