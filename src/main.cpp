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
    r.showMenu();

    int id = r.bookTable("Іван", 3, 18);

    std::cout << "\n[Тест] Замовлення до приходу гостей:\n";
    r.takeOrder(3, {1, 3});             // має дати помилку

    r.guestsArrived(id);

    std::cout << "\n[Тест] Порожнє замовлення:\n";
    r.takeOrder(3, {});                 // має дати помилку

    std::cout << "\n[Тест] Нормальне замовлення:\n";
    r.takeOrder(3, {1, 3, 5});

    std::cout << "\n[Тест] Подача до приготування:\n";
    r.serveOrder(3);                    // має дати помилку

    r.startCooking();
    r.finishCooking(3);
    r.serveOrder(3);

    r.showTables();
    return 0;
}