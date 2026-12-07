#pragma once
#include <queue>
#include "Event.h"
#include "EventBus.h"

class EventQueue {
private:
    std::queue<Event> queue; // Очередь событий

public:
    // Добавить событие в очередь
    void push(const Event& event);
    
    // Обработать все накопившиеся события через шину
    void processAll(EventBus& bus);
    
    // Узнать, сколько событий в очереди
    size_t size() const;
};