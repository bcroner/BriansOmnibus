# BriansOmnibus

A RISC-V processor and a binary translator designed together, so that x86-64 and ARM64 programs run well on RISC-V.

Translated x86 and ARM code is slow on ordinary RISC-V for two reasons: RISC-V has no condition flags, and its memory ordering is weaker than x86's. BriansOmnibus puts both in hardware (**X-Omnibus**: one-instruction x86/ARM flags, and a switch to x86 total store order) and has a translator that uses them.

```mermaid
flowchart LR
    subgraph Host["Build machine"]
        PE["Windows .exe / .dll<br/>(x86-64)"] --> LIFT
        MO["macOS Mach-O<br/>(ARM64)"] --> LIFT
        LIFT["omnibus_lift<br/>translator"]
    end
    subgraph SoC["omnibus_soc.sv"]
        subgraph CL["omnibus_quad_cluster.sv: 4 harts, coherent L1s"]
            CPU["omnibus_rv64_cpu.sv<br/>RV64GC + vectors, M/S/U, Sv39<br/>+ X-Omnibus flags + TSO"]
        end
        DEV["UART, PLIC, timers, SMC trap unit,<br/>BriansBonerCores accelerator"]
    end
    LIFT -- "X-Omnibus code" --> CL
    LIFT -- "--portable: plain RV64GCV" --> Q["QEMU or any<br/>RV64GCV machine"]
    CL --- DEV
```

## Status

What works, checked by CI on every push:

- **Real programs, end to end.** 50 C functions are compiled into a Windows x86-64 DLL (MinGW GCC) and a macOS ARM64 dylib (Clang), translated, and run. Every result and every byte of memory matches the same source compiled natively. This is repeated at `-O0` to `-O3` and `-Os`, and for x86 with SSE4.1 and AVX2.
- **On the processor itself.** All 50 also run on the SoC RTL in simulation, with the same results.
- **Translated Windows and Mac code runs as Linux programs on the core, using the flag and ordering hardware.** On four harts, the x86-64 and ARM64 versions of all 50 functions ran at the same time as six stress programs, with results identical to native ([boot log](docs/linux-smp-boot.log)). A kernel patch (`software/linux/patches/`) gives every program its own flags, memory ordering and vector registers, and keeps them across preemption, signals, `fork` and `exec`.
- **It boots Linux.** OpenSBI 1.6, Linux 6.12 and a BusyBox shell built against glibc run on the SoC RTL, answer typed commands and power off cleanly. Floating point done by `awk` prints the same digits as on an x86 PC. This works with one hart ([boot log](docs/linux-boot.log)) and with all four; CI boots one.
- **The core** is RV64GC with machine, supervisor and user modes, Sv39 virtual memory, physical memory protection (16 regions of 4 KB or more) and two debug triggers. It passes all 246 official riscv-tests for those features, with fixed and random memory delays; that includes the user-level suites under virtual memory with demand paging.
- **The FPU is pipelined**: nine stages, one operation per cycle, with dependencies tracked per register. Vector elements stream through the same unit.
- **Floating point is IEEE 754**, single and double, scalar and vector, with all rounding modes, subnormals and exception flags. Random programs, covering every operation and long chains of dependent ones, give the same results and flags on the RTL and on QEMU, as do random integer vector programs.
- **Total store order is real.** In a two-hart litmus test, stores are seen out of order with `CSR 0x7C0 = 0` and never with `CSR 0x7C0 = 1`.
- **Self-modifying code** traps before the store happens, so a translation can be dropped in time.
- **One firmware image** boots all four harts on QEMU's `virt` machine and on the RTL.

What the hardware buys: cycles spent in translated code on the RTL, 37 integer functions, 4 rounds each.

| Guest | X-Omnibus | Portable RV64 | Saved |
| :--- | ---: | ---: | ---: |
| x86-64 | 252,408 | 330,435 (339,741 with the fences x86 ordering needs) | 24% (26%) |
| ARM64 | 322,557 | 423,667 | 24% |

Both columns merge compare-and-branch pairs. Without that (`--no-fuse`) the x86 saving is 40%. Floating-point code is not in the table: a new operation can start every cycle, but one that needs the previous result waits for the nine-stage pipeline. These are small functions on a simple core with a 2-cycle memory model; they show the effect of the instructions, not the speed of a product.

### What it does not do

- **It does not run Windows or macOS on the RISC-V core.** `omnibus_lift` translates user-level code from one image. Imported functions, system calls, exceptions and threads are not provided. An operating system needs a complete emulated PC, which `omnibusd` starts with QEMU.
- Translated programs on Linux are still only translated *functions*: see the first point. A debugger cannot see the X-Omnibus registers, and core dumps leave them out.
- Missing from the core: the hypervisor extension, Sv48 and address-space IDs.
- The translator covers the instructions compilers commonly emit, not all of x86 or ARM. Anything else is reported by address and stops the build (see below). Jump tables are not followed: the translator points out such jumps, and one that leaves the translated code stops at `EBREAK`. Compile with `-fno-jump-tables` to avoid them.
- x86's AF flag, x87, MMX, AVX-512, segment registers and 8/16-bit locked operations are not supported; on ARM, V12-V15 are not. Floating-point NaN sign bits can differ from real hardware.
- Vector support is the subset the translator emits (LMUL = 1, no masked operations, no half precision, no widening floating point), not the whole V extension. Linux is therefore not told about it.
- Nothing has been taped out. See [Silicon](#silicon) for what has been measured and what has not.
- No DRM/KMS display output: the surface switcher keeps track of which guest is in front and hands the buffer to a sink you attach.

## Build

Needs CMake 3.20, a C++20 compiler and Verilator 5 (or `-DOMNIBUS_ENABLE_VERILATOR=OFF`).

```bash
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure
```

Tests whose cross tools are missing are reported as skipped. The full set needs `riscv64-unknown-elf-gcc`, `riscv64-linux-gnu-gcc`, `x86_64-w64-mingw32-gcc`, `clang`, `ld64.lld`, `qemu-riscv64`, `qemu-system-riscv64` and `dtc`; `.devcontainer/` has them all. To add the riscv-tests, configure with `-DRISCV_TESTS_DIR=<checkout>`.

## Silicon

The hart has been taken to SkyWater 130 nm standard cells with open tools (Yosys, OpenSTA, OpenROAD). Typical corner (25 °C, 1.8 V), 11 ns clock requested:

| | How far | Clock | Area |
| :--- | :--- | ---: | ---: |
| FPU | placed and routed: 0 design-rule and 0 antenna violations in the router | 90.7 MHz | 0.45 mm² |
| Whole hart | placed, clock tree built, globally routed; wire delays **estimated** | 66 MHz | 10.3 mm² of cells |

- Cells alone, without wires, the longest path inside any single block is under 9 ns. What limits the whole hart is signals travelling between blocks: the worst one runs from the memory stage into the page-table walker.
- **The gates do what the RTL does.** With the hart replaced by its synthesized netlist, the SoC passes all 135 riscv-tests that run in physical memory, and two random vector and two random floating-point programs give QEMU's results exactly. Linux has not been booted on the gates: that would take days to simulate.
- **What this is not.** **The whole hart has no finished layout.** Global routing completed with slight congestion; detailed routing of its million cells ran out of time on a GitHub runner (4 cores, 3.5 hours) in its first passes, still far from clean, so it is not known whether it would finish. There is also no slow-corner timing, and nothing has been manufactured. The two 4 KB caches are made of flip-flops, not SRAM, and take a third of the area. The four-hart SoC around the hart has not been synthesized.

```bash
hardware/synth/synth.sh omnibus_rv64_cpu sky130_fd_sc_hd__tt_025C_1v80.lib work      # area and longest paths
hardware/synth/gatesim.sh work                                                       # a simulator with that netlist as the hart
```

`.github/workflows/gds_tapeout.yml` does the placement and routing. Trying to route the whole hart takes hours, so that runs only when started by hand.

## Use

**Translate a function and run it:**

```bash
build/compiler/omnibus_lift mylib.dll --portable --elf out.elf --call gcd --args 1071,462
qemu-riscv64 -cpu rv64,v=true,vlen=512 out.elf; echo $?      # low byte of the result
```

`--bin` and `--header` write a flat image and a table of its functions for linking into your own program; `compiler/tests/driver.c` shows how. Without `--portable` the output uses X-Omnibus and needs this core.

If something cannot be translated, nothing is written and the reason is printed:

```text
  0x80401007: unsupported x86-64 instruction: f a2
error: 1 problem(s); nothing written (see --allow-unsupported)
```

**Run a bare-metal ELF on the SoC RTL:**

```bash
build/hardware/omnibus_sim program.elf --stats          # --trace prints every retired instruction
```

`hardware/sim/sw/` has the start-up code, linker script and examples.

**Boot Linux on the RTL:**

```bash
LIFT=build/compiler/omnibus_lift software/linux/build.sh   # fetches and builds OpenSBI, Linux and BusyBox
XOMNIBUS=1 tools/boot_linux.sh build/hardware/omnibus_sim1 build/linux/linux1.bin
```

This needs `flex`, `bison`, `bc`, `dtc` and `riscv64-linux-gnu-gcc` with its static glibc. Leave out `LIFT` and `XOMNIBUS` to skip the translated programs, which also need the MinGW and Clang cross compilers. `omnibus_sim1` is the SoC with one hart, which simulates faster. The boot, the test commands and the shutdown take 219 million cycles, half an hour or more of simulation. For four harts, build with `HARTS=4` and pass `omnibus_sim`, `linux4.bin` and `4`. With `qemu` in place of the simulator, the same image runs on QEMU.

**The daemon:**

```bash
build/hypervisor/omnibusd --status                      # KVM, io_uring, which guests are ready
build/hypervisor/omnibusd --boot win11 --dry-run        # print the QEMU and TPM commands
build/hypervisor/omnibusd --snapshot ram.bin ram.igdc   # and --restore
```

`--boot linux` starts RISC-V Linux and `--boot win11` starts Windows 11 on an emulated PC, from files you supply (listed in `hypervisor/guest_launcher.hpp`). macOS is not started from here.

## X-Omnibus

Custom-0 (`0x0B`), R-type. Results are zero-extended from the operand size.

| funct3 | Operation |
| :--- | :--- |
| 0, 1 | `ADD.F`, `SUB.F` |
| 2, 3, 4 | `AND.F`, `OR.F`, `XOR.F` |
| 5 | `SETcc rd`: 1 if the condition in the rs2 field holds. 0-15 are x86 condition codes, 16-31 are 16 + the ARM condition |

| funct7 | Meaning |
| :--- | :--- |
| `[1:0]` | operand size: 0 = 64, 1 = 32, 2 = 16, 3 = 8 bits |
| `[2]` | use the carry (ADC, SBB) |
| `[3]` | ARM carry rule: C = no borrow |
| `[4]` | leave CF alone (INC, DEC) |

| CSR | Meaning |
| :--- | :--- |
| `0x800` (`0x7C0` in machine mode) | bit 0: 0 = RVWMO, 1 = total store order |
| `0x801` (`0x7C1` in machine mode) | flags: `[0]` SF/N, `[1]` ZF/Z, `[2]` CF/C, `[3]` OF/V, `[4]` PF |
| `0x5C0` (supervisor) | bit 0: user mode may use X-Omnibus; bit 1: it has changed the two above since this bit was cleared |

A store to a watched page traps with `mcause` 24 and the guest address in `mtval`.

## Memory map

| Address | Device |
| :--- | :--- |
| `0x0010_0000` | Test finisher |
| `0x0200_0000` | CLINT: software interrupts and timers |
| `0x0C00_0000` | PLIC: UART on source 10, M and S mode of every hart |
| `0x1000_0000` | UART (16550) |
| `0x2000_0000` | SMC trap unit and page-watch table (registers listed in `omnibus_soc.sv`) |
| `0x3000_0000` | AppleSMC window, answered by the host side |
| `0x3000_1000` | VirtIO window, answered by the host side |
| `0x3000_2000` | BriansBonerCores 3SAT/2SAT accelerator |
| `0x8000_0000` | RAM |

## Layout

| Path | Contents |
| :--- | :--- |
| `hardware/` | RTL, simulator, bare-metal tests |
| `compiler/` | Loader, x86-64 and ARM64 front ends, RV64 assembler, translation cache |
| `software/linux/` | Linux image: kernel configuration, device tree, root file system |
| `hypervisor/` | Firmware, KVM and io_uring code, guest launcher, snapshots, surface switching |
| `tools/` | End-to-end test scripts |
| `docs/` | Design notes, including plans that are not built |

## License

Copyright (C) 2026 Brian Edward Croner / RZN AI, LLC.

BriansOmnibus, hardware and software, is licensed under the **GNU Affero General Public License, version 3 only** (`AGPL-3.0-only`; full text in `LICENSE`). Anyone who distributes a modified version, or lets people use one over a network, must offer them its source under the same license. For commercial silicon IP or proprietary licensing, contact [RZN AI, LLC](https://rznai.com).

The FPU's arithmetic, the compressed-instruction expander, the PLIC, the UART and the Linux configuration come from [BriansRISCV](https://github.com/bcroner/BriansRISCV) and the 3SAT/2SAT accelerator (`hardware/boner_cores/`) from [BriansBonerCores](https://github.com/bcroner/BriansBonerCores), both also under the AGPL.

Release v0.1.0 was published under Apache-2.0 OR GPL-3.0-only and stays available under those terms.

To cite this work, see `CITATION.cff`.
