// coap_ethical.h
// Ethical wrapper concepts for CoAP-style interactions.
// Experimental – November 2026

#ifndef AIC_IOT_COAP_ETHICAL_H
#define AIC_IOT_COAP_ETHICAL_H

#include "../core/ethical_iot_node.h"
#include <string>
#include <vector>
#include <cstdint>

namespace aic {
namespace iot {
namespace protocols {

enum class CoapMethod {
    GET,
    POST,
    PUT,
    DELETE,
    OTHER
};

struct CoapRequest {
    CoapMethod method = CoapMethod::OTHER;
    string path;
    vector<uint8_t> payload;
    string data_classification = "public";
    bool confirmable = true;
};

struct CoapEthicalResult {
    bool allowed = false;
    EvaluationResult ethical;
    string note;
};

// EthicalCoapGate only performs ethical evaluation.
// Actual CoAP encoding / transport is out of scope here.
class EthicalCoapGate {
public:
    explicit EthicalCoapGate(EthicalIoTNode* node);

    CoapEthicalResult check_request(const CoapRequest& req,
                                    const string& requester);

private:
    EthicalIoTNode* node_;
};

}  // namespace protocols
}  // namespace iot
}  // namespace aic

#endif  // AIC_IOT_COAP_ETHICAL_H