int main(void) {
    UART_setup();
    volatile int i;   // Declare i

    while (1) {
        UART_send(0x55);
        for (i = 0; i < 1000000; i++); // Delay
        UART_send(0xAA);
        for (i = 0; i < 1000000; i++); // Delay
    }
}
