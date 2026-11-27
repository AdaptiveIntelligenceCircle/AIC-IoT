// iot_simulator.h
// Lightweight simulation helpers for AIC-IoT experiments.
// Experimental – November 2026
//
// This is not a network simulator or digital twin platform.
// It only provides minimal structures so that ethical gating
// and device interactions can be exercised in controlled tests.

#ifndef AIC_IOT_IOT_SIMULATOR_H
#define AIC_IOT_IOT_SIMULATOR_H

#include "../core/ethical_iot_node.h"
#include "../core/device_manager.h"
#include <string>
#include <vector>
#include <functional>

namespace aic {
namespace iot {
namespace simulation {

// A single simulated event that can be fed into the system.
struct SimEvent {
    std::string node_id;
    std::string action_type;
    std::string data_classification = "public";
    bool involves_human_subject = false;
    std::string requester = "simulator";
};

// Result of running one simulated event.
struct SimEventResult {
    std::string node_id;
    EvaluationResult ethical;
    bool executed = false;   // true only if decision was Allow
    std::string note;
};

// Very small event-driven simulator.
// It does not model physics, radio, or time with high fidelity.
class IoTSimulator {
public:
    explicit IoTSimulator(DeviceManager* manager);

    // Enqueue an event (does not run it yet).
    void enqueue(const SimEvent& event);

    // Run all queued events in order. Returns results.
    std::vector<SimEventResult> run_all();

    // Run a single event immediately.
    SimEventResult run_one(const SimEvent& event);

    // Optional callback after each event (for logging / assertions).
    void set_post_event_hook(std::function<void(const SimEventResult&)> hook);

private:
    DeviceManager* manager_;  // non-owning
    std::vector<SimEvent> queue_;
    std::function<void(const SimEventResult&)> post_hook_;
};

}  // namespace simulation
}  // namespace iot
}  // namespace aic

#endif  // AIC_IOT_IOT_SIMULATOR_H