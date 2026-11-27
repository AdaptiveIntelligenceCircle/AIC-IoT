#pragma once 

#include <string> 
#include <memory> 
using namespace std; 

#include <unordered_map>
#include <vector> 
#include "ethical_iot_node.h"

namespace aic :: iot 
{
    public: 
    explicit DeviceManager(IEthicalKernel * shared_kernel); 

    // Create and register a new node. Returns false if ID already exists..
    bool register_node(const string &node_id); 

    // remove a node from the registry.. 
    bool unregister_node(const string &node_id); 

    // Get a non-owning pointer to a node (nullptr if not found).. 
    EthicalIoTNode *get_node(const string &node_id); 

    // List all registered node Ids.. 
    vector<string> list_nodes() const; 

    EvaluationResult request_action_on_node(const string &node_id, const ActionContext &ctx); 

    private: 
    IEthicalKernel *kernel_; // non-owning.. 
    unordered_map<string, unique_ptr<EthicalIoTNode>> nodes_; 
}