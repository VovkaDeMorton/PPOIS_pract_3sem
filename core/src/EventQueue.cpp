#include "EventQueue.h"

void EventQueue::push(const Event& event) {
    queue.push(event);
}

void EventQueue::processAll(EventBus& bus) {
    while (!queue.empty()) {
        Event event = queue.front();
        queue.pop();
        bus.publish(event); // Отправляем в шину
    }
}

size_t EventQueue::size() const {
    return queue.size();
}