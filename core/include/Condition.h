#pragma once
#include <vector>
#include <memory>
#include "Event.h"

// Базовый интерфейс
class Condition {
public:
    virtual ~Condition() = default;
    virtual bool isSatisfied(const Event& event) const = 0;
};

// Составное условие "И" (AND)
class AndCondition : public Condition {
private:
    std::vector<std::shared_ptr<Condition>> conditions;
public:
    void add(std::shared_ptr<Condition> cond) { conditions.push_back(cond); }
    
    bool isSatisfied(const Event& event) const override {
        for (const auto& cond : conditions) {
            if (!cond->isSatisfied(event)) return false; // Если хоть одно false
        }
        return true; // Все true
    }
};

// Составное условие "ИЛИ" (OR)
class OrCondition : public Condition {
private:
    std::vector<std::shared_ptr<Condition>> conditions;
public:
    void add(std::shared_ptr<Condition> cond) { conditions.push_back(cond); }
    
    bool isSatisfied(const Event& event) const override {
        for (const auto& cond : conditions) {
            if (cond->isSatisfied(event)) return true; // Если хоть одно true
        }
        return false; // Все false
    }
};