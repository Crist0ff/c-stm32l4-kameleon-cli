#include "LPUART_helpers.h"

void LPUART_init(uint32_t bps) {
    RCC_set_clock_enabled(GPIOCEN, ENABLED);

    GPIO_set_mode(GPIOC, PIN_0 | PIN_1, ALTERNATIVE);

    GPIOC->AFRL &= ~((0xFU << 0) | (0xFU << 4));
    GPIOC->AFRL |= (8U << 0);
    GPIOC->AFRL |= (8U << 4);

    GPIO_set_1_bit(&(RCC->APB1ENR2), LPUART1EN, SET);

    LPUART1->CR1 &= ~LPUART_UE;

    LPUART1->CR1 &= ~((1U << 28) | (1U << 12));
    LPUART1->CR1 &= ~(1U << 10);
    LPUART1->CR2 &= ~(3U << 12);

    LPUART1->BRR = (256ULL * FCK)/ bps;



    LPUART1->CR1 |= (LPUART_TE | LPUART_RE | LPUART_UE);
}

void LPUART_SendChar(unsigned char data) {
    while (!(LPUART1->ISR & LPUART_TXE));

    LPUART1->TDR = data;
}

uint8_t LPUART_ReceiveChar(unsigned char* data) {
    if (LPUART1->ISR & LPUART_RXNE) {
        *data = (unsigned char)(LPUART1->RDR & 0xFF);
        return 1;
    }
    return 0;
}

void LPUART_SendString(const unsigned char* data) {
    while (*data != '\0') {
        LPUART_SendChar(*data);
        data++;
    }
}