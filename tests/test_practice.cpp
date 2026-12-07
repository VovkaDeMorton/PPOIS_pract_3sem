#include <gtest/gtest.h>
#include <memory>
#include "EventBus.h"
#include "EventQueue.h"
#include "RuleEngine.h"
#include "Lamp.h"

// --- Заглушки (Mocks) для тестирования ---
class MockListener : public EventListener {
public:
    int eventCount = 0;
    std::string lastEventType;
    
    void onEvent(const Event& event) override {
        eventCount++;
        lastEventType = event.getType();
    }
};

class MockCondition : public Condition {
public:
    bool result;
    MockCondition(bool r) : result(r) {}
    bool isSatisfied(const Event& event) const override { return result; }
};

class MockAction : public Action {
public:
    bool executed = false;
    void execute() override { executed = true; }
};

// --- ТЕСТ 1: Проверка работы EventBus ---
TEST(PracticeTest, EventBusPublish) {
    EventBus bus;
    MockListener listener;
    
    bus.subscribe(&listener);
    EXPECT_EQ(bus.getListenersCount(), 1);
    
    bus.publish(Event("TestEvent"));
    EXPECT_EQ(listener.eventCount, 1);
    EXPECT_EQ(listener.lastEventType, "TestEvent");
}

// --- ТЕСТ 2: Проверка EventQueue ---
TEST(PracticeTest, EventQueueProcessing) {
    EventBus bus;
    EventQueue queue;
    MockListener listener;
    bus.subscribe(&listener);
    
    queue.push(Event("Event1"));
    queue.push(Event("Event2"));
    
    EXPECT_EQ(queue.size(), 2);
    EXPECT_EQ(listener.eventCount, 0); // Пока не обработали — слушатель спит
    
    queue.processAll(bus);
    EXPECT_EQ(queue.size(), 0);
    EXPECT_EQ(listener.eventCount, 2); // Слушатель получил оба события
}

// --- ТЕСТ 3: Проверка RuleEngine ---
TEST(PracticeTest, RuleEngineTrigger) {
    EventBus bus;
    RuleEngine engine(bus);
    
    auto condition = std::make_shared<MockCondition>(true);
    auto action = std::make_shared<MockAction>();
    
    auto rule = std::make_shared<Rule>(condition, action, "MotionDetected");
    engine.addRule(rule);
    
    // Публикуем неподходящее событие
    bus.publish(Event("TempChanged"));
    EXPECT_FALSE(action->executed);
    
    // Публикуем нужное событие
    bus.publish(Event("MotionDetected"));
    EXPECT_TRUE(action->executed);
}

// --- ТЕСТ 4: Проверка устройства (Lamp) ---
TEST(PracticeTest, LampDeviceState) {
    EventBus bus;
    Lamp lamp("Test Lamp", bus);
    
    std::string statusOff = lamp.getStatus();
    EXPECT_TRUE(statusOff.find("OFF") != std::string::npos);
    
    lamp.turnOn();
    std::string statusOn = lamp.getStatus();
    EXPECT_TRUE(statusOn.find("ON") != std::string::npos);
}