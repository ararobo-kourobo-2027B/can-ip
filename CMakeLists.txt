cmake_minimum_required(VERSION 3.22)

enable_language(C CXX ASM)

add_library(can-ip STATIC
    src/can-ip.cpp
    src/can-ip-server.cpp
    src/can-ip-client.cpp
)

target_include_directories(can-ip PUBLIC
    include
)

target_compile_features(can-ip PUBLIC cxx_std_17)

target_link_libraries(can-ip PRIVATE stm32cubemx)
target_link_libraries(can-ip PRIVATE ThreadX)
target_link_libraries(can-ip PRIVATE NetXDuo)
