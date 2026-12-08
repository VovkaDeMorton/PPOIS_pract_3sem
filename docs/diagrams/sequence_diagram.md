# Диаграмма последовательности (Sequence Diagram)

Ниже показан основной сценарий работы системы: выполнение пользовательской команды, генерация события датчиком движения, автоматическая реакция через `RuleEngine` и запись события в `Logger`.

```mermaid
sequenceDiagram
    actor User as Пользователь
    participant CP as CommandParser
    participant MS as MotionSensor
    participant EB as EventBus
    participant RE as RuleEngine
    participant AL as Alarm
    participant LG as Logger
    participant OUT as Console / FileOutput

    User->>CP: Ввод команды (симуляция движения)
    CP->>MS: detectMotion()
    MS->>EB: publish(Event("MotionDetected"))

    par Уведомление подписчиков
        EB->>RE: onEvent("MotionDetected")
        RE->>RE: Проверка Condition в Rule
        RE->>AL: Action -> trigger()
        Note right of AL: Если сигнализация на охране,<br/>включается тревога
        AL->>EB: publish(Event("AlarmTriggered"))
    and Логирование
        EB->>LG: onEvent("MotionDetected")
        LG->>OUT: write("[EVENT] MotionDetected")
    end

    EB->>LG: onEvent("AlarmTriggered")
    LG->>OUT: write("[EVENT] AlarmTriggered")
```