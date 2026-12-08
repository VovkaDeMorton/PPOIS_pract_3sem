#include <iostream>
#include <memory>
#include <string>
#include <limits>
#include "EventBus.h"
#include "RuleEngine.h"
#include "EventQueue.h"
#include "DeviceRegistry.h"
#include "ScenarioManager.h"
#include "Logger.h"
#include "Lamp.h"
#include "Thermostat.h"
#include "MotionSensor.h"
#include "DoorLock.h"
#include "Alarm.h"

// --- Правила для RuleEngine ---
// Действие: включить лампу (в реальности тут был бы поиск устройства по имени)
class TurnOnLampAction : public Action {
    Lamp* lamp;
public:
    explicit TurnOnLampAction(Lamp* l) : lamp(l) {}
    void execute() override {
        if (lamp) lamp->turnOn();
    }
};

class AlwaysTrue : public Condition {
public:
    bool isSatisfied(const Event& event) const override { return true; }
};

void printMenu() {
    std::cout << "\n=== SMART HOME MANAGEMENT ===\n";
    std::cout << "1. Show all device statuses\n";
    std::cout << "2. Toggle Living Room Lamp\n";
    std::cout << "3. Change Thermostat Temperature\n";
    std::cout << "4. Toggle Front Door Lock\n";
    std::cout << "5. Arm/Disarm Security Alarm\n";
    std::cout << "6. SIMULATE MOTION (Triggers Alarm & RuleEngine)\n";
    std::cout << "7. Activate 'Night' Scenario\n";
    std::cout << "8. Test Event Queue (Batch processing)\n";
    std::cout << "0. Save & Exit\n";
    std::cout << "Choice: ";
}

int main() {
    EventBus bus;
    DeviceRegistry registry;
    RuleEngine engine(bus);
    EventQueue queue;
    ScenarioManager scenarios;

    // 1. Инициализация всех устройств
    auto lamp = std::make_unique<Lamp>("Living Room Lamp", bus);
    auto thermo = std::make_unique<Thermostat>("Main Thermostat", bus, 22);
    auto sensor = std::make_unique<MotionSensor>("Hall Sensor", bus);
    auto door = std::make_unique<DoorLock>("Front Door", bus);
    auto alarm = std::make_unique<Alarm>("Security Alarm", bus);

    // Сохраняем сырые указатели для быстрого доступа в меню
    Lamp* lampPtr = lamp.get();
    Thermostat* thermoPtr = thermo.get();
    MotionSensor* sensorPtr = sensor.get();
    DoorLock* doorPtr = door.get();
    Alarm* alarmPtr = alarm.get();

    // Добавляем в реестр
    registry.addDevice(std::move(lamp));
    registry.addDevice(std::move(thermo));
    registry.addDevice(std::move(sensor));
    registry.addDevice(std::move(door));

    // Сигнализацию подписываем на движение отдельно
    bus.subscribe(alarmPtr, "MotionDetected");
    registry.addDevice(std::move(alarm));

    // Загружаем сохранённое состояние до подписки логгера
    if (registry.loadState("savegame.txt")) {
        std::cout << "Previous state loaded from savegame.txt\n";
    }

    // 2. Подключаем Logger (консоль + файл)
    Logger logger;
    logger.addOutput(std::make_unique<ConsoleOutput>());
    logger.addOutput(std::make_unique<FileOutput>("smart_home.log"));
    bus.subscribe(&logger);

    // 3. Настройка правил (RuleEngine)
    auto condition = std::make_shared<AlwaysTrue>();
    auto action = std::make_shared<TurnOnLampAction>(lampPtr);
    auto motionRule = std::make_shared<Rule>(condition, action, "MotionDetected");
    engine.addRule(motionRule); // При движении лампа включается

    // 4. Настройка сценариев (ScenarioManager)
    scenarios.registerScenario("Night", [&]() {
        std::cout << "[Scenario] Executing 'Night': Turning off lights, locking doors, arming alarm.\n";
        lampPtr->turnOff();
        doorPtr->lock();
        alarmPtr->arm();
    });

    int choice = -1;
    while (choice != 0) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                registry.printAllStatuses();
                break;
            case 2:
                if (lampPtr->isTurnedOn()) {
                    lampPtr->turnOff();
                } else {
                    lampPtr->turnOn();
                }
                std::cout << lampPtr->getStatus() << "\n";
                break;
            case 3: {
                int newTemp;
                std::cout << "Enter new temperature: ";
                if (std::cin >> newTemp) {
                    thermoPtr->setTemperature(newTemp);
                    std::cout << thermoPtr->getStatus() << "\n";
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
            case 4:
                if (doorPtr->isDoorLocked()) {
                    doorPtr->unlock();
                } else {
                    doorPtr->lock();
                }
                std::cout << doorPtr->getStatus() << "\n";
                break;
            case 5:
                if (alarmPtr->getIsArmed()) {
                    alarmPtr->disarm();
                } else {
                    alarmPtr->arm();
                }
                std::cout << alarmPtr->getStatus() << "\n";
                break;
            case 6:
                std::cout << "\n>>> Simulating motion in the hall...\n";
                sensorPtr->detectMotion();
                break;
            case 7:
                scenarios.activateScenario("Night");
                break;
            case 8: {
                std::cout << "\n>>> Pushing 3 events to Queue...\n";
                queue.push(Event("MotionDetected"));
                queue.push(Event("TemperatureChanged"));
                queue.push(Event("MotionDetected"));
                std::cout << "Queue size: " << queue.size() << ". Processing...\n";
                queue.processAll(bus);
                break;
            }
            case 0:
                std::cout << "Saving state and exiting...\n";
                registry.saveState("savegame.txt");
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
    }

    bus.unsubscribe(&logger);
    return 0;
}
