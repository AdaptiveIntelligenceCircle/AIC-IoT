// custom_protocol.h
// Generic ethical gate for custom / proprietary IoT protocols.
// Experimental – November 2026

#pragma once 

#include "../core/ethical_iot_node.h"
#include <string>
#include <vector>
#include <map>

namespace aic {
namespace iot {
namespace protocols {

// A deliberately generic message so different custom protocols
// can map into the same ethical evaluation path.
struct CustomMessage {
    std::string protocol_name;          // e.g. "vendor-x-v1"
    std::string operation;              // e.g. "read", "write", "command"
    std::string resource;               // target resource or endpoint
    std::string data_classification = "public";
    std::vector<uint8_t> payload;
    std::map<std::string, std::string> metadata;
};

struct CustomProtocolResult {
    bool allowed = false;
    EvaluationResult ethical;
    std::string note;
};

// EthicalCustomProtocolGate forces every custom protocol message
// through the same ethical node interface.
class EthicalCustomProtocolGate {
public:
    explicit EthicalCustomProtocolGate(EthicalIoTNode* node);

    CustomProtocolResult check_message(const CustomMessage& msg,
                                       const std::string& requester);

private:
    EthicalIoTNode* node_;
};

}  // namespace protocols
}  // namespace iot
}  // namespace aic

#endif  // AIC_IOT_CUSTOM_PROTOCOL_H