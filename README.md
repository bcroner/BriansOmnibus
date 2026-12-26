# BriansOmnibus

**Unified Multi-ISA RISC-V (`RV64GC` + `RVV 1.0` + `H`-Extension) Hardware & Software Architecture**

`BriansOmnibus` is a full-stack hardware/software co-design repository enabling a custom 5-stage pipelined RISC-V processor and System-on-Chip (`omnibus_soc.sv`) to accelerate `x86_64` and `ARM64` (AArch64) execution at the silicon level. It runs **Linux**, **Windows 11 Pro**, and **macOS (XNU)** concurrently on a single RISC-V core complex over a shared Linux KVM/`io_uring` and `virtio` DMA-BUF fabric with instant `Super+Tab` zero-copy framebuffer switching.

---

## System Architecture

```mermaid
flowchart TB
    subgraph GuestOS["Concurrent Guest Environments (Zero-Copy Framebuffers)"]
        LIN["Linux (Native RV64GC)"]
        WIN["Windows 11 Pro (x86_64 / ARM64 + EDK II + swtpm)"]
        MAC["macOS XNU (ARM64 + Virtual AppleSMC)"]
    end

    subgraph Hypervisor["Hypervisor & Compositor Layer (hypervisor/)"]
        OMNIBUSD["omnibusd Control Daemon"]
        KVM["KvmIoUringRunner (/dev/kvm + io_uring SQE/CQE)"]
        DRM["DrmWaylandBackend (evdev Super+Tab -> DRM/KMS Plane Flip)"]
        IGDC["IgdcSnapshotCompressor (Lossless VM RAM Snapshots)"]
    end

    subgraph Compiler["AOT / JIT Binary Translation Engine (compiler/)"]
        LOAD["UniversalBinaryLoader (PE/COFF & Mach-O 64)"]
        LIFT["MultiISALifter (x86_64 / ARM64 -> RV64GC + CSR)"]
        JIT["DynamicJITCache (4KB Page-Indexed + SMC Invalidation)"]
    end

    subgraph Silicon["BriansOmnibus Multi-ISA RISC-V SoC (hardware/)"]
        SOC["omnibus_soc.sv (Unified Bus + MMIO Decoder)"]
        CPU["omnibus_rv64_cpu.sv (5-Stage Pipeline + Forwarding)"]
        DEC["omnibus_decoder.sv (RV64 + Custom-0 X-Omnibus)"]
        EXT["omnibus_isa_ext.sv (CSR 0x7C0 TSO + CSR 0x7C1 Flags)"]
        VEC["omnibus_vector_bridge.sv (AVX2 / NEON -> 512b RVV 1.0)"]
        MMU["omnibus_mmu.sv (Two-Stage TLB + Hardware SMC Write-Trap)"]
    end

    LIN & WIN & MAC --> DRM
    WIN & MAC --> LOAD --> LIFT --> JIT
    OMNIBUSD --> KVM & DRM & IGDC & JIT
    KVM <--> SOC
    SOC --> CPU & MMU
    CPU --> DEC & EXT & VEC
    MMU -- "SMC IRQ (0x7C0)" --> KVM
```

---

## Custom Hardware CSR & MMIO Map

| Address / Range | Name | Description |
| :--- | :--- | :--- |
| **`CSR 0x7C0`** | `OMNIBUS_MEM_MODE` | Hardware memory-ordering toggle (`0` = RVWMO for RV64/ARM64, `1` = Total Store Ordering for `x86_64`) |
| **`CSR 0x7C1`** | `OMNIBUS_FLAGS` | Single-cycle hardware shadow status register (`[3]=OF/V`, `[2]=CF/C`, `[1]=ZF/Z`, `[0]=SF/N`) |
| **`Opcode 0x0B`** | `X-Omnibus Custom-0` | Executes 64-bit ALU arithmetic while atomically latching `x86` `EFLAGS` / `ARM` `NZCV` bits |
| **`0x3000_0000`** | `MMIO_APPLESMC` | Memory-mapped Virtual `AppleSMC` (`REV `, `OSK0`, `OSK1`) and DeviceTree bridge for XNU |
| **`0x3000_1000`** | `MMIO_VIRTIO` | Unified `virtio-gpu` DMA-BUF, `virtio-blk`, and `virtio-net` MMIO doorbell window |

---

## Repository & 17-Target Verification Matrix

### 1. Silicon & RTL Simulation (`hardware/` — Verilator + SystemVerilog)
* `tb_omnibus_isa_ext` — Verifies dynamic `CSR 0x7C0` TSO switching and `CSR 0x7C1` shadow flag capture.
* `tb_vector_bridge` — Verifies 256-bit `AVX2` (`YMM0–15`) and 128-bit `ARM NEON` (`V0–31`) register mapping onto 512-bit `RVV 1.0`.
* `tb_rv64_core` — Verifies unified core execution combining scalar ALU, ISA extensions, and vector register file.
* `tb_decoder` — Verifies RV64GC, CSR, and `Custom-0` (`0x0B`) instruction decoding.
* `tb_rv64_cpu` — Verifies 5-stage pipelined execution (`IF -> ID -> EX -> MEM -> WB`) with EX/MEM data forwarding.
* `tb_mmu` — Verifies Two-Stage TLB (`GVA -> GPA -> HPA`) translation and hardware self-modifying code (`SMC`) write traps.
* `tb_soc` — Verifies top-level SoC integration (`omnibus_rv64_cpu` + `omnibus_mmu` + `AppleSMC`/`VirtIO` MMIO decoding).

### 2. Multi-ISA Compiler & Dynamic JIT (`compiler/` — C++20)
* `lifter_test` — Verifies `x86_64` and `ARM64` instruction lifting into native `RV64GC` machine code.
* `binary_loader_test` — Verifies Windows `PE/COFF` (`MZ`/`PE`) and macOS `Mach-O 64` executable header parsing.
* `jit_cache_test` — Verifies 4KB page-indexed translation caching and hardware SMC trap eviction.

### 3. Hypervisor, Compositor & Firmware (`hypervisor/` — C++20 & Bash)
* `omnibusd` (`--self-test`) — Unified hypervisor control daemon orchestrating JIT, SMC traps, compositor switching, and snapshots.
* `kvm_runner_test` — Verifies `/dev/kvm` vCPU exit handling (`KVM_EXIT_MMIO`, `OmnibusSmcIrq`) and `io_uring` SQE/CQE loops.
* `tab_switcher_test` — Verifies zero-copy `virtio-gpu` DMA-BUF surface switching across Linux, Windows 11 Pro, and macOS.
* `hotkey_daemon_test` — Verifies `Super+Tab` and `Super+F1/F2/F3` hotkey interception.
* `drm_backend_test` — Verifies Linux `/dev/input/event*` (`evdev`) packet ingestion and DRM/KMS atomic plane commits.
* `applesmc_test` — Verifies XNU `AppleSMC` key emulation and DeviceTree overlay generation.
* `igdc_snapshot_test` — Verifies lossless `IGDC` (`BriansDB`) VM memory snapshot compression and restoration.

---

## Build & Run

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DOMNIBUS_ENABLE_VERILATOR=ON
cmake --build . -j\$(nproc)
./hypervisor/omnibusd --self-test
```
