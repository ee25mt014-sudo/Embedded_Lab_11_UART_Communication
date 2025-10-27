#include "tm4c123gh6pm.h"
#include "uart_ee627.h"

void UART_setup(void) {
    // Enable UART0 and Port A
    SYSCTL_RCGCUART_R |= (1U << 0);  // UART0 clock enable
    SYSCTL_RCGCGPIO_R |= (1U << 0);  // Port A clock enable

    // Wait for peripherals to be ready
    while ((SYSCTL_PRUART_R & (1U << 0)) == 0) {}
    while ((SYSCTL_PRGPIO_R & (1U << 0)) == 0) {}

    // Configure PA0, PA1 for UART0
    GPIO_PORTA_AFSEL_R |= 0x03;       // Enable alternate functions on PA0, PA1
    GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & 0xFFFFFF00) | 0x00000011; // UART
    GPIO_PORTA_DEN_R |= 0x03;         // Enable digital function
    GPIO_PORTA_AMSEL_R &= ~0x03;      // Disable analog

    // Disable UART0 before configuration
    UART0_CTL_R &= ~(1U << 0);        // UARTEN = 0

    // Baud rate = 9600, assuming 16 MHz system clock
    // BRD = 16,000,000 / (16 * 9600) = 104.1667
    UART0_IBRD_R = 104;               // Integer part
    UART0_FBRD_R = 11;                // Fraction = 0.1667 * 64 + 0.5 ≈ 11

    // 8-bit word length, no parity, one stop bit, FIFO disabled
    UART0_LCRH_R = (0x3 << 5);        // WLEN = 11 (8 bits), no parity, 1 stop bit

    // Select system clock as UART clock source
    UART0_CC_R = 0x0;                 // Use system clock

    // Enable UART0, TXE, RXE
    UART0_CTL_R |= (1U << 0) | (1U << 8) | (1U << 9);  // UARTEN, TXE, RXE
}

void UART_send(uint8_t data) {
    // Wait until transmit FIFO not full
    while ((UART0_FR_R & (1U << 5)) != 0) {
        // Wait for TXFF (Transmit FIFO Full) to clear
    }

    UART0_DR_R = data;   // Send byte
}
