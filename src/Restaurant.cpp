#include "Restaurant.h"
#include "Dish.h"
#include "Drink.h"
#include "Dessert.h"
#include <iostream>
#include <algorithm>

Restaurant::Restaurant() : nextReservationId(1), nextOrderId(1) {
    tables.push_back(Table(1, 2));
    tables.push_back(Table(2, 2));
    tables.push_back(Table(3, 4));
    tables.push_back(Table(4, 4));
    tables.push_back(Table(5, 6));
    tables.push_back(Table(6, 8));

    menu.push_back(new Dish(1, "Борщ", 120, 15, 350));
    menu.push_back(new Dish(2, "Стейк", 380, 25, 300));
    menu.push_back(new Drink(3, "Чай", 40, 5, 300, false));
    menu.push_back(new Drink(4, "Лимонад", 70, 3, 400, true));
    menu.push_back(new Dessert(5, "Чізкейк", 90, 3, 150, false));
    menu.push_back(new Dessert(6, "Наполеон", 95, 3, 160, true));
}

Restaurant::~Restaurant() {
    for (MenuItem* item : menu) delete item;
    for (Order* order : orders) delete order;
}

Table* Restaurant::findTable(int id) {
    for (auto& t : tables) {
        if (t.getId() == id) return &t;
    }
    return nullptr;
}

Table* Restaurant::findFreeTable(int guestCount) {
    Table* best = nullptr;
    for (auto& t : tables) {
        if (t.isFree() && t.getCapacity() >= guestCount) {
            if (best == nullptr || t.getCapacity() < best->getCapacity()) {
                best = &t;
            }
        }
    }
    return best;
}

Reservation* Restaurant::findReservation(int id) {
    for (auto& r : reservations) {
        if (r.getId() == id) return &r;
    }
    return nullptr;
}

MenuItem* Restaurant::findMenuItem(int id) {
    for (MenuItem* item : menu) {
        if (item->getId() == id) return item;
    }
    return nullptr;
}

Order* Restaurant::findOrderByTable(int tableId) {
    // шукаємо з кінця: останнє замовлення столу
    for (auto it = orders.rbegin(); it != orders.rend(); ++it) {
        if ((*it)->getTableId() == tableId) return *it;
    }
    return nullptr;
}

void Restaurant::showTables() const {
    std::cout << "\n--- Столики ---\n";
    for (const auto& t : tables) {
        std::cout << "Стіл " << t.getId()
                  << " (місць: " << t.getCapacity() << ") - "
                  << t.getStateName() << "\n";
    }
}

void Restaurant::showReservations() const {
    std::cout << "\n--- Бронювання ---\n";
    if (reservations.empty()) {
        std::cout << "Бронювань немає.\n";
        return;
    }
    for (const auto& r : reservations) {
        std::cout << "№" << r.getId() << ": " << r.getGuestName()
                  << ", гостей: " << r.getGuestCount()
                  << ", час: " << r.getHour() << ":00"
                  << ", стіл " << r.getTableId()
                  << (r.hasArrived() ? " (прийшли)" : " (очікуємо)") << "\n";
    }
}

void Restaurant::showMenu() const {
    std::cout << "\n--- Меню ---\n";
    for (const MenuItem* item : menu) {
        std::cout << item->getId() << ". [" << item->getCategory() << "] "
                  << item->describe() << "\n";
    }
}

int Restaurant::bookTable(const std::string& guestName, int guestCount, int hour) {
    if (guestName.empty()) {
        std::cout << "Помилка: потрібно вказати ім'я гостя.\n";
        return -1;
    }
    if (guestCount <= 0) {
        std::cout << "Помилка: кількість гостей має бути більше нуля.\n";
        return -1;
    }
    if (hour < 0 || hour > 23) {
        std::cout << "Помилка: година має бути від 0 до 23.\n";
        return -1;
    }

    Table* table = findFreeTable(guestCount);
    if (table == nullptr) {
        std::cout << "Помилка: немає вільного столика на " << guestCount << " осіб.\n";
        return -1;
    }

    table->changeState(TableState::Reserved);
    int id = nextReservationId++;
    reservations.push_back(Reservation(id, guestName, guestCount, hour, table->getId()));
    std::cout << "Столик " << table->getId() << " заброньовано. Номер броні: " << id << "\n";
    return id;
}

bool Restaurant::guestsArrived(int reservationId) {
    Reservation* r = findReservation(reservationId);
    if (r == nullptr) {
        std::cout << "Помилка: бронювання з таким номером не знайдено.\n";
        return false;
    }
    if (r->hasArrived()) {
        std::cout << "Помилка: ці гості вже прийшли.\n";
        return false;
    }

    Table* table = findTable(r->getTableId());
    if (table == nullptr || !table->changeState(TableState::Occupied)) {
        std::cout << "Помилка: столик не готовий прийняти гостей.\n";
        return false;
    }

    r->markArrived();
    std::cout << "Гості " << r->getGuestName() << " сіли за стіл " << table->getId() << ".\n";
    return true;
}

bool Restaurant::takeOrder(int tableId, const std::vector<int>& menuItemIds) {
    Table* table = findTable(tableId);
    if (table == nullptr) {
        std::cout << "Помилка: столика з таким номером немає.\n";
        return false;
    }
    if (table->getState() != TableState::Occupied) {
        std::cout << "Помилка: замовлення можна прийняти лише в гостей, які сіли за стіл.\n";
        return false;
    }
    if (menuItemIds.empty()) {
        std::cout << "Помилка: замовлення не може бути порожнім.\n";
        return false;
    }

    Order* order = new Order(nextOrderId, tableId);
    for (int itemId : menuItemIds) {
        MenuItem* item = findMenuItem(itemId);
        if (item == nullptr) {
            std::cout << "Помилка: позиції меню №" << itemId << " не існує.\n";
            delete order;
            return false;
        }
        order->addItem(item);
    }

    nextOrderId++;
    orders.push_back(order);
    table->changeState(TableState::OrderPlaced);
    kitchen.addOrder(order);
    order->show();
    return true;
}

bool Restaurant::startCooking() {
    Order* order = kitchen.startCooking();
    if (order == nullptr) return false;

    Table* table = findTable(order->getTableId());
    if (table != nullptr) table->changeState(TableState::Cooking);
    return true;
}

bool Restaurant::finishCooking(int tableId) {
    Table* table = findTable(tableId);
    Order* order = findOrderByTable(tableId);
    if (table == nullptr || order == nullptr) {
        std::cout << "Помилка: для цього столика немає замовлення.\n";
        return false;
    }
    if (table->getState() != TableState::Cooking) {
        std::cout << "Помилка: страви цього столика ще не готуються.\n";
        return false;
    }
    return kitchen.finishCooking(order);
}

bool Restaurant::serveOrder(int tableId) {
    Table* table = findTable(tableId);
    Order* order = findOrderByTable(tableId);
    if (table == nullptr || order == nullptr) {
        std::cout << "Помилка: для цього столика немає замовлення.\n";
        return false;
    }
    if (order->getStatus() != OrderStatus::Ready) {
        std::cout << "Помилка: подача неможлива, поки страви не приготовані.\n";
        return false;
    }

    order->changeStatus(OrderStatus::Served);
    table->changeState(TableState::Served);
    std::cout << "Страви подано на стіл " << tableId << ".\n";
    return true;
}
    void Restaurant::showReservationsByTime() const {
    std::cout << "\n--- Бронювання за часом ---\n";
    if (reservations.empty()) {
        std::cout << "Бронювань немає.\n";
        return;
    }
    std::vector<Reservation> sorted = reservations;
    std::sort(sorted.begin(), sorted.end(),
              [](const Reservation& a, const Reservation& b) {
                  return a.getHour() < b.getHour();
              });
    for (const auto& r : sorted) {
        std::cout << r.getHour() << ":00 - №" << r.getId() << ", "
                  << r.getGuestName() << ", гостей: " << r.getGuestCount()
                  << ", стіл " << r.getTableId() << "\n";
    }
}

void Restaurant::showMenuByPrice() const {
    std::cout << "\n--- Меню за ціною (від дешевших) ---\n";
    std::vector<const MenuItem*> sorted(menu.begin(), menu.end());
    std::sort(sorted.begin(), sorted.end(),
              [](const MenuItem* a, const MenuItem* b) {
                  return a->getPrice() < b->getPrice();
              });
    for (const MenuItem* item : sorted) {
        std::cout << item->getId() << ". [" << item->getCategory() << "] "
                  << item->describe() << "\n";
    }
}

void Restaurant::searchMenu(const std::string& text) const {
    std::cout << "\n--- Результати пошуку: \"" << text << "\" ---\n";
    bool found = false;
    for (const MenuItem* item : menu) {
        if (item->getName().find(text) != std::string::npos) {
            std::cout << item->getId() << ". [" << item->getCategory() << "] "
                      << item->describe() << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "Нічого не знайдено.\n";
}
bool Restaurant::payBill(int tableId) {
    Table* table = findTable(tableId);
    Order* order = findOrderByTable(tableId);
    if (table == nullptr || order == nullptr) {
        std::cout << "Помилка: для цього столика немає замовлення.\n";
        return false;
    }
    if (table->getState() != TableState::Served) {
        std::cout << "Помилка: оплата неможлива, поки страви не подано.\n";
        return false;
    }

    table->changeState(TableState::Paid);
    std::cout << "Стіл " << tableId << " сплатив " << order->getTotal() << " грн.\n";
    history.add("Оплата: стіл " + std::to_string(tableId)
                + ", сума " + std::to_string(static_cast<int>(order->getTotal())) + " грн");
    return true;
}

bool Restaurant::releaseTable(int tableId) {
    Table* table = findTable(tableId);
    if (table == nullptr) {
        std::cout << "Помилка: столика з таким номером немає.\n";
        return false;
    }
    if (table->getState() != TableState::Paid) {
        std::cout << "Помилка: звільнити столик можна лише після оплати.\n";
        return false;
    }

    table->changeState(TableState::Free);
    std::cout << "Стіл " << tableId << " звільнено.\n";
    history.add("Звільнення: стіл " + std::to_string(tableId));
    return true;
}

void Restaurant::showHistory() const {
    history.show();
}