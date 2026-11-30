#include "Restaurant.h"
#include <iostream>

Restaurant::Restaurant() : nextReservationId(1) {
    tables.push_back(Table(1, 2));
    tables.push_back(Table(2, 2));
    tables.push_back(Table(3, 4));
    tables.push_back(Table(4, 4));
    tables.push_back(Table(5, 6));
    tables.push_back(Table(6, 8));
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