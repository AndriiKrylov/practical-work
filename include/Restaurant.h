#pragma once
#include <vector>
#include <string>
#include "Table.h"
#include "Reservation.h"
#include "MenuItem.h"
#include "Order.h"
#include "Kitchen.h"
#include "ActionHistory.h"

class Restaurant {
private:
    std::vector<Table> tables;
    std::vector<Reservation> reservations;
    std::vector<MenuItem*> menu;     // Restaurant володіє об'єктами меню
    std::vector<Order*> orders;      // Restaurant володіє замовленнями
    Kitchen kitchen;
    ActionHistory history;
    int nextReservationId;
    int nextOrderId;

    Table* findTable(int id);
    Table* findFreeTable(int guestCount);
    Reservation* findReservation(int id);
    MenuItem* findMenuItem(int id);
    Order* findOrderByTable(int tableId);

public:
    bool payBill(int tableId);
    bool releaseTable(int tableId);
    void showHistory() const;

    Restaurant();
    ~Restaurant();

    // Копіювання заборонене (клас володіє вказівниками)
    Restaurant(const Restaurant&) = delete;
    Restaurant& operator=(const Restaurant&) = delete;

    void showTables() const;
    void showReservations() const;
    void showMenu() const;

    // Етап 1: бронювання
    int bookTable(const std::string& guestName, int guestCount, int hour);

    // Етап 2: прихід гостей
    bool guestsArrived(int reservationId);

    // Етап 3: прийом замовлення (порожній список - помилка)
    bool takeOrder(int tableId, const std::vector<int>& menuItemIds);

    // Етап 4: приготування та подача
    bool startCooking();                 // бере найстаріше замовлення з черги
    bool finishCooking(int tableId);     // страви готові
    bool serveOrder(int tableId);        // подача столу
    
    // Алгоритми: сортування та пошук
    void showReservationsByTime() const;           // бронювання за часом
    void showMenuByPrice() const;                  // меню за ціною
    void searchMenu(const std::string& text) const; // пошук за назвою
};