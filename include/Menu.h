#pragma once
#include <string>
#include "Restaurant.h"

class Menu {
private:
    Restaurant& restaurant;

    // Читання з перевіркою: повторює запит, поки не введено коректне число
    int readInt(const std::string& prompt, int min, int max) const;
    std::string readLine(const std::string& prompt) const;
    void printMenu() const;
    void orderDialog();

public:
    explicit Menu(Restaurant& restaurant);
    void run();
};