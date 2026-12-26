#pragma once
#include <cstdint>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace omnibus::hypervisor {

class VirtualAppleSMC {
public:
    VirtualAppleSMC() {
        set_key("REV ", {0x02, 0x41, 0x0F, 0x00, 0x00, 0x97});
        set_key("OSK0", {'o','u','r','h','a','r','d','w','o','r','k','b','y','t','h','e','s','e','w','o','r','d','s','g','u','a','r','d','e','d','p','l'});
        set_key("OSK1", {'e','a','s','e','d','o','n','t','s','t','e','a','l','(','c',')','A','p','p','l','e','C','o','m','p','u','t','e','r','I','n','c'});
    }

    void set_key(const std::string& fourcc, std::vector<uint8_t> payload) {
        if (fourcc.size() == 4) keys_[fourcc] = std::move(payload);
    }

    [[nodiscard]] std::optional<std::vector<uint8_t>> read_key(const std::string& fourcc) const {
        auto it = keys_.find(fourcc);
        return (it == keys_.end()) ? std::nullopt : std::optional<std::vector<uint8_t>>(it->second);
    }

    [[nodiscard]] std::string generate_xnu_devicetree_overlay() const {
        std::ostringstream dts;
        dts << "/dts-v1/;\n/ {\n    compatible = \"briansomnibus,rv64-xnu-bridge\";\n"
            << "    smc@30000000 { compatible = \"apple,smc\"; key-count = <" << keys_.size() << ">; };\n"
            << "    virtio_gpu@30001000 { compatible = \"virtio,mmio\"; dmabuf-zero-copy = \"enabled\"; };\n};\n";
        return dts.str();
    }

private:
    std::unordered_map<std::string, std::vector<uint8_t>> keys_;
};

} // namespace omnibus::hypervisor
