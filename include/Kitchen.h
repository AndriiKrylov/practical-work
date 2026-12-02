#pragma once
#include <queue>
#include "Order.h"

class Kitchen {
private:
    std::queue<Order*> queue;   // черга замовлень (FIFO)

public:
    bool isEmpty() const;
    size_t size() const;

    // Додати прийняте замовлення в чергу на кухню
    bool addOrder(Order* order);

    // Взяти найстаріше замовлення з черги і почати готувати
    Order* startCooking();

    // Позначити замовлення готовим
    bool finishCooking(Order* order);

    void showQueue() const;
};