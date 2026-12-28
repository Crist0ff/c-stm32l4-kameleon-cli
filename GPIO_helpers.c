#include "GPIO_helpers.h"

void GPIO_set_1_bit(vuint32_t *reg, const vuint32_t pin, const vuint32_t val){
    if (val > 1) {
        return;
    }
    *reg &= ~((vuint32_t)1 << pin);
    *reg |=  (val << pin);
}

void GPIO_set_2_bit(vuint32_t *reg, const vuint32_t pin, const vuint32_t val){
    if (val > 3) {
        return;
    }
    *reg &= ~((vuint32_t)3 << (pin * 2));
    *reg |=  (val << (pin * 2));
}

void GPIO_set_mode(GPIO_struct *port, vuint32_t pin, const GPIO_mode_t mode){
	vuint32_t i = 0;
    while (pin) {
        if (pin & 1) {
            GPIO_set_2_bit(&(port->MODER), i, mode);
        }
        pin >>= 1;
        i++;
    }
}

void GPIO_set_otype(GPIO_struct *port, vuint32_t pin, const GPIO_otype_t type){
	vuint32_t i = 0;
    while (pin) {
        if (pin & 1) {
            GPIO_set_1_bit(&(port->OTYPER), i, type);
        }
        pin >>= 1;
        i++;
    }
}

void GPIO_set_speed(GPIO_struct *port, vuint32_t pin, const GPIO_speed_t speed){
	vuint32_t i = 0;
    while (pin) {
        if (pin & 1) {
            GPIO_set_2_bit(&(port->OSPEEDR), i, speed);
        }
        pin >>= 1;
        i++;
    }
}

void GPIO_set_pull(GPIO_struct *port, vuint32_t pin, const GPIO_pull_t pull){
	vuint32_t i = 0;
    while (pin) {
        if (pin & 1) {
            GPIO_set_2_bit(&(port->PUPDR), i, pull);
        }
        pin >>= 1;
        i++;
    }
}

vuint32_t GPIO_read_input(const GPIO_struct *port, const vuint32_t pin){
    return !!(port->IDR & pin);
}

void GPIO_set_output(GPIO_struct *port, vuint32_t pin, const GPIO_output_t val){
	vuint32_t i = 0;
    while (pin) {
        if (pin & 1) {
            GPIO_set_1_bit(&(port->ODR), i, val);
        }
        pin >>= 1;
        i++;
    }
}

void GPIO_set(GPIO_struct* GPIO,const vuint32_t pin, const GPIO_mode_t mode, const GPIO_pull_t pull, const GPIO_speed_t speed) {
    GPIO_set_mode(GPIO,pin,mode);
    GPIO_set_pull(GPIO,pin,pull);
    GPIO_set_speed(GPIO,pin,speed);
}

void RCC_set_clock_enabled(const vuint32_t GPIO, const RCC_GPIO_clock_t enabled) {
    GPIO_set_1_bit(&(RCC->AHB2ENR), GPIO, enabled);
}

void PWR_EnableVddIO2(void){
    RCC->APB1ENR1 |= (1U << 28); // PWREN: clock for the PWR registers
    PWR->CR2 |= PWR_CR2_IOSV;
}

void TIM6_init(uint32_t scale) {
    GPIO_set_1_bit(&(RCC->APB1ENR1), TIM6EN, SET);

    TIM6->PSC = ((SYSTEM_CLOCK_RATE/scale - 1) & CNT_MASK);
	TIM6->ARR = (CNT_MASK);

	GPIO_set_1_bit(&(TIM6->CR1), OPM, RESET);
}

void TIM6_OPM_init(uint16_t ms, uint32_t scale) {
    if (ms == 0) return;
    GPIO_set_1_bit(&(RCC->APB1ENR1), TIM6EN, SET);

    TIM6->PSC = ((SYSTEM_CLOCK_RATE/scale - 1) & CNT_MASK);
    TIM6->ARR = (ms & CNT_MASK);

    GPIO_set_1_bit(&(TIM6->EGR), 0, SET);

    GPIO_set_1_bit(&(TIM6->CR1), OPM, SET);

    TIM_ResetClocks();
    GPIO_set_1_bit(&(TIM6->CR1), CEN, SET);
}

void TIM_ResetClocks(void) {
    TIM6->CNT &= ~CNT_MASK;
}

void delay(uint16_t time) {
	GPIO_set_1_bit(&(TIM6->CR1), CEN, RESET);
    TIM_ResetClocks();
    GPIO_set_1_bit(&(TIM6->CR1), CEN, SET);
    while ((TIM6->CNT & CNT_MASK) < time);
}

void delay_OPM(void) {
    while (((vuint32_t)(TIM6->SR) & (1<<UIF)) == 0);

    GPIO_set_1_bit(&(TIM6->SR), UIF, RESET);

    GPIO_set_1_bit(&(TIM6->CR1), CEN, SET);
}

void GPIO_init_output(GPIO_struct* GPIO, vuint32_t pin, const GPIO_pull_t pull, const GPIO_speed_t speed, const GPIO_output_t output) {
    uint16_t GPIO_numb;
    if (GPIO == GPIOA){
    	GPIO_numb = GPIOAEN;
    }else if(GPIO == GPIOB){
    	GPIO_numb = GPIOBEN;
    }else if(GPIO == GPIOC){
    	GPIO_numb = GPIOCEN;
    }else if(GPIO == GPIOD){
    	GPIO_numb = GPIODEN;
    }else if(GPIO == GPIOE){
    	GPIO_numb = GPIOEEN;
    }else if(GPIO == GPIOF){
    	GPIO_numb = GPIOFEN;
    }else if(GPIO == GPIOG){
    	GPIO_numb = GPIOGEN;
    }else{
    	return;
    }

    RCC_set_clock_enabled(GPIO_numb,ENABLED);
    GPIO_set(GPIO,pin,OUTPUT,pull,speed);
    GPIO_set_output(GPIO,pin,output);
}

void GPIO_init_input(GPIO_struct* GPIO, vuint32_t pin, const GPIO_pull_t pull) {
    uint16_t GPIO_numb;
    if (GPIO == GPIOA){
		GPIO_numb = GPIOAEN;
	}else if(GPIO == GPIOB){
		GPIO_numb = GPIOBEN;
	}else if(GPIO == GPIOC){
		GPIO_numb = GPIOCEN;
	}else if(GPIO == GPIOD){
		GPIO_numb = GPIODEN;
	}else if(GPIO == GPIOE){
		GPIO_numb = GPIOEEN;
	}else if(GPIO == GPIOF){
		GPIO_numb = GPIOFEN;
	}else if(GPIO == GPIOG){
		GPIO_numb = GPIOGEN;
	}else{
		return;
	}

    RCC_set_clock_enabled(GPIO_numb,ENABLED);
    GPIO_set_mode(GPIO,pin,INPUT);
    GPIO_set_pull(GPIO,pin,pull);
}