cmake_minimum_required(VERSION 3.15)
project(nyasm LANGUAGES C)

option(IROHA_ENABLE_SIMD_PROCESSING "Use SIMD supported by the compiler target" ON)

add_library(nyasm build.c include/iroha.h include/impl/enums.inc)
add_library(iroha::nyasm ALIAS nyasm)
target_include_directories(nyasm PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(nyasm PUBLIC c_std_11)
target_compile_definitions(nyasm PRIVATE
    IROHA_ENABLE_SIMD_PROCESSING=$<BOOL:${IROHA_ENABLE_SIMD_PROCESSING}>
)

option(NYASM_EXAMPLES "Build the nyasm examples" OFF)
if(NYASM_EXAMPLES)
    add_subdirectory(examples)
endif()
