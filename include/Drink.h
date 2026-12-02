#pragma once
#include "MenuItem.h"

class Drink : public MenuItem {
private:
    int volume;   // об'єм у мл
    bool cold;    // true - холодний, false - гарячий

public:
    Drink(int id, const std::string& name, double price, int prepTime,
          int volume, bool cold);

    int getVolume() const;
    bool isCold() const;

    std::string getCategory() const override;
    std::string describe() const override;
};