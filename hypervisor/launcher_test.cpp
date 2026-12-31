#include "check.hpp"
#include "guest_launcher.hpp"
#include <fstream>

int main() {
    using namespace omnibus::hypervisor;
    namespace fs = std::filesystem;
    char tmpl[] = "/tmp/omnibus, vms_XXXXXX";                       // a space and a comma, on purpose
    CHECK(::mkdtemp(tmpl) != nullptr);
    const std::string dir = tmpl;
    GuestLauncher l(dir);
    CHECK(!l.plan("linux").missing.empty() && !l.plan("win11").missing.empty() && !l.plan("macos").missing.empty());
    bool threw = false;
    try { (void)l.plan("beos"); } catch (const std::invalid_argument&) { threw = true; }
    CHECK(threw);
    threw = false;
    try { (void)GuestLauncher::start(l.plan("linux")); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);

    fs::create_directories(dir + "/linux");
    std::ofstream(dir + "/linux/Image") << 'x';
    std::ofstream(dir + "/linux/disk.qcow2") << 'x';
    auto p = l.plan("linux");
    CHECK(p.missing.empty() && p.command[0] == "qemu-system-riscv64");
    bool escaped = false;
    for (auto& a : p.command) escaped |= a.find("omnibus,, vms_") != std::string::npos;
    CHECK(escaped);
    CHECK(GuestLauncher::shell_line({"a b", "it's", "x=1,y"}) == "'a b' 'it'\\''s' x=1,y");

    LaunchPlan t;
    t.guest = "t"; t.make_dirs = {dir + "/made"}; t.helpers = {{"true"}}; t.command = {"sh", "-c", "exit 7"};
    CHECK(GuestLauncher::wait(GuestLauncher::start(t)) == 7 && fs::exists(dir + "/made"));
    t.helpers = {{"false"}}; threw = false;
    try { (void)GuestLauncher::start(t); } catch (const std::runtime_error&) { threw = true; }
    CHECK(threw);
    fs::remove_all(dir);
    std::puts("[PASS] guest launcher");
}
