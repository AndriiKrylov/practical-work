#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "Restaurant.h"

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Restaurant r;
    r.showTables();

    int id = r.bookTable("Іван", 3, 18);
    r.bookTable("Марія", 20, 19);   // має дати помилку
    r.showReservations();

    r.guestsArrived(id);
    r.guestsArrived(id);            // має дати помилку
    r.showTables();
    return 0;
}