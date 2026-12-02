#pragma once
#include "MenuItem.h"

class Dish : public MenuItem {
private:
    int weight;   // вага порції в грамах

public:
    Dish(int id, const std::string& name, double price, int prepTime, int weight);

    int getWeight() const;

    std::string getCategory() const override;
    std::string describe() const override;
};