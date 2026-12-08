cmake_minimum_required(VERSION 3.15)
project(smart_home_pract LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем ВСЕ папки с заголовочными файлами
include_directories(core/include)
include_directories(app/include)
include_directories(app/include/command)
include_directories(app/include/config)
include_directories(app/include/devices)
include_directories(app/include/log)
include_directories(app/include/registry)
include_directories(app/include/scenario)

# --- СБОРКА ОСНОВНОГО ПРИЛОЖЕНИЯ ---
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
    app/src/log/Logger.cpp
    app/src/registry/DeviceRegistry.cpp
    app/src/scenario/ScenarioManager.cpp
)

# --- ПОДКЛЮЧЕНИЕ GOOGLETEST ---
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# --- СБОРКА ТЕСТОВ ---
# Внимание: мы НЕ добавляем сюда app/src/main.cpp,
# так как GoogleTest предоставляет свой собственный main().
add_executable(pract_tests
    tests/test_practice.cpp
    tests/test_app.cpp

    core/src/EventBus.cpp
    core/src/Rule.cpp
    core/src/RuleEngine.cpp
    core/src/EventQueue.cpp

    app/src/command/CommandParser.cpp
    app/src/config/ConfigParser.cpp
    app/src/devices/Alarm.cpp
    app/src/devices/DoorLock.cpp
    app/src/devices/Lamp.cpp
    app/src/devices/MotionSensor.cpp
    app/src/devices/Thermostat.cpp
    app/src/log/Logger.cpp
    app/src/registry/DeviceRegistry.cpp
    app/src/scenario/ScenarioManager.cpp
)

target_link_libraries(pract_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(pract_tests)
