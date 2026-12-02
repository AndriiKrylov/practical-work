#pragma once
#include "MenuItem.h"

class Dessert : public MenuItem {
private:
    int weight;      // вага порції в грамах
    bool hasNuts;    // чи містить горіхи

public:
    Dessert(int id, const std::string& name, double price, int prepTime,
            int weight, bool hasNuts);

    int getWeight() const;
    bool containsNuts() const;

    std::string getCategory() const override;
    std::string describe() const override;
};