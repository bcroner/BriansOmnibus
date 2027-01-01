#!/usr/bin/env python3
"""Write the device tree for the BriansOmnibus SoC.

    python3 software/linux/make_dts.py --harts 4 --ram-mb 64 > omnibus.dts

Describes what the RTL implements: RV64IMAFDC harts with Sv39, the SiFive-style
CLINT and PLIC, a 16550 UART on PLIC source 10 (as on QEMU's `virt`), and RAM at 0x8000_0000.
OpenSBI's generic platform and Linux find every device from this tree. The vector subset is not
listed: it lacks parts of RVV 1.0 that Linux and its programs would rely on.
"""
import argparse

ap = argparse.ArgumentParser()
ap.add_argument("--harts", type=int, default=4)
ap.add_argument("--ram-mb", type=int, default=64)
ap.add_argument("--timebase", type=int, default=10_000_000,
                help="mtime ticks per second (mtime counts clock cycles)")
ap.add_argument("--bootargs", default="console=ttyS0 earlycon=sbi")
a = ap.parse_args()

ISA_EXT = ["i", "m", "a", "f", "d", "c", "zicsr", "zifencei", "zicntr"]

cpus = []
for h in range(a.harts):
    exts = ", ".join(f'"{e}"' for e in ISA_EXT)
    cpus.append(f"""        cpu{h}: cpu@{h} {{
            device_type = "cpu";
            reg = <{h}>;
            status = "okay";
            compatible = "bcroner,omnibus", "riscv";
            riscv,isa = "rv64imafdc_zicsr_zifencei_zicntr";
            riscv,isa-base = "rv64i";
            riscv,isa-extensions = {exts};
            mmu-type = "riscv,sv39";
            cpu{h}_intc: interrupt-controller {{
                #interrupt-cells = <1>;
                interrupt-controller;
                compatible = "riscv,cpu-intc";
            }};
        }};""")

clint_irqs = " ".join(f"&cpu{h}_intc 3 &cpu{h}_intc 7" for h in range(a.harts))
plic_irqs = " ".join(f"&cpu{h}_intc 11 &cpu{h}_intc 9" for h in range(a.harts))
ram = a.ram_mb << 20

print(f"""/dts-v1/;

/ {{
    #address-cells = <2>;
    #size-cells = <2>;
    compatible = "bcroner,omnibus-soc";
    model = "BriansOmnibus, {a.harts} hart(s)";

    chosen {{
        bootargs = "{a.bootargs}";
        stdout-path = "/soc/serial@10000000";
    }};

    cpus {{
        #address-cells = <1>;
        #size-cells = <0>;
        timebase-frequency = <{a.timebase}>;

{chr(10).join(cpus)}
    }};

    memory@80000000 {{
        device_type = "memory";
        reg = <0x0 0x80000000 0x{ram >> 32:x} 0x{ram & 0xFFFFFFFF:08x}>;
    }};

    poweroff {{                              // OpenSBI powers off through the test finisher
        compatible = "syscon-poweroff";
        regmap = <&finisher>;
        offset = <0x0>;
        value = <0x5555>;
    }};

    soc {{
        #address-cells = <2>;
        #size-cells = <2>;
        compatible = "simple-bus";
        ranges;

        clint@2000000 {{
            compatible = "sifive,clint0", "riscv,clint0";
            reg = <0x0 0x02000000 0x0 0x10000>;
            interrupts-extended = <{clint_irqs}>;
        }};

        plic: interrupt-controller@c000000 {{
            compatible = "sifive,plic-1.0.0", "riscv,plic0";
            reg = <0x0 0x0c000000 0x0 0x4000000>;
            #address-cells = <0>;
            #interrupt-cells = <1>;
            interrupt-controller;
            riscv,ndev = <31>;
            interrupts-extended = <{plic_irqs}>;
        }};

        finisher: finisher@100000 {{
            compatible = "sifive,test1", "sifive,test0", "syscon";
            reg = <0x0 0x00100000 0x0 0x1000>;
        }};

        serial@10000000 {{
            compatible = "ns16550a";
            reg = <0x0 0x10000000 0x0 0x100>;
            clock-frequency = <{a.timebase}>;
            current-speed = <115200>;
            reg-shift = <0>;
            reg-io-width = <1>;
            interrupt-parent = <&plic>;
            interrupts = <10>;
        }};
    }};
}};""")
