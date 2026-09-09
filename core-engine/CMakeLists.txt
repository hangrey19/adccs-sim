cmake_minimum_required(VERSION 3.16)
project(adccs_core LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Bat warning day du - giup bat loi som, quan trong voi C++ nhieu con tro/struct
add_compile_options(-Wall -Wextra)

include_directories(include)

# std::thread tren Linux/GCC can link pthread tuong minh - khong tu dong nhu Windows
find_package(Threads REQUIRED)

# --- Thu vien loi (dung chung cho ca app chinh va test) ---
add_library(adccs_core_lib
    src/CoordinateConverter.cpp
    src/NetworkReceiver.cpp
    src/Track.cpp
    src/TrackManager.cpp
    src/ConfigManager.cpp
    src/SimpleJsonParser.cpp
)
target_link_libraries(adccs_core_lib PUBLIC Threads::Threads)

# --- Executable chinh ---
add_executable(adccs_core src/main.cpp)
target_link_libraries(adccs_core PRIVATE adccs_core_lib)

# --- Test executable (rieng, khong lien quan main.cpp) ---
add_executable(test_coordinate_converter tests/test_coordinate_converter.cpp)
target_link_libraries(test_coordinate_converter PRIVATE adccs_core_lib)

add_executable(test_simple_json_parser tests/test_simple_json_parser.cpp)
target_link_libraries(test_simple_json_parser PRIVATE adccs_core_lib)

add_executable(test_ring_buffer tests/test_ring_buffer.cpp)
target_link_libraries(test_ring_buffer PRIVATE adccs_core_lib)

add_executable(test_kalman_filter tests/test_kalman_filter.cpp)
target_link_libraries(test_kalman_filter PRIVATE adccs_core_lib)

add_executable(test_threat_scorer tests/test_threat_scorer.cpp)
target_link_libraries(test_threat_scorer PRIVATE adccs_core_lib)
