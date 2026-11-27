#pragma once 
#include <string> 
#include <vector> 

#include <optional>
#include <cstdint> 
using namespace std; 

namespace aic :: iot 
{
    // Result of an ethical evaluation.. 
    // Prefer fail-closed: when in doubt, deny or require human review.. 
    enum class EthicalDecision 
    {
        Allow, 
        Deny, 
        NeedHuman // Requires explicit human judgment.. 
    }; 

    // Simple structured reason for logging and audit.. 
    struct EthicalReason 
    {
        string code; 
        string message; 
        bool is_critical = false; 
    }; 

    // Context passed into ethical evaluation..
    struct ActionContext 
    {
        string device_id; 
        string action_type; 

        string data_classification; 
        bool involves_human_subject = false;
        bool crosses_trust_boundary = false; 
        
        string requester; 
        uint64_t timestamp_ms = 0 ; 
    }; 
    
    // Outcome of evaluating an action.. 
    struct EvaluationResult 
    {
        EthicalDecision decision = EthicalDecision :: Deny; 
        vector<EthicalReason> reasons; 
        optional<string> human_review_ticket; 
    }; 

    // Forward declaration - actual Ethical Kernel interface would be injected.. 
    class IEthicalKernel 
    {
        public: 
        virtual ~IEthicalKernel() = default; 
        virtual EvaluationResult evaluate(const ActionContext &ctx) = 0;  
    }; 

    // Core Ethical Iot node.. 
    class EthicalIoTNode 
    {
        public: 
        EthicalIoTNode(string node_id, IEthicalKernel* kernel);

    // Non-copyable for clarity (nodes should be explicitly managed).
    EthicalIoTNode(const EthicalIoTNode&) = delete;
    EthicalIoTNode& operator=(const EthicalIoTNode&) = delete;

    const string& id() const;

    // Attempt to perform an action. Returns evaluation result.
    // Caller must respect the decision (especially Deny / NeedHuman).
    EvaluationResult request_action(const ActionContext& ctx);

    // Record that a human has reviewed a previously NeedHuman action.
    // This does not automatically allow the action; it only records review.
    void record_human_review(const string& ticket_id,
                             bool approved,
                             const string& reviewer_note);

    // Basic health / status (for monitoring, not for trust decisions).
    bool is_active() const;
    void set_active(bool active);

private:
    string node_id_;
    IEthicalKernel* kernel_;     // non-owning; lifetime managed externally
    bool active_ = true;

    // Internal helper to enforce fail-closed when kernel is missing or fails.
    EvaluationResult fail_closed(const string& reason_code,
                                 const string& message) const;
    }; 
}