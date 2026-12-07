#pragma once
#include "Device.h"

class Lamp : public Device {
private:
    bool isOn;

public:
    Lamp(std::string name, EventBus& bus);
    
    void turnOn() override;
    void turnOff() override;
    bool isTurnedOn() const { return isOn; }
    std::string getType() const override { return "Lamp"; }
    std::string getStatus() const override;
};