#include <iostream>
#include <memory>
#include "EventBus.h"
#include "RuleEngine.h"
#include "DeviceRegistry.h"
#include "Lamp.h"
#include "Thermostat.h"
#include "MotionSensor.h"
#include "DoorLock.h"
#include "Alarm.h"
#include "EventQueue.h"

// --- Твои классы для RuleEngine ---
class PrintAction : public Action {
public:
    void execute() override { 
        std::cout << "[RuleEngine] ACTION: Turning on the light!\n"; 
    }
};

class AlwaysTrue : public Condition {
public:
    bool isSatisfied(const Event& event) const override { return true; }
};

int main() {
    EventBus bus;
    DeviceRegistry registry;
    RuleEngine engine(bus);

    // 1. Создаем устройства
    registry.addDevice(std::make_unique<Lamp>("Living Room Lamp", bus));
    registry.addDevice(std::make_unique<Thermostat>("Main Thermostat", bus));
    registry.addDevice(std::make_unique<MotionSensor>("Hall Sensor", bus));
    registry.addDevice(std::make_unique<DoorLock>("Front Door", bus));
    
    auto alarm = std::make_unique<Alarm>("Security Alarm", bus);
    bus.subscribe(alarm.get(), "MotionDetected"); 
    registry.addDevice(std::move(alarm));

    // 2. Создаем ПРАВИЛО
    auto condition = std::make_shared<AlwaysTrue>();
    auto action = std::make_shared<PrintAction>();
    auto motionRule = std::make_shared<Rule>(condition, action, "MotionDetected");
    
    engine.addRule(motionRule);

    // 3. Тестируем
    std::cout << "Turning on lamp manually...\n";
    dynamic_cast<Lamp*>(registry.getDevice("Living Room Lamp"))->turnOn();

    std::cout << "\nSimulating motion...\n";
    dynamic_cast<MotionSensor*>(registry.getDevice("Hall Sensor"))->detectMotion();

    registry.printAllStatuses();

    // --- Тест EventQueue и Мьютексов ---
    std::cout << "\n--- Testing EventQueue ---\n";
    EventQueue eq;
    eq.push(Event("MotionDetected")); // Кидаем событие в очередь
    eq.push(Event("TempChanged"));
    
    std::cout << "Events in queue: " << eq.size() << "\n";
    std::cout << "Processing queue...\n";
    eq.processAll(bus); // Вызываем срабатывание правил и устройств
    
    return 0;
}