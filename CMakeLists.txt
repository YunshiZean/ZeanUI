cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME ZeanUI)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        App/UI/Windows_Definition/FunctionNotFound/FunctionNotFound.c
        App/UI/Windows_Definition/Menu/Game_Menu.c
        App/UI/Windows_Definition/Menu/Main_Menu.c
        App/UI/Font.c
        App/UI/UI.c
        App/UI/UI_Core.c
        App/UI/UI_Graphic.c
        App/UI/UI_Menu.c
        App/UI/UI_Text_Box.c
        App/UI/UI_Window.c
        Device/key_device/key.c
        Device/ssd1306_device/ssd1306.c
        Device/UART/uart_config.c
        Module/Debug/Debug.c
        Module/Delay/Delay.c
        Module/OLED/OLED.c
        Module/Timer/Timer.c
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
        App/UI
        App/UI/Windows_Definition/FunctionNotFound
        App/UI/Windows_Definition/Menu
        Device/key_device
        Device/ssd1306_device
        Device/UART
        Module/Debug
        Module/Delay
        Module/OLED
        Module/Timer
        Public
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
