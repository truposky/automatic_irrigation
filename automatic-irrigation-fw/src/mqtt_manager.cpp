#include "mqtt_manager.h"


MqttManager::MqttManager(const char *broker, int port):_mqttClient(&wifiClient){
    this->_broker = broker;
    this->_port = port;
    this->_clientId = "automatic-irrigation-client";
}
bool MqttManager::disconnect()
{
    this->_mqttClient.stop();
    return true;
}
bool MqttManager::connect()
{
    this->_mqttClient.setId(this->_clientId.c_str());
     //this->_mqttClient.setUsernamePassword("ale", "alejandria12");
    int result =  this->_mqttClient.connect(this->_broker, this->_port);
    if(result !=1)
    {
        return false;
    }
    return true;
}

bool MqttManager::publish(const char *topic, const char *payload)
{
   this->_mqttClient.beginMessage(topic);
    this->_mqttClient.write((const uint8_t*)payload, strlen(payload));
    int result = this->_mqttClient.endMessage();
    if(result !=1)
    {
        return false;
    }
    return true;
}

bool MqttManager::subscribe(const char *topic)
{
    return false;
}

bool MqttManager::onMqttMessage(int messageSize)
{
    return false;
}

bool MqttManager::burstPublish(const char *topic, const char *payload)
{
    if(this->connect()) {
        this->publish(topic, payload);
        this->disconnect();
        return true;
    }
    return false;
}
