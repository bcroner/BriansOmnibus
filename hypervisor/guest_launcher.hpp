#pragma once
// Whole-system guests, run by QEMU. omnibus_lift translates single programs; an operating system
// needs a complete machine, and QEMU emulates one on any host (with KVM when the guest matches it).
//
// Files, under $OMNIBUS_VM_DIR (default ./omnibus_vms):
//   linux/Image                 RISC-V Linux kernel          linux/disk.qcow2   optional root disk
//   win11/disk.qcow2            installed Windows 11 x64     win11/OVMF_VARS.fd its UEFI variables
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include <sys/wait.h>
#include <unistd.h>

namespace omnibus::hypervisor {

struct LaunchPlan {
    std::string                           guest;
    std::string                           missing;     // non-empty: why it cannot start
    std::vector<std::vector<std::string>> helpers;     // run to completion first
    std::vector<std::string>              command;
    std::vector<std::string>              make_dirs;
};

class GuestLauncher {
public:
    explicit GuestLauncher(std::string vm_dir = env("OMNIBUS_VM_DIR", "./omnibus_vms")) : dir_(std::move(vm_dir)) {}

    [[nodiscard]] LaunchPlan plan(std::string_view guest) const {
        LaunchPlan p;
        p.guest = guest;
        if (guest == "linux") {
            const std::string image = dir_ + "/linux/Image", disk = dir_ + "/linux/disk.qcow2";
            if (!exists(image)) p.missing = "no kernel at " + image;
            std::string args = "console=ttyS0 earlycon=sbi";
            p.command = {"qemu-system-riscv64", "-machine", "virt", "-cpu", "rv64,v=true,vlen=512", "-smp", "4", "-m", "4G", "-kernel", image, "-nographic"};
            if (exists(disk)) {
                args += " root=/dev/vda rw";
                add(p.command, {"-drive", "file=" + comma(disk) + ",if=none,id=d0,format=qcow2", "-device", "virtio-blk-device,drive=d0"});
            }
            add(p.command, {"-append", args});
        } else if (guest == "win11") {
            const std::string d = dir_ + "/win11", disk = d + "/disk.qcow2", vars = d + "/OVMF_VARS.fd", tpm = d + "/tpm";
            const std::string code = env("OMNIBUS_OVMF_CODE", "/usr/share/OVMF/OVMF_CODE_4M.ms.fd");
            for (auto& [f, what] : {std::pair{disk, "disk image"}, std::pair{vars, "UEFI variable store"}, std::pair{code, "UEFI firmware (OVMF)"}})
                if (!exists(f) && p.missing.empty()) p.missing = std::string("no ") + what + " at " + f;
            p.make_dirs = {tpm};
            p.helpers = {{"swtpm", "socket", "--tpm2", "--tpmstate", "dir=" + tpm, "--ctrl", "type=unixio,path=" + tpm + "/sock", "--terminate", "--daemon"}};
            p.command = {"qemu-system-x86_64", "-machine", "q35,smm=on"};
#if defined(__x86_64__)
            if (::access("/dev/kvm", R_OK | W_OK) == 0) add(p.command, {"-accel", "kvm", "-cpu", "host"});
            else
#endif
                add(p.command, {"-accel", "tcg,thread=multi", "-cpu", "max"});
            add(p.command, {"-smp", "4", "-m", "8G",
                "-global", "driver=cfi.pflash01,property=secure,value=on",
                "-drive", "if=pflash,format=raw,unit=0,readonly=on,file=" + comma(code), "-drive", "if=pflash,format=raw,unit=1,file=" + comma(vars),
                "-chardev", "socket,id=tpmc,path=" + comma(tpm) + "/sock", "-tpmdev", "emulator,id=tpm0,chardev=tpmc", "-device", "tpm-crb,tpmdev=tpm0",
                "-drive", "file=" + comma(disk) + ",if=none,id=nv0,format=qcow2", "-device", "nvme,serial=OMNIBUS,drive=nv0", "-device", "virtio-gpu-pci", "-device", "qemu-xhci", "-device", "usb-tablet"});
        } else if (guest == "macos") {
            p.missing = "not started from here: macOS may only be virtualised on Apple computers, with Apple's Virtualization framework (see BriansTriadOS)";
        } else throw std::invalid_argument("unknown guest: " + std::string(guest) + " (linux, win11 or macos)");
        return p;
    }

    // Starts the guest and returns its process id.
    static pid_t start(const LaunchPlan& p) {
        if (!p.missing.empty()) throw std::runtime_error(p.guest + ": " + p.missing);
        for (auto& d : p.make_dirs) std::filesystem::create_directories(d);
        for (auto& h : p.helpers) if (int rc = wait(spawn(h)); rc != 0) throw std::runtime_error(h[0] + " failed with status " + std::to_string(rc));
        return spawn(p.command);
    }
    static int wait(pid_t pid) {
        int st = 0;
        while (::waitpid(pid, &st, 0) < 0) if (errno != EINTR) return -1;
        return WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
    }
    // One line that can be pasted into a shell.
    static std::string shell_line(const std::vector<std::string>& c) {
        std::string s;
        for (auto& a : c) {
            if (!s.empty()) s += ' ';
            if (!a.empty() && a.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_=.,/:") == std::string::npos) { s += a; continue; }
            s += '\'';
            for (char ch : a) if (ch == '\'') s += "'\\''"; else s += ch;
            s += '\'';
        }
        return s;
    }

private:
    std::string dir_;
    static std::string env(const char* n, const char* fallback) { const char* v = std::getenv(n); return v && *v ? v : fallback; }
    static bool exists(const std::string& f) { std::error_code e; return std::filesystem::exists(f, e); }
    static std::string comma(const std::string& s) { std::string r; for (char c : s) { r += c; if (c == ',') r += c; } return r; }   // QEMU escapes , as ,,
    static void add(std::vector<std::string>& v, std::vector<std::string> more) { v.insert(v.end(), more.begin(), more.end()); }
    static pid_t spawn(const std::vector<std::string>& c) {
        std::vector<char*> argv;
        for (auto& a : c) argv.push_back(const_cast<char*>(a.c_str()));
        argv.push_back(nullptr);
        pid_t pid = ::fork();
        if (pid < 0) throw std::runtime_error(std::string("fork: ") + std::strerror(errno));
        if (pid == 0) {
            ::execvp(argv[0], argv.data());
            const char* why = std::strerror(errno);
            for (const char* t : {argv[0] + 0, const_cast<char*>(": "), const_cast<char*>(why), const_cast<char*>("\n")}) if (::write(2, t, std::strlen(t)) < 0) break;
            ::_exit(127);
        }
        return pid;
    }
};

} // namespace omnibus::hypervisor
