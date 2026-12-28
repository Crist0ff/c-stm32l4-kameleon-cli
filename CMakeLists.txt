cmake_minimum_required(VERSION 3.30)
project(Menu C)

set(CMAKE_C_STANDARD 11)

add_executable(Menu main.c
        LPUART_helpers.c
        LPUART_helpers.h
        GPIO_helpers.c
        GPIO_helpers.h

)
