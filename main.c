#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GPIO_helpers.h"
#include "LPUART_helpers.h"

#define INPUT_SIZE 60

//LED
#define LED0_GPIO GPIOC
#define LED0_PIN PIN_6

#define LED1_GPIO GPIOC
#define LED1_PIN PIN_7

#define LED2_GPIO GPIOC
#define LED2_PIN PIN_8

#define LED3_GPIO GPIOC
#define LED3_PIN PIN_9

#define LED4_GPIO GPIOE
#define LED4_PIN PIN_4

#define LED5_GPIO GPIOD
#define LED5_PIN PIN_3

#define LED6_GPIO GPIOE
#define LED6_PIN PIN_5

#define LED7_GPIO GPIOE
#define LED7_PIN PIN_6

//RGB
#define LEDR_GPIO GPIOD
#define LEDR_PIN PIN_12

#define LEDG_GPIO GPIOD
#define LEDG_PIN PIN_13

#define LEDB_GPIO GPIOB
#define LEDB_PIN PIN_8

//Joystick
#define JOY_GPIO GPIOE
#define JOYR_PIN PIN_0
#define JOYL_PIN PIN_1
#define JOYD_PIN PIN_2
#define JOYU_PIN PIN_3
#define JOYM_PIN PIN_15

//displays
#define DISP_GPIO GPIOB
#define DISP_1 PIN_2
#define DISP_2 PIN_3
#define DISP_3 PIN_4
#define DISP_4 PIN_5

//segments
#define SEG_GPIO GPIOG
#define SEG_A PIN_0
#define SEG_B PIN_1
#define SEG_C PIN_2
#define SEG_D PIN_3
#define SEG_E PIN_4
#define SEG_F PIN_5
#define SEG_G PIN_6

//delays
#define TIMER_SCALE 100000
#define TICK 100
#define TICK_DELAY_DISPLAY 1
#define TICK_DELAY_BLINK 100

//variables
#define DISPLAYS_COUNT 4
#define MAX_COUNT 9999
#define MIN_COUNT 0
#define BLINKS 5

volatile int32_t counter = 0;

uint8_t numbers[] = {
    0x3F, //0
    0x06, //1
    0x5B, //2
    0x4F, //3
    0x66, //4
    0x6D, //5
    0x7D, //6
    0x07, //7
    0x7F, //8
    0x6F  //9
};

GPIO_struct * GPIO_for_led[] = {
    LED0_GPIO,
    LED1_GPIO,
    LED2_GPIO,
    LED3_GPIO,
    LED4_GPIO,
    LED5_GPIO,
    LED6_GPIO,
    LED7_GPIO
  };

uint16_t PIN_for_led[] = {
    LED0_PIN,
    LED1_PIN,
    LED2_PIN,
    LED3_PIN,
    LED4_PIN,
    LED5_PIN,
    LED6_PIN,
    LED7_PIN
  };

int cout_led_delay[11] = {0};
int cout_blinks[11] = {0};

void GPIO_init_all(void);

void led_set(int id) {
    GPIO_struct* gpio = NULL;
    vuint32_t pin = 0;
    if (id < 0) {
        switch (id) {
            case -3:
                gpio = LEDB_GPIO;
                pin = LEDB_PIN;
                break;
            case -2:
                gpio = LEDG_GPIO;
                pin = LEDG_PIN;
                break;
            case -1:
                gpio = LEDR_GPIO;
                pin = LEDR_PIN;
                break;
        }
    }else {
        gpio = GPIO_for_led[id];
        pin = PIN_for_led[id];
    }
    if (gpio == NULL) {
        return;
    }
    GPIO_set_output(gpio,pin,SET);
}

void led_clear(int id) {
    GPIO_struct* gpio = NULL;
    vuint32_t pin = 0;
    if (id < 0) {
        switch (id) {
            case -3:
                gpio = LEDB_GPIO;
            pin = LEDB_PIN;
            break;
            case -2:
                gpio = LEDG_GPIO;
            pin = LEDG_PIN;
            break;
            case -1:
                gpio = LEDR_GPIO;
            pin = LEDR_PIN;
            break;
        }
    }else {
        gpio = GPIO_for_led[id];
        pin = PIN_for_led[id];
    }
    if (gpio == NULL) {
        return;
    }
    GPIO_set_output(gpio,pin,RESET);
}

int led_status(int id) {
    GPIO_struct* gpio = NULL;
    vuint32_t pin = 0;
    if (id < 0) {
        switch (id) {
            case -3:
                gpio = LEDB_GPIO;
            pin = LEDB_PIN;
            break;
            case -2:
                gpio = LEDG_GPIO;
            pin = LEDG_PIN;
            break;
            case -1:
                gpio = LEDR_GPIO;
            pin = LEDR_PIN;
            break;
        }
    }else {
        gpio = GPIO_for_led[id];
        pin = PIN_for_led[id];
    }
    if (gpio == NULL) {
        return -1;
    }
    return !!(gpio->IDR & pin);
}

void led_toggle(int id) {
    if (led_status(id)) {
        led_clear(id);
    }else {
        led_set(id);
    }
}

void led_blink(int id) {
    cout_blinks[id + 3] = BLINKS * 2;
}

void led7_display(int value) {
    if (value < MIN_COUNT || value > MAX_COUNT) {
        return;
    }
    counter = value;
}

void led7_read() {
    char text[24];
    snprintf(text, sizeof(text), "Display: %ld\r\n", (long)counter);
    LPUART_SendString((const unsigned char*)text);
}

void joy_read(int joyl, int joyr, int joyu, int joyd, int joym){
    if (joyr) {
        LPUART_SendString((const unsigned char*)"Right: ");
        if (GPIO_read_input(JOY_GPIO, JOYR_PIN) == 0){
            LPUART_SendString((const unsigned char*)"On\r\n");
        }else {
            LPUART_SendString((const unsigned char*)"Off\r\n");
        }
    }

    if (joyl) {
        LPUART_SendString((const unsigned char*)"Left: ");
        if (GPIO_read_input(JOY_GPIO, JOYL_PIN) == 0){
            LPUART_SendString((const unsigned char*)"On\r\n");
        }else {
            LPUART_SendString((const unsigned char*)"Off\r\n");
        }
    }

    if (joyu) {
        LPUART_SendString((const unsigned char*)"Upp: ");
        if (GPIO_read_input(JOY_GPIO, JOYU_PIN) == 0){
            LPUART_SendString((const unsigned char*)"On\r\n");
        }else {
            LPUART_SendString((const unsigned char*)"Off\r\n");
        }
    }

    if (joyd) {
        LPUART_SendString((const unsigned char*)"Down: ");
        if (GPIO_read_input(JOY_GPIO, JOYD_PIN ) == 0){
            LPUART_SendString((const unsigned char*)"On\r\n");
        }else {
            LPUART_SendString((const unsigned char*)"Off\r\n");
        }
    }

    if (joym) {
        LPUART_SendString((const unsigned char*)"Middle: ");
        if (GPIO_read_input(JOY_GPIO, JOYM_PIN) == 0){
            LPUART_SendString((const unsigned char*)"On\r\n");
        }else {
            LPUART_SendString((const unsigned char*)"Off\r\n");
        }
    }
}

void return_lpuart() {
    unsigned long long speed =LPUART1->BRR;
    speed = (256ULL * FCK)/speed;
    char text[50];
    snprintf(text, sizeof(text), "Speed: %llu\r\n", speed);
    LPUART_SendString((const unsigned char*)text);

    uint32_t m0 = (LPUART1->CR1 >> 12) & 1U;
    uint32_t m1 = (LPUART1->CR1 >> 28) & 1U;
    uint32_t word_length = (m1 << 1) | m0;

    char text2[50];
    strcpy(text2, "None");
    if (word_length == 0) {
        strcpy(text2, "8 Data Bits");
    } else if (word_length == 1) {
        strcpy(text2, "9 Data Bits");
    } else if (word_length == 2) {
        strcpy(text2, "7 Data Bits");
    }

    snprintf(text, sizeof(text), "Data bits: %s\r\n", text2);
    LPUART_SendString((const unsigned char*)text);

    uint32_t pce = (LPUART1->CR1 >> 10) & 1U;
    uint32_t ps = (LPUART1->CR1 >> 9) & 1U;

    strcpy(text2, "None");
    if (pce) {
        if (ps) {
            strcpy(text2, "Odd");
        } else {
            strcpy(text2, "Even");
        }
    }
    snprintf(text, sizeof(text), "Parity: %s\r\n", text2);
    LPUART_SendString((const unsigned char*)text);
}

void blinking_menager() {
    for (int i=0; i<11; i++) {
        if (cout_led_delay[i] > 0) {
            cout_led_delay[i]--;
            continue;
        }
        if (cout_blinks[i] > 0) {
            cout_led_delay[i] = TICK_DELAY_BLINK;
            cout_blinks[i]--;
            led_toggle(i - 3);
        }
    }
}

void display_counter() {
    static uint16_t delay_counter = TICK_DELAY_DISPLAY;
    static uint16_t segment = 0;
    if (delay_counter > 0) {
        delay_counter--;
        return;
    }
    delay_counter = TICK_DELAY_DISPLAY;

    GPIO_set_output(DISP_GPIO, DISP_1 | DISP_2 | DISP_3 | DISP_4, RESET);

    int32_t to_display = counter;
    GPIO_set_output(SEG_GPIO, numbers[8], RESET);
    switch(segment) {
        case 0:
            GPIO_set_output(DISP_GPIO, DISP_1, SET);
        to_display /= 1000;
        break;
        case 1:
            GPIO_set_output(DISP_GPIO, DISP_2, SET);
        to_display /= 100;
        break;
        case 2:
            GPIO_set_output(DISP_GPIO, DISP_3, SET);
        to_display /= 10;
        break;
        case 3:
            GPIO_set_output(DISP_GPIO, DISP_4, SET);
        break;
        default:
            break;
    }


    GPIO_set_output(SEG_GPIO, numbers[to_display % 10], SET);
    segment++;
    if (segment >= DISPLAYS_COUNT){
        segment = 0;
    }
}

void process_command(char* str) {
    static int level = 0;
    static int action = 0;
    if (level == 0){
        if (strcmp(str,"LED") == 0) {
            level = 1;
            action = 1;
        }
        if (strcmp(str,"7LED") == 0) {
            level = 1;
            action = 2;
        }
        if (strcmp(str,"JOY") == 0) {
            level = 1;
            action = 3;
        }
        if (strcmp(str,"LPUART") == 0) {
            level = 1;
            action = 4;
        }
    }else {
        if (strcmp(str,"POWROT") == 0) {
            level = 0;
            action = 0;
            return;
        }
        char *command = strtok(str, " ");
        char *id = strtok(NULL, " ");
        if (command == NULL) {
            return;
        }
        switch (action) {
            case 4:
                if (strcmp(command,"STATUS") == 0) {
                    return_lpuart();
                }
            break;
                case 3:
                    if (id == NULL) {
                        break;
                    }
                    if (strcmp(command,"READ") == 0) {
                        int L=0,R=0,U=0,D=0,M=0;
                        if (strcmp(id, "L") == 0) {
                            L = 1;
                        }
                        if (strcmp(id, "R") == 0) {
                            R = 1;
                        }
                        if (strcmp(id, "U") == 0) {
                            U = 1;
                        }
                        if (strcmp(id, "D") == 0) {
                            D = 1;
                        }
                        if (strcmp(id, "C") == 0) {
                            M = 1;
                        }
                        if (strcmp(id, "ALL") == 0) {
                            L = 1;
                            R = 1;
                            U = 1;
                            D = 1;
                            M = 1;
                        }
                        joy_read(L,R,U,D,M);
                    }
                break;
            case 2:
                if (strcmp(command,"READ") == 0) {
                    led7_read();
                }
                if (id == NULL) {
                    break;
                }
                if (strcmp(command,"DISPLAY") == 0) {
                    if (*id < '0' || *id > '9') {
                        break;
                    }
                    led7_display(atoi(id));
                }
            break;
            case 1:
                if (id == NULL) {
                    break;
                }
                int id_numb = -10;
                if (*id < '0' || *id > '9') {
                    if (*id == 'R') {
                        id_numb = -1;
                    }else if (*id == 'G') {
                        id_numb = -2;
                    }else if (*id == 'B') {
                        id_numb = -3;
                    }else {
                        id_numb = -10;
                    }
                }else {
                    id_numb = atoi(id);
                }
                if (id_numb == -10 || id_numb > 7) {
                    break;
                }
                if (strcmp(command,"SET") == 0) {
                    led_set(id_numb);
                }
                if (strcmp(command,"CLEAR") == 0) {
                    led_clear(id_numb);
                }
                if (strcmp(command,"BLINK") == 0) {
                    led_blink(id_numb);
                }
                if (strcmp(command,"STATUS") == 0) {
                    if (led_status(id_numb)) {
                        LPUART_SendString((const unsigned char*)"On\r\n");
                    }else {
                        LPUART_SendString((const unsigned char*)"Off\r\n");
                    }
                }
                if (strcmp(command,"TOGGLE") == 0) {
                    led_toggle(id_numb);
                }
            break;
        }
    }
}

void read_input(void) {
    static char input[INPUT_SIZE];
    static int size = 0;
    unsigned char rx_byte;
    if (LPUART_ReceiveChar(&rx_byte)) {
        LPUART_SendChar(rx_byte);
        rx_byte = toupper(rx_byte);
        if (rx_byte == '\n' || rx_byte == '\r') {
            input[size] = '\0';
            size = 0;
            process_command(input);
        }else {
            if (size < INPUT_SIZE - 1) {
                input[size] = rx_byte;
                size++;
            }
        }
    }
}

int main(void) {
    GPIO_init_all();

    LPUART_SendString((const unsigned char*)"Menu, Crist0f\r\n");

    while(1) {
        delay_OPM();
        read_input();
        blinking_menager();
        display_counter();
    }
}

void GPIO_init_all(void) {
    //PWR
    PWR_EnableVddIO2();

    //LED
    GPIO_init_output(GPIOC, PIN_6 | PIN_7 | PIN_8 | PIN_9, NO_PULL, LOW_SPEED, RESET);
    GPIO_init_output(GPIOD, PIN_3, NO_PULL, LOW_SPEED, RESET);
    GPIO_init_output(GPIOE, PIN_4 | PIN_5 | PIN_6, NO_PULL, LOW_SPEED, RESET);

    //RGB
    GPIO_init_output(GPIOB, PIN_8, NO_PULL, LOW_SPEED, RESET);
    GPIO_init_output(GPIOD, PIN_12 | PIN_13, NO_PULL, LOW_SPEED, RESET);

    //SEG
    GPIO_init_output(GPIOB, PIN_2 | PIN_3 | PIN_4 | PIN_5, NO_PULL, LOW_SPEED, RESET);
    GPIO_init_output(GPIOG, PIN_0 | PIN_1 | PIN_2 | PIN_3 | PIN_4 | PIN_5 | PIN_6, NO_PULL, LOW_SPEED, RESET);

    //JOY
    GPIO_init_input(GPIOE, PIN_0 | PIN_1 | PIN_2 | PIN_3 | PIN_15, PULL_UP);

    //Timer
    TIM6_OPM_init(TICK,TIMER_SCALE);

    //LPUART
    LPUART_init(115200);
}