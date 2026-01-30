cmake_minimum_required(VERSION 3.10)
project(winux-core C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W3 /O2)
else()
    add_compile_options(-Wall -Wextra -O2)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/bin)

set(COMMON_SOURCES
    common/argparse.c
    common/common.c
)

add_library(winux_common STATIC ${COMMON_SOURCES})
target_include_directories(winux_common PUBLIC ${CMAKE_SOURCE_DIR}/common)

add_executable(ls cmds/ls/ls.c)
target_link_libraries(ls winux_common)
target_include_directories(ls PRIVATE ${CMAKE_SOURCE_DIR}/common)
