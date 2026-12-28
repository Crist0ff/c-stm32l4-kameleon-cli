#ifndef LPUART_HELPERS_H
#define LPUART_HELPERS_H

#include <stdint.h>
#include "GPIO_helpers.h"

#define LPUART1_BASE ((vuint32_t)0x40008000)

#define LPUART1EN ((vuint32_t)0)

#define FCK 4000000ULL

typedef volatile struct {
    uint32_t CR1;
    uint32_t CR2;
    uint32_t CR3;
    uint32_t BRR;
    uint32_t RESERVED0;
    uint32_t RESERVED1;
    uint32_t RQR;
    uint32_t ISR;
    uint32_t ICR;
    uint32_t RDR;
    uint32_t TDR;
} LPUART_struct;

#define LPUART1 ((LPUART_struct*)LPUART1_BASE)

#define LPUART_UE (1U << 0)
#define LPUART_RE (1U << 2)
#define LPUART_TE (1U << 3)

#define LPUART_RXNE (1U << 5)
#define LPUART_TXE (1U << 7)

void LPUART_init(uint32_t);
void LPUART_SendChar(unsigned char);
uint8_t LPUART_ReceiveChar(unsigned char*);
void LPUART_SendString(const unsigned char*);

#endif // LPUART_HELPERS_H