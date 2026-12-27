

set(PICO_PLATFORM rp2350) # This needs to be enabled, then rebuilt, for pico2s!

# CHATGPT PICO

cmake_minimum_required(VERSION 3.13)

set(PICO_SDK_PATH "${CMAKE_CURRENT_LIST_DIR}/pico-sdk")
include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(my_pico_project C CXX ASM)

pico_sdk_init()

add_executable(main_pico_sdk
    main_pico_sdk.cc
    usb_descriptors.c
)

# target_include_directories(main_pico_sdk
#     ${CMAKE_CURRENT_LIST_DIR}/pico-sdk/lib/tinyusb/src
# )
target_link_libraries(main_pico_sdk 
    pico_stdlib
    hardware_pwm
    tinyusb_device
    hardware_spi
)

# tusb_config.h lives next to this CMakeLists.txt; tinyusb includes it with
# quotes relative to its own source directory, so it must be on the include path.
target_include_directories(main_pico_sdk PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/pico-sdk/src/rp2_common/hardware_pwm/include # Enable PWM on pins
)

# Disabled: pico's canned USB-CDC stdio driver would conflict with our own
# raw TinyUSB HID device (both would try to own the USB stack/descriptors).
pico_enable_stdio_usb(main_pico_sdk 0)
pico_enable_stdio_uart(main_pico_sdk 0)

pico_add_extra_outputs(main_pico_sdk)







add_executable(mainp_keyboard
    mainp_keyboard.cc
    usb_descriptors.c
)

# target_include_directories(main_pico_sdk
#     ${CMAKE_CURRENT_LIST_DIR}/pico-sdk/lib/tinyusb/src
# )
target_link_libraries(mainp_keyboard 
    pico_stdlib
    hardware_pwm
    tinyusb_device
    hardware_spi
)

# tusb_config.h lives next to this CMakeLists.txt; tinyusb includes it with
# quotes relative to its own source directory, so it must be on the include path.
target_include_directories(mainp_keyboard PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/pico-sdk/src/rp2_common/hardware_pwm/include # Enable PWM on pins
)

# Disabled: pico's canned USB-CDC stdio driver would conflict with our own
# raw TinyUSB HID device (both would try to own the USB stack/descriptors).
pico_enable_stdio_usb(mainp_keyboard 0)
pico_enable_stdio_uart(mainp_keyboard 0)

pico_add_extra_outputs(mainp_keyboard)










add_executable(mainp_hello_world
    mainp_hello_world.cc
    usb_descriptors.c
)
target_link_libraries(mainp_hello_world 
    pico_stdlib
    hardware_pwm
    tinyusb_device
    hardware_spi
)
target_include_directories(mainp_hello_world PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/pico-sdk/src/rp2_common/hardware_pwm/include # Enable PWM on pins
)
pico_enable_stdio_usb(mainp_hello_world 0)
pico_enable_stdio_uart(mainp_hello_world 0)
pico_add_extra_outputs(mainp_hello_world)