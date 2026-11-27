#pragma once 

#include <string> 
#include <vector> 

#include "ethical_iot_node.h"
using namespace std; 

namespace aic :: iot 
{
    struct DataPayload {
        string classification; 
        vector<uint8_t> bytes; 
        string content_type; 
    }; 

    // Result of a data transfer attempt... 
    struct TransferResult 
    {
        bool success = false; 
        EvaluationResult ethical_result; 
        string note; 
    }; 

    // It only enforces that any transfer is first evaluated ethically.. 
    class DataFlowHelper {
    public:
    explicit DataFlowHelper(EthicalIoTNode* node);

    // Request permission to send data out of the node.
    TransferResult request_outbound(const DataPayload& payload,
                                    const string& destination,
                                    const string& requester);

    // Request permission to accept data into the node.
    TransferResult request_inbound(const DataPayload& payload,
                                   const string& source,
                                   const string& requester);

    private:
    EthicalIoTNode* node_;  // non-owning
    }; 
}