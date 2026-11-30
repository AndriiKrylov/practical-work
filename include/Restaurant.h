#pragma once
#include <vector>
#include <string>
#include "Table.h"
#include "Reservation.h"

class Restaurant {
private:
    std::vector<Table> tables;
    std::vector<Reservation> reservations;
    int nextReservationId;

    Table* findTable(int id);
    Table* findFreeTable(int guestCount);   // найменший вільний стіл, що підходить
    Reservation* findReservation(int id);

public:
    Restaurant();

    void showTables() const;
    void showReservations() const;

    // Етап 1: бронювання. Повертає id броні або -1, якщо неможливо.
    int bookTable(const std::string& guestName, int guestCount, int hour);

    // Етап 2: прихід гостей. Повертає false, якщо неможливо.
    bool guestsArrived(int reservationId);
};