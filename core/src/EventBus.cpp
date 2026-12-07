#include "EventBus.h"
#include <algorithm> // Библиотека для функции std::remove_if
// Изменил метод subscribe. Теперь он принимает не только слушателя, 
// но и тип события (строку), на который этот слушатель хочет подписаться.
void EventBus::subscribe(EventListener* listener, const std::string& eventType) {
    if (listener != nullptr) {
        // Я сохраняю в вектор новую структуру, которая содержит и указатель на слушателя, и его фильтр.
        std::lock_guard<std::mutex> lock(mtx); // Блокируем на время записи
        listeners.push_back({listener, eventType});
    }
}

// Добавил реализацию отписки. 
// Использую идиому erase-remove: std::remove_if сдвигает ненужные элементы в конец, а erase их удаляет.
void EventBus::unsubscribe(EventListener* listener) {
    std::lock_guard<std::mutex> lock(mtx); // Блокируем на время удаления
    listeners.erase(
        std::remove_if(listeners.begin(), listeners.end(),
            [listener](const SubscriptionInfo& info) {
                return info.listener == listener;
            }),
        listeners.end()
    );
}

// Изменил метод publish. Теперь перед отправкой события я проверяю фильтр.
void EventBus::publish(const Event& event) {
    std::vector<SubscriptionInfo> localCopy;
    {
        // Копируем список под блокировкой
        std::lock_guard<std::mutex> lock(mtx);
        localCopy = listeners;
    } // Мьютекс отпущен здесь, чтобы не было дедлока при вызове onEvent

    for (const auto& sub : localCopy) {
        if (sub.eventType.empty() || sub.eventType == event.getType()) {
            sub.listener->onEvent(event);
        }
    }
}

void EventBus::clear() {
    std::lock_guard<std::mutex> lock(mtx);
    listeners.clear();
}

size_t EventBus::getListenersCount() const {
    std::lock_guard<std::mutex> lock(mtx);
    return listeners.size();
}