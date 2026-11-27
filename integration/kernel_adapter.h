// kernel_adapter.h
// Adapter between AIC-IoT and an Ethical Kernel implementation.
// Experimental – November 2026
//
// This header defines a thin, explicit boundary. It does not implement
// a full Ethical Kernel. It only shows how IoT code should call one.

#pragma once 
#include "../core/ethical_iot_node.h"
#include <string> 
#include <memory> 

using namespace std; 

namespace aic :: iot 
{
    // Minimal abstract kernel that IoT components depend on.
    // Concrete kernels (IBCS-derived or otherwise) should implement this.
    class EthicalKernelAdapter : public IEthicalKernel {
    public:
    EthicalKernelAdapter() = default;
    ~EthicalKernelAdapter() override = default;

    // Evaluate an action context.
    // Implementations must default to Deny or NeedHuman when uncertain.
    EvaluationResult evaluate(const ActionContext& ctx) override;

    // Optional: bind a human-readable name for logging.
    void set_kernel_name(const string& name);
    const string& kernel_name() const;

    protected:
    string kernel_name_ = "unspecified-kernel";
    };
}