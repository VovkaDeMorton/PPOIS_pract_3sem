#include <gtest/gtest.h>
#include <cstdio>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "EventBus.h"
#include "DeviceRegistry.h"
#include "Lamp.h"
#include "Thermostat.h"
#include "MotionSensor.h"
#include "DoorLock.h"
#include "Alarm.h"
#include "Logger.h"
#include "ConfigParser.h"
#include "ScenarioManager.h"
#include "CommandParser.h"

namespace {
    class EventCounter : public EventListener {
    public:
        int count = 0;
        std::string lastType;
        void onEvent(const Event& event) override {
            ++count;
            lastType = event.getType();
        }
    };

    class MemoryLogOutput : public LogOutput {
    public:
        std::vector<std::string> messages;
        void write(const std::string& message) override {
            messages.push_back(message);
        }
    };
}

// --- 1. Тесты устройств ---

TEST(AppDevicesTest, DoorLockAndThermostat) {
    EventBus bus;
    DoorLock lock("Front Door", bus);
    EXPECT_TRUE(lock.isDoorLocked());

    lock.unlock();
    EXPECT_FALSE(lock.isDoorLocked());
    lock.turnOn(); // lock()
    EXPECT_TRUE(lock.isDoorLocked());

    Thermostat thermo("Main", bus, 20);
    EXPECT_EQ(thermo.getTemperature(), 20);
    thermo.setTemperature(25);
    EXPECT_EQ(thermo.getTemperature(), 25);
    EXPECT_NE(thermo.getStatus().find("25C"), std::string::npos);
}

TEST(AppDevicesTest, MotionSensorPublishesOnlyWhenEnabled) {
    EventBus bus;
    EventCounter counter;
    bus.subscribe(&counter, "MotionDetected");

    MotionSensor sensor("Hall", bus, true);
    sensor.detectMotion();
    EXPECT_EQ(counter.count, 1);

    sensor.disable();
    sensor.detectMotion();
    EXPECT_EQ(counter.count, 1); // выключен — событие не ушло
}

TEST(AppDevicesTest, AlarmReactsOnlyWhenArmed) {
    EventBus bus;
    Alarm alarm("Security", bus);
    bus.subscribe(&alarm, "MotionDetected");

    // Снимаем с охраны — движение не должно включать тревогу
    alarm.disarm();
    EXPECT_FALSE(alarm.getIsArmed());
    bus.publish(Event("MotionDetected"));
    EXPECT_FALSE(alarm.getIsActive());

    // Ставим на охрану — движение включает тревогу
    alarm.arm();
    EXPECT_TRUE(alarm.getIsArmed());
    bus.publish(Event("MotionDetected"));
    EXPECT_TRUE(alarm.getIsActive());

    // Сброс тревоги
    alarm.reset();
    EXPECT_FALSE(alarm.getIsActive());
    EXPECT_TRUE(alarm.getIsArmed());
}

TEST(AppDevicesTest, LampToggleAndEvents) {
    EventBus bus;
    EventCounter counter;
    bus.subscribe(&counter);

    Lamp lamp("Living Room Lamp", bus);
    EXPECT_FALSE(lamp.isTurnedOn());
    EXPECT_NE(lamp.getStatus().find("OFF"), std::string::npos);

    lamp.turnOn();
    EXPECT_TRUE(lamp.isTurnedOn());
    EXPECT_EQ(counter.count, 1);
    EXPECT_EQ(counter.lastType, "LampTurnedOn");

    // Повторное включение не должно слать лишнее событие
    lamp.turnOn();
    EXPECT_EQ(counter.count, 1);

    lamp.turnOff();
    EXPECT_FALSE(lamp.isTurnedOn());
    EXPECT_EQ(counter.count, 2);
    EXPECT_EQ(counter.lastType, "LampTurnedOff");
}

// --- 2. Тесты DeviceRegistry и сохранения состояния ---

TEST(AppRegistryTest, SaveAndLoadState) {
    const std::string filename = "test_state.txt";
    EventBus bus;

    DeviceRegistry reg1;
    auto lamp = std::make_unique<Lamp>("Kitchen Lamp", bus);
    auto thermo = std::make_unique<Thermostat>("Bedroom Thermo", bus, 22);
    auto lock = std::make_unique<DoorLock>("Back Door", bus);
    auto alarm = std::make_unique<Alarm>("Home Alarm", bus);

    lamp->turnOn();
    thermo->setTemperature(27);
    lock->unlock();
    alarm->disarm();

    reg1.addDevice(std::move(lamp));
    reg1.addDevice(std::move(thermo));
    reg1.addDevice(std::move(lock));
    reg1.addDevice(std::move(alarm));

    ASSERT_TRUE(reg1.saveState(filename));

    // Создаём новый реестр с дефолтными состояниями и загружаем файл
    DeviceRegistry reg2;
    reg2.addDevice(std::make_unique<Lamp>("Kitchen Lamp", bus));
    reg2.addDevice(std::make_unique<Thermostat>("Bedroom Thermo", bus, 18));
    reg2.addDevice(std::make_unique<DoorLock>("Back Door", bus));
    reg2.addDevice(std::make_unique<Alarm>("Home Alarm", bus));

    ASSERT_TRUE(reg2.loadState(filename));

    EXPECT_TRUE(dynamic_cast<Lamp*>(reg2.getDevice("Kitchen Lamp"))->isTurnedOn());
    EXPECT_EQ(dynamic_cast<Thermostat*>(reg2.getDevice("Bedroom Thermo"))->getTemperature(), 27);
    EXPECT_FALSE(dynamic_cast<DoorLock*>(reg2.getDevice("Back Door"))->isDoorLocked());
    EXPECT_FALSE(dynamic_cast<Alarm*>(reg2.getDevice("Home Alarm"))->getIsArmed());

    std::remove(filename.c_str());
}

// --- 3. Тест Logger ---

TEST(AppLoggerTest, LogsEventsToOutputs) {
    EventBus bus;
    Logger logger;

    auto memOut = std::make_unique<MemoryLogOutput>();
    MemoryLogOutput* memPtr = memOut.get();
    logger.addOutput(std::move(memOut));

    bus.subscribe(&logger);
    bus.publish(Event("LampTurnedOn"));
    bus.publish(Event("DoorLocked"));
    bus.unsubscribe(&logger);

    ASSERT_EQ(memPtr->messages.size(), 2);
    EXPECT_EQ(memPtr->messages[0], "Event: LampTurnedOn");
    EXPECT_EQ(memPtr->messages[1], "Event: DoorLocked");
}

// --- 4. Тест ConfigParser ---

TEST(AppConfigParserTest, LoadsDevicesFromFile) {
    const std::string filename = "test_devices.txt";
    {
        std::ofstream out(filename);
        out << "# Comment line\n";
        out << "DEVICE Lamp \"Living Room\"\n";
        out << "DEVICE Thermostat \"Hall\" 24\n";
        out << "DEVICE Thermostat \"Broken\" abc\n";
        out << "DEVICE DoorLock \"Front Door\"\n";
        out << "DEVICE Alarm \"Main Alarm\"\n";
    }

    EventBus bus;
    DeviceRegistry registry;
    int loaded = ConfigParser::loadDevicesFromFile(filename, registry, bus);

    EXPECT_EQ(loaded, 5);
    EXPECT_NE(registry.getDevice("Living Room"), nullptr);
    EXPECT_EQ(dynamic_cast<Thermostat*>(registry.getDevice("Hall"))->getTemperature(), 24);
    EXPECT_EQ(dynamic_cast<Thermostat*>(registry.getDevice("Broken"))->getTemperature(), 22);
    EXPECT_NE(registry.getDevice("Front Door"), nullptr);
    EXPECT_NE(registry.getDevice("Main Alarm"), nullptr);

    std::remove(filename.c_str());
}

// --- 5. Тест ScenarioManager ---

TEST(AppScenarioTest, RegisterAndActivate) {
    ScenarioManager manager;
    bool called = false;

    manager.registerScenario("night", [&]() { called = true; });

    EXPECT_TRUE(manager.activateScenario("night"));
    EXPECT_TRUE(called);
    EXPECT_FALSE(manager.activateScenario("unknown"));
}

// --- 6. Тест CommandParser ---

TEST(AppCommandParserTest, ParsesAndExecutesCommands) {
    EventBus bus;
    DeviceRegistry registry;
    registry.addDevice(std::make_unique<Lamp>("Lamp 1", bus));
    registry.addDevice(std::make_unique<Thermostat>("Thermo 1", bus, 20));
    registry.addDevice(std::make_unique<DoorLock>("Door 1", bus));
    registry.addDevice(std::make_unique<Alarm>("Alarm 1", bus));

    CommandParser parser(registry);

    auto cmd1 = parser.parse("lamp_on \"Lamp 1\"");
    ASSERT_NE(cmd1, nullptr);
    cmd1->execute();
    EXPECT_TRUE(dynamic_cast<Lamp*>(registry.getDevice("Lamp 1"))->isTurnedOn());

    auto cmd2 = parser.parse("temp \"Thermo 1\" 26");
    ASSERT_NE(cmd2, nullptr);
    cmd2->execute();
    EXPECT_EQ(dynamic_cast<Thermostat*>(registry.getDevice("Thermo 1"))->getTemperature(), 26);

    auto cmd3 = parser.parse("unlock \"Door 1\"");
    ASSERT_NE(cmd3, nullptr);
    cmd3->execute();
    EXPECT_FALSE(dynamic_cast<DoorLock*>(registry.getDevice("Door 1"))->isDoorLocked());

    auto cmd4 = parser.parse("disarm \"Alarm 1\"");
    ASSERT_NE(cmd4, nullptr);
    cmd4->execute();
    EXPECT_FALSE(dynamic_cast<Alarm*>(registry.getDevice("Alarm 1"))->getIsArmed());

    EXPECT_EQ(parser.parse("invalid_command"), nullptr);
}