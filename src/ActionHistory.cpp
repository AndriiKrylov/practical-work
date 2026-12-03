#include "ActionHistory.h"
#include <iostream>

void ActionHistory::add(const std::string& action) {
    actions.push(action);
}

bool ActionHistory::isEmpty() const { return actions.empty(); }
size_t ActionHistory::size() const { return actions.size(); }

void ActionHistory::show() const {
    std::cout << "\n--- Історія дій ---\n";
    if (actions.empty()) {
        std::cout << "Історія порожня.\n";
        return;
    }
    // stack не можна обходити напряму, тому копіюємо і виймаємо зверху
    std::stack<std::string> copy = actions;
    int number = 1;
    while (!copy.empty()) {
        std::cout << number++ << ". " << copy.top() << "\n";
        copy.pop();
    }
}

bool ActionHistory::removeLast() {
    if (actions.empty()) return false;
    actions.pop();
    return true;
}