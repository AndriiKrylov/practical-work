#pragma once
#include <stack>
#include <string>

class ActionHistory {
private:
    std::stack<std::string> actions;   // стек: останній запис зверху (LIFO)

public:
    void add(const std::string& action);
    bool isEmpty() const;
    size_t size() const;

    // Показати історію від останньої дії до першої
    void show() const;

    // Прибрати останній запис. Повертає false, якщо історія порожня.
    bool removeLast();
};