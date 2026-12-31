FROM ubuntu:24.04
RUN apt-get update && apt-get install -y --no-install-recommends \
      build-essential cmake ninja-build git python3 gdb-multiarch clang lld verilator yosys device-tree-compiler \
      gcc-riscv64-unknown-elf picolibc-riscv64-unknown-elf gcc-riscv64-linux-gnu libc6-dev-riscv64-cross flex bison bc gcc-mingw-w64-x86-64 qemu-system-misc qemu-user \
    && rm -rf /var/lib/apt/lists/*
