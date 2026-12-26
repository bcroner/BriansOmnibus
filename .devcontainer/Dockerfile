FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    cmake \
    ninja-build \
    git \
    ca-certificates \
    python3 \
    verilator \
    yosys \
    device-tree-compiler \
    qemu-system-misc \
    qemu-utils \
    swtpm \
    swtpm-tools \
    gcc-riscv64-linux-gnu \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspaces/BriansOmnibus
CMD ["/bin/bash"]
