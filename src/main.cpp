#include <vector>
#include "Dish.h"
#include "Drink.h"
#include "Dessert.h"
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
        std::vector<MenuItem*> menu;
    menu.push_back(new Dish(1, "Борщ", 120, 15, 350));
    menu.push_back(new Drink(2, "Чай", 40, 5, 300, false));
    menu.push_back(new Dessert(3, "Чізкейк", 90, 3, 150, false));

    std::cout << "\n--- Меню ---\n";
    for (MenuItem* item : menu) {
        std::cout << item->getCategory() << ": " << item->describe() << "\n";
    }
    for (MenuItem* item : menu) delete item;
    return 0;
}