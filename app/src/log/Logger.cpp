#include "Logger.h"
#include <iostream>

void ConsoleOutput::write(const std::string& message) {
    std::cout << "[LOG] " << message << "\n";
}

FileOutput::FileOutput(const std::string& filename) : file(filename, std::ios::app) {}

void FileOutput::write(const std::string& message) {
    if (file.is_open()) {
        file << "[LOG] " << message << "\n";
        file.flush();
    }
}

void Logger::addOutput(std::unique_ptr<LogOutput> output) {
    if (output) {
        outputs.push_back(std::move(output));
    }
}

void Logger::log(const std::string& message) {
    for (const auto& out : outputs) {
        if (out) {
            out->write(message);
        }
    }
}

void Logger::onEvent(const Event& event) {
    log("Event: " + event.getType());
}