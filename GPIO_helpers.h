#ifndef GPIO_HELPERS_H
#define GPIO_HELPERS_H

#include <stdint.h>

#define GPIO_BASE (vuint32_t)0x48000000
#define RCC_BASE  (vuint32_t)0x40021000
#define PWR_BASE  (vuint32_t)0x40007000
#define TIM6_BASE (vuint32_t)0x40001000

//GPIO's
#define GPIOA_BASE (vuint32_t)(GPIO_BASE + 0x0000)
#define GPIOB_BASE (vuint32_t)(GPIO_BASE + 0x0400)
#define GPIOC_BASE (vuint32_t)(GPIO_BASE + 0x0800)
#define GPIOD_BASE (vuint32_t)(GPIO_BASE + 0x0C00)
#define GPIOE_BASE (vuint32_t)(GPIO_BASE + 0x1000)
#define GPIOF_BASE (vuint32_t)(GPIO_BASE + 0x1400)
#define GPIOG_BASE (vuint32_t)(GPIO_BASE + 0x1800)
#define GPIOH_BASE (vuint32_t)(GPIO_BASE + 0x1C00)

#define GPIOA ((GPIO_struct*)GPIOA_BASE)
#define GPIOB ((GPIO_struct*)GPIOB_BASE)
#define GPIOC ((GPIO_struct*)GPIOC_BASE)
#define GPIOD ((GPIO_struct*)GPIOD_BASE)
#define GPIOE ((GPIO_struct*)GPIOE_BASE)
#define GPIOF ((GPIO_struct*)GPIOF_BASE)
#define GPIOG ((GPIO_struct*)GPIOG_BASE)
#define GPIOH ((GPIO_struct*)GPIOH_BASE)

//Pins
#define PIN_0   (vuint32_t)(1<<0)
#define PIN_1   (vuint32_t)(1<<1)
#define PIN_2   (vuint32_t)(1<<2)
#define PIN_3   (vuint32_t)(1<<3)
#define PIN_4   (vuint32_t)(1<<4)
#define PIN_5   (vuint32_t)(1<<5)
#define PIN_6   (vuint32_t)(1<<6)
#define PIN_7   (vuint32_t)(1<<7)
#define PIN_8   (vuint32_t)(1<<8)
#define PIN_9   (vuint32_t)(1<<9)
#define PIN_10  (vuint32_t)(1<<10)
#define PIN_11  (vuint32_t)(1<<11)
#define PIN_12  (vuint32_t)(1<<12)
#define PIN_13  (vuint32_t)(1<<13)
#define PIN_14  (vuint32_t)(1<<14)
#define PIN_15  (vuint32_t)(1<<15)

typedef volatile uint32_t vuint32_t;

//bit setters

void GPIO_set_1_bit(vuint32_t *, const vuint32_t, const uint32_t);

void GPIO_set_2_bit(vuint32_t *, const vuint32_t, const uint32_t);

//GPIO register setters/readers

typedef volatile struct {
    uint32_t MODER;
    uint32_t OTYPER;
    uint32_t OSPEEDR;
    uint32_t PUPDR;
    uint32_t IDR;
    uint32_t ODR;
    uint32_t BSRR;
    uint32_t LCKR;
    uint32_t AFRL;
    uint32_t AFRH;
    uint32_t BRR;
} GPIO_struct;

typedef enum {
    INPUT       = 0,
    OUTPUT      = 1,
    ALTERNATIVE = 2,
    ANALOG      = 3
} GPIO_mode_t;

void GPIO_set_mode(GPIO_struct *, const vuint32_t, const GPIO_mode_t);

typedef enum {
    PUSHPULL    = 0,
    DRAIN       = 1
} GPIO_otype_t;

void GPIO_set_otype(GPIO_struct *, const vuint32_t, const GPIO_otype_t);

typedef enum {
    LOW_SPEED       = 0,
    MEDIUM_SPEED    = 1,
    HIGH_SPEED      = 2,
    VERY_HIGH_SPEED = 3
} GPIO_speed_t;

void GPIO_set_speed(GPIO_struct *, const vuint32_t, const GPIO_speed_t);

typedef enum {
    NO_PULL   = 0,
    PULL_UP   = 1,
    PULL_DOWN = 2
} GPIO_pull_t;

void GPIO_set_pull(GPIO_struct *, const vuint32_t, const GPIO_pull_t);

vuint32_t GPIO_read_input(const GPIO_struct *, const vuint32_t);

typedef enum {
    RESET   = 0,
    SET     = 1
} GPIO_output_t;

void GPIO_set_output(GPIO_struct *, const vuint32_t, const GPIO_output_t);

void GPIO_set(GPIO_struct*,const vuint32_t,const GPIO_mode_t,const GPIO_pull_t,const GPIO_speed_t);

//RCC's
#define GPIOAEN (vuint32_t)0
#define GPIOBEN (vuint32_t)1
#define GPIOCEN (vuint32_t)2
#define GPIODEN (vuint32_t)3
#define GPIOEEN (vuint32_t)4
#define GPIOFEN (vuint32_t)5
#define GPIOGEN (vuint32_t)6

#define RCC ((RCC_TypeDef *)RCC_BASE)

typedef volatile struct{
    uint32_t CR;
    uint32_t ICSCR;
    uint32_t CFGR;
    uint32_t PLLCFGR;
    uint32_t PLLSAI1CFGR;
    uint32_t PLLSAI2CFGR;
    uint32_t CIER;
    uint32_t CIFR;
    uint32_t CICR;
    uint32_t RESERVED0;
    uint32_t AHB1RSTR;
    uint32_t AHB2RSTR;
    uint32_t AHB3RSTR;
    uint32_t RESERVED1;
    uint32_t APB1RSTR1;
    uint32_t APB1RSTR2;
    uint32_t APB2RSTR;
    uint32_t RESERVED2;
    uint32_t AHB1ENR;
    uint32_t AHB2ENR;
    uint32_t AHB3ENR;
    uint32_t RESERVED3;
    uint32_t APB1ENR1;
    uint32_t APB1ENR2;
    uint32_t APB2ENR;
} RCC_TypeDef;

//GPIO register setters

typedef enum {
    DISABLED = 0,
    ENABLED  = 1
} RCC_GPIO_clock_t;

void RCC_set_clock_enabled(const vuint32_t, const RCC_GPIO_clock_t);

//PWR

#define PWR ((PWR_TypeDef*)PWR_BASE)

#define PWR_CR2_IOSV (vuint32_t)(1U << 9)

typedef volatile struct {
    uint32_t CR1;
    uint32_t CR2;
    uint32_t CR3;
    uint32_t CR4;
    uint32_t SR1;
    uint32_t SR2;
    uint32_t SCR;
} PWR_TypeDef;

void PWR_EnableVddIO2(void);

//TIM6

#define TIM6 ((TIMX_TypeDef *)TIM6_BASE)

#define CNT_MASK 0xFFFF

#define SYSTEM_CLOCK_RATE 4000000
#define TIM6EN (vuint32_t)4
#define OPM 3
#define CEN 0
#define UIF 0

typedef volatile struct {
    uint32_t CR1;
    uint32_t CR2;
    uint32_t RESERVED0;
    uint32_t DIER;
    uint32_t SR;
    uint32_t EGR;
    uint32_t RESERVED1[2];
    uint32_t CCER;
    uint32_t CNT;
    uint32_t PSC;
    uint32_t ARR;
} TIMX_TypeDef;

void TIM6_init(uint32_t);

void TIM6_OPM_init(uint16_t, uint32_t);

void TIM_ResetClocks(void);

void delay(uint16_t);

void delay_OPM(void);

//gloabl
void GPIO_init_output(GPIO_struct*, vuint32_t, const GPIO_pull_t, const GPIO_speed_t, const GPIO_output_t);

void GPIO_init_input(GPIO_struct*, vuint32_t, const GPIO_pull_t);

#endif //GPIO_HELPERS_H
