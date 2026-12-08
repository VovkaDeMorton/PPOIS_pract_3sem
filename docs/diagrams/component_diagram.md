# Диаграмма компонентов (Component Diagram)

```mermaid
flowchart TB
    subgraph App["Модуль app"]
        CLI["CLI & CommandParser"]
        Devices["Devices & DeviceRegistry"]
        Infra["Logger / ConfigParser / ScenarioManager"]
    end

    subgraph Core["Модуль core"]
        EB["EventBus & EventQueue"]
        RE["RuleEngine & Rules"]
    end

    subgraph Tests["Модуль tests"]
        TApp["test_app.cpp"]
        TPract["test_practice.cpp"]
        GTest["GoogleTest"]
    end

    subgraph FS["Файловая система"]
        Cfg["Конфигурация (.txt)"]
        State["Файл состояния"]
        LogFile["Файл логов"]
    end

    CLI --> Devices
    CLI --> Infra
    Devices --> EB
    Infra --> EB
    EB --> RE
    RE --> Devices

    Infra --> Cfg
    Devices --> State
    Infra --> LogFile

    TApp --> App
    TApp --> Core
    TPract --> Core
    TApp --> GTest
    TPract --> GTest
```