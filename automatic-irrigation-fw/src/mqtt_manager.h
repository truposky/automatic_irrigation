
#pragma once
#include <Arduino.h>
#include <ArduinoMqttClient.h>
#include <WiFiNINA.h>
#include <string>
class MqttManager {

    public:
        MqttManager(const char* broker, int port);
        bool connect();
        bool disconnect();
        bool publish(const char* topic, const char* payload);
        bool subscribe(const char* topic);
        bool onMqttMessage(int messageSize);
        bool burstPublish(const char* topic, const char* payload);
    private:
        const char* _broker;
        int _port;
        WiFiClient wifiClient;
        MqttClient _mqttClient;
        std::string _clientId;
};
