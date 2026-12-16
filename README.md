<p align="center">
  <img src="images/banner.png" alt="nyasm" width="720">
</p>

nyasm is a C11 library for decoding, encoding, formatting and symbolically evaluating machine instructions.
It supports **x86** (16, 32 and 64-bit), **AArch64**, **AArch32** (A32 and Thumb) and **RISC-V** (RV32 and RV64).

## Use with CMake

Add the nyasm checkout to your project and include `<iroha.h>` in your code.

```cmake
add_subdirectory(nyasm)
target_link_libraries(my_app PRIVATE iroha::nyasm)
```

## Examples

```sh
cmake -S . -B build -DNYASM_EXAMPLES=ON
cmake --build build
./build/examples/encode
./build/examples/decode
./build/examples/symbols
./build/examples/info 48 01 d8
./build/examples/symbolic
```

Run `info` without arguments for an x86-64 sample. Use `-16`, `-32`, `-64`, `-a32`, `-thumb`,
`-a64`, `-rv32` or `-rv64` to choose a mode. Each mode has a sample, or you can supply hex bytes
in instruction order.

```sh
./build/examples/info -a64 00 04 00 91
./build/examples/info -rv64 13 05 15 00
./build/examples/info MPX=1 f3 0f 1b 04 24
./build/examples/info -i 48 01 d8
```

In the interactive example, enter `set rax 41`, `set rbx 1`, then `run` to see the sum and flags.
Use `help` for commands and `quit` to exit.

## License

The nyasm code and examples are licensed under the [Apache License, Version 2.0](LICENSE).
The generated instruction tables are adapted from the Iroha database by pushfq, anakatt and contributors
under [CC BY 4.0](LICENSES/CC-BY-4.0.txt). See [NOTICE](NOTICE) for attribution.
