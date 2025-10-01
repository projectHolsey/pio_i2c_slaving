cmake_minimum_required(VERSION 3.12)

include(pico_sdk_import.cmake)
#include(pico_extras_import_optional.cmake)

project(my_target)
set(CMAKE_C_STANDARD 11)

pico_sdk_init()

add_executable(${PROJECT_NAME} 
    ${PROJECT_NAME}.c
    ${PROJECT_NAME}.pio
)

pico_generate_pio_header(${PROJECT_NAME} ${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME}.pio)

pico_add_extra_outputs(${PROJECT_NAME})

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_LIST_DIR})

target_link_libraries(${PROJECT_NAME}  
    pico_stdlib
    hardware_irq
    hardware_pio
    hardware_i2c
    hardware_dma
)


pico_enable_stdio_uart(${PROJECT_NAME} 1) # Enable UART debug for debug probe
pico_enable_stdio_usb(${PROJECT_NAME} 0)

