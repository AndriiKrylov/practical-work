#include "Kitchen.h"
#include <iostream>

bool Kitchen::isEmpty() const { return queue.empty(); }
size_t Kitchen::size() const { return queue.size(); }

bool Kitchen::addOrder(Order* order) {
    if (order == nullptr || order->isEmpty()) {
        std::cout << "Помилка: не можна передати на кухню порожнє замовлення.\n";
        return false;
    }
    if (order->getStatus() != OrderStatus::New) {
        std::cout << "Помилка: замовлення вже передано на кухню.\n";
        return false;
    }
    queue.push(order);
    std::cout << "Замовлення №" << order->getId() << " передано на кухню.\n";
    return true;
}

Order* Kitchen::startCooking() {
    if (queue.empty()) {
        std::cout << "Помилка: черга на кухні порожня.\n";
        return nullptr;
    }
    Order* order = queue.front();
    queue.pop();
    order->changeStatus(OrderStatus::Cooking);
    std::cout << "Кухня почала готувати замовлення №" << order->getId()
              << " (приблизно " << order->getTotalPrepTime() << " хв).\n";
    return order;
}

bool Kitchen::finishCooking(Order* order) {
    if (order == nullptr || !order->changeStatus(OrderStatus::Ready)) {
        std::cout << "Помилка: замовлення не можна позначити готовим.\n";
        return false;
    }
    std::cout << "Замовлення №" << order->getId() << " готове до подачі.\n";
    return true;
}

void Kitchen::showQueue() const {
    std::cout << "\n--- Черга на кухні ---\n";
    std::cout << "Замовлень у черзі: " << queue.size() << "\n";
}