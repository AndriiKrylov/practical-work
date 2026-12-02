#pragma once
#include <vector>
#include <string>
#include "MenuItem.h"

enum class OrderStatus {
    New,        // щойно прийнято
    Cooking,    // готується
    Ready,      // готово до подачі
    Served      // подано
};

class Order {
private:
    int id;
    int tableId;
    std::vector<const MenuItem*> items;   // позиції (меню володіє об'єктами)
    OrderStatus status;

public:
    Order(int id, int tableId);

    int getId() const;
    int getTableId() const;
    OrderStatus getStatus() const;
    std::string getStatusName() const;
    const std::vector<const MenuItem*>& getItems() const;

    bool isEmpty() const;
    void addItem(const MenuItem* item);

    double getTotal() const;        // сума замовлення
    int getTotalPrepTime() const;   // найдовший час приготування серед позицій

    // Перехід статусу тільки по порядку. Повертає false, якщо не можна.
    bool changeStatus(OrderStatus newStatus);

    void show() const;
};