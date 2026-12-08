# Диаграмма состояний (State Machine Diagram — Alarm)

```mermaid
stateDiagram-v2
    [*] --> Disarmed : Инициализация

    Disarmed --> Armed : arm()
    Armed --> Disarmed : disarm()

    Armed --> Triggered : trigger() / MotionDetected
    Triggered --> Disarmed : disarm()

    Disarmed --> Disarmed : trigger() [игнорируется]
```