# Диаграмма вариантов использования (Use Case Diagram)

```mermaid
flowchart LR
    User((Пользователь))

    subgraph SmartHome["Система Smart Home (CLI)"]
        UC1([Просмотр статусов устройств])
        UC2([Управление устройствами<br/>Lamp / Thermostat / DoorLock / Alarm])
        UC3([Симуляция событий<br/>MotionSensor / EventQueue])
        UC4([Запуск сценариев<br/>ScenarioManager])
        UC5([Загрузка конфигурации<br/>ConfigParser])
        UC6([Сохранение и загрузка состояния<br/>DeviceRegistry])
        UC7([Просмотр логов<br/>Console / FileOutput])
    end

    User --> UC1
    User --> UC2
    User --> UC3
    User --> UC4
    User --> UC5
    User --> UC6
    User --> UC7
```