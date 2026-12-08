# Диаграмма деятельности (Activity Diagram)

Алгоритм обработки пользовательской команды и асинхронной очереди событий.

```mermaid
flowchart TD
    Start((Начало)) --> Input["Ввод команды пользователем"]
    Input --> Parse["CommandParser::parse()"]
    Parse --> Valid{"Команда корректна?"}

    Valid -- "Нет" --> Error["Вывод ошибки в консоль"] --> End((Конец))
    Valid -- "Да" --> Exec["Command::execute()"]

    Exec --> StateChange["Изменение состояния устройства"]
    StateChange --> GenEvent{"Событие сгенерировано?"}

    GenEvent -- "Нет" --> End
    GenEvent -- "Да" --> Queue["EventQueue::push(Event)"]
    Queue --> Bus["EventBus::publish(Event)"]

    Bus --> Log["Logger::onEvent() -> Console / File"]
    Bus --> Rules["RuleEngine::onEvent()"]
    Rules --> Cond{"Условие Rule выполнено?"}

    Cond -- "Нет" --> End
    Cond -- "Да" --> Action["Выполнение Action"] --> End
    Log --> End
```