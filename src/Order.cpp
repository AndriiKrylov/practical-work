#include "Order.h"
#include <iostream>

Order::Order(int id, int tableId)
    : id(id), tableId(tableId), status(OrderStatus::New) {}

int Order::getId() const { return id; }
int Order::getTableId() const { return tableId; }
OrderStatus Order::getStatus() const { return status; }
const std::vector<const MenuItem*>& Order::getItems() const { return items; }

std::string Order::getStatusName() const {
    switch (status) {
        case OrderStatus::New:     return "Прийнято";
        case OrderStatus::Cooking: return "Готується";
        case OrderStatus::Ready:   return "Готово";
        case OrderStatus::Served:  return "Подано";
    }
    return "Невідомо";
}

bool Order::isEmpty() const { return items.empty(); }

void Order::addItem(const MenuItem* item) {
    if (item != nullptr) items.push_back(item);
}

double Order::getTotal() const {
    double sum = 0;
    for (const MenuItem* item : items) sum += item->getPrice();
    return sum;
}

int Order::getTotalPrepTime() const {
    int longest = 0;
    for (const MenuItem* item : items) {
        if (item->getPrepTime() > longest) longest = item->getPrepTime();
    }
    return longest;
}

bool Order::changeStatus(OrderStatus newStatus) {
    bool allowed = false;
    switch (status) {
        case OrderStatus::New:     allowed = (newStatus == OrderStatus::Cooking); break;
        case OrderStatus::Cooking: allowed = (newStatus == OrderStatus::Ready);   break;
        case OrderStatus::Ready:   allowed = (newStatus == OrderStatus::Served);  break;
        case OrderStatus::Served:  allowed = false; break;
    }
    if (allowed) status = newStatus;
    return allowed;
}

void Order::show() const {
    std::cout << "Замовлення №" << id << " (стіл " << tableId
              << ", " << getStatusName() << "):\n";
    for (const MenuItem* item : items) {
        std::cout << "  - " << item->getCategory() << ": " << item->describe() << "\n";
    }
    std::cout << "  Разом: " << getTotal() << " грн\n";
}