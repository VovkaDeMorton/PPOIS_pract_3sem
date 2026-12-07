cmake_minimum_required(VERSION 3.15)
project(smart_home_pract LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем ВСЕ папки с заголовочными файлами
include_directories(core/include)
include_directories(app/include/command)
include_directories(app/include/config)
include_directories(app/include/devices)
include_directories(app/include/registry)
include_directories(app/include/scenario)

# Создаем исполняемый файл, собирая ВСЕ исходники
add_executable(smart_home_app
    core/src/EventBus.cpp
    core/src/Rule.cpp
    core/src/RuleEngine.cpp
    core/src/EventQueue.cpp  

    app/src/main.cpp
    app/src/command/CommandParser.cpp
    app/src/config/ConfigParser.cpp
    app/src/devices/Alarm.cpp
    app/src/devices/DoorLock.cpp
    app/src/devices/Lamp.cpp
    app/src/devices/MotionSensor.cpp
    app/src/devices/Thermostat.cpp
    app/src/registry/DeviceRegistry.cpp
    app/src/scenario/ScenarioManager.cpp
)

