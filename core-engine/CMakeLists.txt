cmake_minimum_required(VERSION 3.16)
project(adccs_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Bat warning day du de bat loi som
add_compile_options(-Wall -Wextra)

include_directories(include)

# --- Thu vien loi (dung chung cho ca app chinh va test)
add_library(adccs_core_lib
    src/CoordinateConverter.cpp
    src/NetworkReceiver.cpp
)

# --- Executable chinh ---
add_executable(adccs_core scr/main.cpp)
target_link_libraries(adccs_core PRIVATE adccs_core_lib)

# --- Test executable ---
add_executable(test_coordinate_converter tests/test_coordinate_conveter.cpp)
target_link_libraries(test_coordinate_converter PRIVATE adccs_core_lib)