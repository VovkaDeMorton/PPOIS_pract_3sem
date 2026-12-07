#pragma once

#include <fstream>
#include <memory>
#include <string>
#include <vector>
#include "EventListener.h"

class LogOutput {
public:
    virtual ~LogOutput() = default;
    virtual void write(const std::string& message) = 0;
};

class ConsoleOutput : public LogOutput {
public:
    void write(const std::string& message) override;
};

class FileOutput : public LogOutput {
private:
    std::ofstream file;
public:
    explicit FileOutput(const std::string& filename);
    void write(const std::string& message) override;
};

class Logger : public EventListener {
private:
    std::vector<std::unique_ptr<LogOutput>> outputs;
public:
    void addOutput(std::unique_ptr<LogOutput> output);
    void log(const std::string& message);
    void onEvent(const Event& event) override;
};