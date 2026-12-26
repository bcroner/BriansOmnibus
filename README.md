# BriansOmnibus

**Unified Multi-ISA RISC-V (`RV64GC` + `RVV 1.0` + `H`-Extension) Hardware & Software Architecture**

`BriansOmnibus` is a full-stack hardware/software co-design repository enabling a 4-core SMP pipelined RISC-V processor and System-on-Chip (`omnibus_quad_cluster.sv` / `omnibus_soc.sv`) to accelerate `x86_64` and `ARM64` (AArch64) execution at the silicon level. It runs **Linux**, **Windows 11 Pro**, and **macOS (XNU)** concurrently over a shared Linux KVM/`io_uring` and `virtio` DMA-BUF fabric with instant `Super+Tab` zero-copy framebuffer switching.

---

## System Architecture

```mermaid
flowchart TB
    subgraph GuestOS["Concurrent Guest Environments (Zero-Copy Framebuffers)"]
        LIN["Hart 0: Linux (Native RV64GC)"]
        WIN["Hart 1: Windows 11 Pro (x86_64 / ARM64 + EDK II + swtpm)"]
        MAC["Hart 2: macOS XNU (ARM64 + Virtual AppleSMC)"]
        WRK["Hart 3: Dynamic JIT & IGDC Snapshot Worker"]
    end

    subgraph Hypervisor["Hypervisor, Firmware & Telemetry (hypervisor/)"]
        OMNIBUSD["omnibusd CLI Daemon (--boot-all / --switch-os / --snapshot)"]
        TUI["omnibus_tui Live Telemetry Dashboard"]
        KVM["LinuxKvmIoctlBackend + KvmIoUringRunner (/dev/kvm + io_uring)"]
        DRM["DrmWaylandBackend (evdev Super+Tab -> DRM/KMS Plane Flip)"]
        IGDC["IgdcSnapshotCompressor (Lossless VM RAM Snapshots)"]
        FW["OpenSBI Zero-Stage M-Mode Firmware (omnibus_fw.elf + omnibus_board.dtb)"]
    end

    subgraph Compiler["AOT / JIT Binary Translation Engine (compiler/)"]
        CLI["omnibus_lift CLI (PE/COFF & Mach-O -> RV64GC + RVV 1.0)"]
        LOAD["UniversalBinaryLoader (PE/COFF & Mach-O 64)"]
        LIFT["MultiISALifter + MultiISAVectorLifter (AVX2 / NEON -> RVV 1.0)"]
        JIT["DynamicJITCache (4KB Page-Indexed + SMC Invalidation)"]
    end

    subgraph Silicon["BriansOmnibus 4-Core Multi-ISA RISC-V SoC (hardware/)"]
        SMP["omnibus_quad_cluster.sv (4-Core SMP + MOESI Snoop)"]
        SOC["omnibus_soc.sv (Unified Bus + MMIO Decoder)"]
        CPU["omnibus_rv64_cpu.sv (5-Stage Pipeline + Forwarding)"]
        DEC["omnibus_decoder.sv (RV64 + Custom-0 X-Omnibus)"]
        EXT["omnibus_isa_ext.sv (CSR 0x7C0 TSO + CSR 0x7C1 Flags)"]
        VEC["omnibus_vector_bridge.sv (AVX2 / NEON -> 512b RVV 1.0)"]
        MMU["omnibus_mmu.sv (Two-Stage TLB + Hardware SMC Write-Trap)"]
    end

    LIN & WIN & MAC & WRK --> DRM
    WIN & MAC --> CLI --> LOAD --> LIFT --> JIT
    OMNIBUSD & TUI --> KVM & DRM & IGDC & JIT
    FW --> SMP
    KVM <--> SOC
    SMP --> CPU & MMU
    SOC --> CPU & MMU
    CPU --> DEC & EXT & VEC
    MMU -- "SMC IRQ (0x7C0)" --> KVM
```

---

## Live Telemetry Console (`omnibus_tui`)

```text
+=============================================================================+

|        BRIANSOMNIBUS MULTI-ISA RISC-V HYPERVISOR TELEMETRY CONSOLE          |
+=============================================================================+

| HART | WORKLOAD               | ACTIVE ISA   | CSR 0x7C0 (TSO) | RVV VLEN   |
+------+------------------------+--------------+-----------------+------------+

|  0   | Linux RV64 Host        | RV64GC+RVV   | 0 (Weak RVWMO)  | 512-bit    |
|  1   | Windows 11 Pro         | x86_64->RV64 | 1 (Strict x86)  | 512-bit    |
|  2   | macOS (XNU Guest)      | ARM64->RV64  | 0 (Weak RVWMO)  | 512-bit    |
|  3   | JIT / IGDC Worker      | RV64GC+RVV   | 0 (Weak RVWMO)  | 512-bit    |
+------+------------------------+--------------+-----------------+------------+

| ACTIVE DISPLAY SURFACE (Super+Tab / Super+F1..F3):                          |
|   OS: Windows 11 Pro           | DMA-BUF FD: 11   | RES: 3840x2160          |
+-----------------------------------------------------------------------------+

| JIT & MMU TELEMETRY:                                                        |
|   Cached Blocks: 2      | Cache Hits: 2        | SMC Page Traps: 0          |
+=============================================================================+
```

---

## Custom Hardware CSR & MMIO Map

| Address / Range | Name | Description |
| :--- | :--- | :--- |
| **`CSR 0x7C0`** | `OMNIBUS_MEM_MODE` | Hardware memory-ordering toggle (`0` = RVWMO for RV64/ARM64, `1` = Total Store Ordering for `x86_64`) |
| **`CSR 0x7C1`** | `OMNIBUS_FLAGS` | Single-cycle hardware shadow status register (`[3]=OF/V`, `[2]=CF/C`, `[1]=ZF/Z`, `[0]=SF/N`) |
| **`Opcode 0x0B`** | `X-Omnibus Custom-0` | Executes 64-bit ALU arithmetic while atomically latching `x86` `EFLAGS` / `ARM` `NZCV` bits |
| **`0x1000_0000`** | `MMIO_UART0` | NS16550A early serial console (`115200` baud) for M-mode and Linux earlycon output |
| **`0x2000_0000`** | `MMIO_MMU_SMC_TRAP` | Hardware Two-Stage MMU self-modifying code write-trap status & faulting GPA aperture |
| **`0x3000_0000`** | `MMIO_APPLESMC` | Memory-mapped Virtual `AppleSMC` (`REV `, `OSK0`, `OSK1`) and DeviceTree bridge for XNU |
| **`0x3000_1000`** | `MMIO_VIRTIO` | Unified `virtio-gpu` DMA-BUF, `virtio-blk`, and `virtio-net` MMIO doorbell window |

---

## Complete 25-Target Verification Matrix

### 1. Silicon & RTL Simulation (`hardware/` — Verilator + Yosys RTL-to-GDSII)
* `tb_omnibus_isa_ext` — Verifies dynamic `CSR 0x7C0` TSO switching and `CSR 0x7C1` shadow flag capture.
* `tb_vector_bridge` — Verifies 256-bit `AVX2` (`YMM0–15`) and 128-bit `ARM NEON` (`V0–31`) register mapping onto 512-bit `RVV 1.0`.
* `tb_rv64_core` — Verifies unified core execution combining scalar ALU, ISA extensions, and vector register file.
* `tb_decoder` — Verifies RV64GC, CSR, and `Custom-0` (`0x0B`) instruction decoding.
* `tb_rv64_cpu` — Verifies 5-stage pipelined execution (`IF -> ID -> EX -> MEM -> WB`) with EX/MEM data forwarding.
* `tb_mmu` — Verifies Two-Stage TLB (`GVA -> GPA -> HPA`) translation and hardware self-modifying code (`SMC`) write traps.
* `tb_soc` — Verifies top-level SoC integration (`omnibus_rv64_cpu` + `omnibus_mmu` + `AppleSMC`/`VirtIO` MMIO decoding).
* `tb_quad_cluster` — Verifies 4-core SMP retirement, MOESI L1 snoop invalidation mask, and cross-core SMC IRQs.

### 2. Multi-ISA Compiler & Dynamic JIT (`compiler/` — C++20)
* `omnibus_lift` (`--self-test` / CLI) — Translates Windows `PE/COFF` & macOS `Mach-O` binaries into native `RV64GC` + `RVV 1.0` images.
* `lifter_test` — Verifies `x86_64` and `ARM64` scalar instruction lifting into native `RV64GC` machine code.
* `vector_lifter_test` — Verifies `AVX2` (`VADDPS`/`VMOVAPS`) and `ARM NEON` (`FADD.4S`) SIMD lifting into `RVV 1.0` (`vfadd.vv`).
* `binary_loader_test` — Verifies Windows `PE/COFF` (`MZ`/`PE`) and macOS `Mach-O 64` executable header parsing.
* `jit_cache_test` — Verifies 4KB page-indexed translation caching and hardware SMC trap eviction.

### 3. Hypervisor, Bare-Metal Firmware & Compositor (`hypervisor/` — C17 / C++20 / RISC-V ASM)
* `omnibusd` (`--self-test` / `--boot-all` / `--switch-os` / `--snapshot` / `--benchmark-jit`) — Unified hypervisor CLI control daemon.
* `omnibus_tui` (`--snapshot-frame` / `--interactive`) — Live per-hart ISA, `CSR 0x7C0`, JIT, and DMA-BUF telemetry dashboard.
* `kvm_runner_test` — Verifies `/dev/kvm` vCPU exit handling (`KVM_EXIT_MMIO`, `OmnibusSmcIrq`) and `io_uring` SQE/CQE loops.
* `linux_kvm_test` — Verifies Linux `/dev/kvm` `ioctl` & `io_uring_setup` lifecycle with macOS dry-run fallback.
* `tab_switcher_test` — Verifies zero-copy `virtio-gpu` DMA-BUF surface switching across Linux, Windows 11 Pro, and macOS.
* `hotkey_daemon_test` — Verifies `Super+Tab` and `Super+F1/F2/F3` hotkey interception.
* `drm_backend_test` — Verifies Linux `/dev/input/event*` (`evdev`) packet ingestion and DRM/KMS atomic plane commits.
* `applesmc_test` — Verifies XNU `AppleSMC` key emulation and DeviceTree overlay generation.
* `igdc_snapshot_test` — Verifies lossless `IGDC` (`BriansDB`) VM memory snapshot compression and restoration.
* `opensbi_platform_test` — Verifies M-mode `CSR 0x7C0` initialization and `H`-extension trap delegation (`medeleg`/`mideleg`).
* `build_riscv_payload.sh` — Cross-compiles bare-metal `omnibus_fw.elf` (`riscv64-linux-gnu-gcc`) and `omnibus_board.dtb` (`dtc`).
* `verify_qemu_boot.sh` — Boots `omnibus_fw.elf` + `omnibus_board.dtb` on a 4-core `qemu-system-riscv64` machine and verifies UART boot telemetry.

---

## Build, Cross-Compile & QEMU Boot

```bash
# 1. Build all C/C++20 tools & Verilator RTL testbenches
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DOMNIBUS_ENABLE_VERILATOR=ON
cmake --build . -j$(nproc)
cd ..

# 2. Cross-compile bare-metal RISC-V M-mode firmware & Device Tree Blob
./hypervisor/edk2_riscv/build_riscv_payload.sh ./build/riscv_payload

# 3. Boot 4-core SMP RISC-V firmware under QEMU
./hypervisor/edk2_riscv/verify_qemu_boot.sh ./build/riscv_payload

# 4. Launch interactive telemetry dashboard
./build/hypervisor/omnibus_tui --interactive
```

---

## License & Citation

Dual-licensed under **Apache-2.0 OR GPL-3.0-only** (`LICENSE`). See `CITATION.cff` for academic and engineering citation metadata (**Brian Edward Croner / RZN AI, LLC**).
