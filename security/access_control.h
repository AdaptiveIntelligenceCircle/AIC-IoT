// access_control.h
// Simple capability / access notes for AIC-IoT.
// Experimental – November 2026
//
// This is not a complete IAM system. It only provides a minimal
// structure so that access decisions can be made explicit and
// auditable before an action reaches the Ethical Kernel.

#pragma once 

#include <string>
#include <vector>
#include <unordered_set>

namespace aic {
namespace iot {
namespace security {

// Very small role / capability model for experiments.
enum class Capability {
    ReadSensor,
    SendData,
    Actuate,
    Configure,
    Subscribe,
    Publish
};

struct Principal {
    std::string id;                     // device, service, or user id
    std::unordered_set<Capability> capabilities;
    bool is_human = false;
};

// AccessControlList is deliberately simple.
// Real deployments would replace this with a more rigorous system.
class AccessControlList {
public:
    void add_principal(const Principal& p);
    void remove_principal(const std::string& id);

    bool has_capability(const std::string& principal_id,
                        Capability cap) const;

    // Returns true only if the principal exists and holds the capability.
    // Does not replace ethical evaluation; it is a pre-filter only.
    bool check(const std::string& principal_id, Capability cap) const;

private:
    std::vector<Principal> principals_;
};

}  // namespace security
}  // namespace iot
}  // namespace aic

#endif  // AIC_IOT_ACCESS_CONTROL_H