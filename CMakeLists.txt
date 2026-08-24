cmake_minimum_required(VERSION 3.16)
project(AnovaCalculatorSFML)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Include directories
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/anova.cpp
    src/ui.cpp
)

# Create executable
add_executable(anova-calculator ${SOURCES})

# Link SFML libraries
target_link_libraries(anova-calculator sfml-graphics sfml-window sfml-system)

# Platform-specific settings
if(WIN32)
    target_link_libraries(anova-calculator sfml-main)
endif()