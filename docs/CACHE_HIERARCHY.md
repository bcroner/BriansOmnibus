# BriansOmnibus Multi-Core Cache Hierarchy & Chiplet Interconnect Note

> A design note for a larger multi-chiplet system. What is built today is in `hardware/`: 2 KB write-through L1 caches per hart on one shared bus, with no L2 or L3.

## 1. Private L1 vs. Shared L2/L3 Cache Sizing
* **Private Per-Core L1 (1–3 Cycle Hit Latency):** Keep L1 caches private to each `RV64GC` core (`64 KB L1I + 64 KB L1D` up to `128 KB`) rather than sharing a massive L1 across 4 cores. Sharing a large L1 increases SRAM wire delay, port contention, and tag-lookup latency beyond a single clock cycle.
* **Shared Chiplet L2 Cache (8–16 MB per 4-Core Chiplet):** Place the high-density shared SRAM in a unified, non-blocking L2 cache (`8–12 cycles` latency) serving all 4 cores on each `BriansOmnibus` die, with hardware MESI/MOESI cache coherency.
* **System-Level L3 / Last-Level Cache (32–64 MB):** Back both 4-core `BriansOmnibus` chiplets (8 cores total) with a shared system-level cache so `BriansChip` (AI accelerator) and `BWGFGPU` (DDG/ray-tracing units) exchange tensors and `BriansDB` `.bdb` manifolds without redundant DRAM copies.

## 2. Multi-Chiplet Fabric Topology
* **Compute Complex:** `2x BriansOmnibus` chiplets (`8x RV64GC` cores total) + `1x BriansChip` AI accelerator + `2x BWGFGPU` dies.
* **Die-to-Die Interconnect:** Coherent **UCIe** (Universal Chiplet Interconnect Express) links providing unified 64-bit physical address visibility across CPU, AI, and DDG graphics engines.
