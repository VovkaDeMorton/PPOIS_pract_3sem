#include "DeviceRegistry.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include "Lamp.h"
#include "Thermostat.h"
#include "MotionSensor.h"
#include "DoorLock.h"
#include "Alarm.h"

namespace {
    std::string readQuotedName(std::istringstream& iss) {
        iss >> std::ws;
        if (iss.peek() == '"') {
            iss.get();
            std::string s;
            std::getline(iss, s, '"');
            return s;
        }
        std::string s;
        iss >> s;
        return s;
    }
}

void DeviceRegistry::addDevice(std::unique_ptr<Device> device) {
    if (device) {
        devices.push_back(std::move(device));
    }
}

Device* DeviceRegistry::getDevice(const std::string& name) {
    for (const auto& dev : devices) {
        if (dev->getName() == name) {
            return dev.get();
        }
    }
    return nullptr;
}

void DeviceRegistry::printAllStatuses() const {
    std::cout << "--- Device Statuses ---\n";
    for (const auto& dev : devices) {
        std::cout << dev->getStatus() << "\n";
    }
    std::cout << "-----------------------\n";
}

bool DeviceRegistry::saveState(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) {
        return false;
    }

    for (const auto& dev : devices) {
        if (const auto* lamp = dynamic_cast<const Lamp*>(dev.get())) {
            out << "Lamp \"" << lamp->getName() << "\" " << (lamp->isTurnedOn() ? 1 : 0) << "\n";
        }
        else if (const auto* thermo = dynamic_cast<const Thermostat*>(dev.get())) {
            out << "Thermostat \"" << thermo->getName() << "\" " << thermo->getTemperature() << "\n";
        }
        else if (const auto* sensor = dynamic_cast<const MotionSensor*>(dev.get())) {
            out << "MotionSensor \"" << sensor->getName() << "\" " << (sensor->isEnabled() ? 1 : 0) << "\n";
        }
        else if (const auto* lock = dynamic_cast<const DoorLock*>(dev.get())) {
            out << "DoorLock \"" << lock->getName() << "\" " << (lock->isDoorLocked() ? 1 : 0) << "\n";
        }
        else if (const auto* alarm = dynamic_cast<const Alarm*>(dev.get())) {
            out << "Alarm \"" << alarm->getName() << "\" "
                << (alarm->getIsArmed() ? 1 : 0) << " "
                << (alarm->getIsActive() ? 1 : 0) << "\n";
        }
    }
    return true;
}

bool DeviceRegistry::loadState(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string type;
        if (!(iss >> type)) continue;

        std::string name = readQuotedName(iss);
        Device* dev = getDevice(name);
        if (!dev) continue;

        if (type == "Lamp") {
            int state = 0;
            if (iss >> state) {
                if (auto* lamp = dynamic_cast<Lamp*>(dev)) {
                    state ? lamp->turnOn() : lamp->turnOff();
                }
            }
        }
        else if (type == "Thermostat") {
            int temp = 22;
            if (iss >> temp) {
                if (auto* thermo = dynamic_cast<Thermostat*>(dev)) {
                    thermo->setTemperature(temp);
                }
            }
        }
        else if (type == "MotionSensor") {
            int enabled = 1;
            if (iss >> enabled) {
                if (auto* sensor = dynamic_cast<MotionSensor*>(dev)) {
                    enabled ? sensor->enable() : sensor->disable();
                }
            }
        }
        else if (type == "DoorLock") {
            int locked = 1;
            if (iss >> locked) {
                if (auto* lock = dynamic_cast<DoorLock*>(dev)) {
                    locked ? lock->lock() : lock->unlock();
                }
            }
        }
        else if (type == "Alarm") {
            int armed = 1, active = 0;
            if (iss >> armed >> active) {
                if (auto* alarm = dynamic_cast<Alarm*>(dev)) {
                    if (armed) {
                        alarm->arm();
                        if (active) alarm->trigger();
                    }
                    else {
                        alarm->disarm();
                    }
                }
            }
        }
    }
    return true;
}