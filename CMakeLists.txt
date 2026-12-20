cmake_minimum_required(VERSION 3.22)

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
set(PROJECT_NAME AT32F403ARGT7_WorkBench)

# Include toolchain file
include("cmake/gcc-arm-none-eabi.cmake")

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${PROJECT_NAME} C CXX ASM)
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages

# Create an executable object type
add_executable(${PROJECT_NAME}
    project/src/main.cpp
    project/src/svpwm.cpp
    project/src/svpwm_at32.cpp
    project/src/pwm_gpio.cpp
    project/src/encoder.cpp
    project/src/motor_control.cpp)

# Add at32_workbench generated sources
add_subdirectory(cmake/at32_workbench)

# Link directories setup
target_link_directories(${PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${PROJECT_NAME} PRIVATE
    # Add user sources here
)

# Add include paths
target_include_directories(${PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_CURRENT_SOURCE_DIR}/project/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/project/src
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/drivers/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/cmsis/cm4
    ${CMAKE_CURRENT_SOURCE_DIR}/libraries/cmsis/cm4/device_support
)
# Add project symbols (macros)
target_compile_definitions(${PROJECT_NAME} PRIVATE
    # Add user defined symbols
    AT32F403ARGT7
    USE_STDPERIPH_DRIVER
)

# Add linked libraries
target_link_libraries(${PROJECT_NAME}
    at32_workbench

    # Add user defined libraries
)
