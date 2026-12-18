# Iroha instruction database
# The generator compiled me from the Iroha Instruction Database!
# Please don't edit me directly!  >//w//<
# Copyright (c) 2026 pushfq, anakatt, and contributors
# Database tables adapted for C by the Iroha generator.
# SPDX-License-Identifier: CC-BY-4.0
# https://creativecommons.org/licenses/by/4.0/

cmake_minimum_required(VERSION 3.15)
project(nyasm LANGUAGES C)

option(IROHA_ENABLE_SIMD_PROCESSING "Use SIMD supported by the compiler target" ON)

add_library(nyasm
    src/internal.h
    src/ir.inc
    src/ir.c
    src/forms.c
    src/registers.c
    src/flags.c
    src/features.c
    src/symbolic.c
    src/decode_tables.inc
    src/decode_nt.inc
    src/decode.c
    src/encode_tables.inc
    src/encode_nt.inc
    src/encode.c
    src/format.inc
    src/format_emit.inc
    src/format.c
    include/impl/iform.inc
    include/impl/op.inc
    include/impl/symbol.inc
    include/impl/service.inc
    include/impl/memory_space.inc
    include/impl/bank.inc
    include/impl/source.inc
    include/impl/space.inc
    include/impl/stage.inc
    include/impl/error.inc
    include/impl/reject.inc
    include/impl/escape.inc
    include/impl/mnemonic.inc
    include/impl/physical.inc
    include/impl/register_class.inc
    include/impl/register_file.inc
    include/impl/flag_scope.inc
    include/impl/feature.inc
    include/impl/chip.inc
    include/impl/constants.inc
    include/impl/atom.inc
    include/iroha/enums.h
    include/iroha/base.h
    include/iroha/symbolic.h
    include/iroha/arch.h
    include/iroha/ir.h
    include/iroha/pipeline.h
    include/iroha/registers.h
    include/iroha/flags.h
    include/iroha/features.h
    include/iroha/encoding.h
    include/iroha/syntax.h
    include/iroha/details.h
    include/iroha/instruction.h
    include/iroha/prefixes.h
    include/iroha.h
)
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
