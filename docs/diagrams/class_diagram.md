# Диаграмма классов (Class Diagram)

```mermaid
classDiagram
    %% ===== CORE MODULE =====
    class Event {
        +string type
        +string source
        +string payload
    }

    class EventListener {
        <<interface>>
        +onEvent(Event) void
    }

    class EventBus {
        -listeners
        -mutex
        +subscribe(EventListener) Subscription
        +unsubscribe(EventListener) void
        +publish(Event) void
    }

    class EventQueue {
        -queue
        -mutex
        +push(Event) void
        +pop() Event
        +empty() bool
    }

    class Condition {
        <<abstract>>
        +evaluate(Event) bool
    }

    class AndCondition {
        +evaluate(Event) bool
    }

    class OrCondition {
        +evaluate(Event) bool
    }

    class Action {
        <<abstract>>
        +execute(Event) void
    }

    class Rule {
        -condition
        -action
        +checkAndExecute(Event) void
    }

    class RuleEngine {
        -rules
        +addRule(Rule) void
        +onEvent(Event) void
    }

    EventListener <|.. RuleEngine
    EventBus o-- EventListener : notifies
    EventBus ..> Event : dispatches
    EventQueue o-- Event : buffers
    RuleEngine *-- Rule
    Rule *-- Condition
    Rule *-- Action
    Condition <|-- AndCondition
    Condition <|-- OrCondition

    %% ===== APP: DEVICES & REGISTRY =====
    class Device {
        <<abstract>>
        #string name
        #EventBus bus
        +getName() string
        +getStatus() string
    }

    class Lamp {
        -bool isOn
        +turnOn() void
        +turnOff() void
        +isTurnedOn() bool
    }

    class Thermostat {
        -double temperature
        +setTemperature(double) void
        +getTemperature() double
    }

    class MotionSensor {
        +detectMotion() void
    }

    class DoorLock {
        -bool locked
        +lock() void
        +unlock() void
        +isLocked() bool
    }

    class Alarm {
        -bool armed
        -bool triggered
        +arm() void
        +disarm() void
        +trigger() void
        +isArmed() bool
    }

    class DeviceRegistry {
        -devices
        +addDevice(Device) void
        +getDevice(string) Device
        +saveState(string) void
        +loadState(string) void
    }

    Device <|-- Lamp
    Device <|-- Thermostat
    Device <|-- MotionSensor
    Device <|-- DoorLock
    Device <|-- Alarm
    Device --> EventBus : publishes events
    DeviceRegistry *-- Device : owns

    %% ===== APP: LOGGER =====
    class LogOutput {
        <<interface>>
        +write(string) void
    }

    class ConsoleOutput {
        +write(string) void
    }

    class FileOutput {
        -string filename
        +write(string) void
    }

    class Logger {
        -outputs
        +addOutput(LogOutput) void
        +log(string) void
        +onEvent(Event) void
    }

    EventListener <|.. Logger
    LogOutput <|.. ConsoleOutput
    LogOutput <|.. FileOutput
    Logger *-- LogOutput

    %% ===== APP: COMMANDS, CONFIG, SCENARIOS =====
    class Command {
        <<interface>>
        +execute() void
    }

    class CommandParser {
        +parse(string, DeviceRegistry) Command
    }

    class ConfigParser {
        +loadConfig(string, DeviceRegistry) void
    }

    class ScenarioManager {
        -scenarios
        +addScenario(Scenario) void
        +runScenario(string) void
    }

    CommandParser ..> Command : creates
    CommandParser --> DeviceRegistry : uses
    ConfigParser --> DeviceRegistry : populates
    ScenarioManager --> DeviceRegistry : controls
```