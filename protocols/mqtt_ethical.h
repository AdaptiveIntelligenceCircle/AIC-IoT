// mqtt_ethical.h
// Ethical wrapper concepts for MQTT-style messaging.
// Experimental – November 2026
//
// This is not a full MQTT client. It only defines the ethical gate
// that should sit in front of any publish / subscribe operation.

#pragma once 

#include "../core/ethical_iot_node.h"
using namespace std; 

#include <string> 
#include <vector> 

#include <cstdint> 

namespace aic :: iot 
{
    struct MqttMessage 
    {
        string addr; 
        vector<unit8_t> payload; 
        string data_classification = "public";
        uint8_t qos = 0; 
        bool retain = false; 
    }; 

    struct MqttEthicalResult 
    {
        bool allowed = false; 
        EvaluationResult ethical;
        string note; 
    };

    // EthicalMqTTGate does not perform network I/O 

    class EthicalMqttGate {
    public:
    explicit EthicalMqttGate(EthicalIoTNode* node);

    // Evaluate a publish request.
    MqttEthicalResult check_publish(const MqttMessage& msg,
                                    const string& requester);

    // Evaluate a subscribe request.
    MqttEthicalResult check_subscribe(const string& topic,
                                      const string& data_classification,
                                      const string& requester);

    private:
    EthicalIoTNode* node_;  // non-owning
};
}