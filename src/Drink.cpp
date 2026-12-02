#include "Drink.h"

Drink::Drink(int id, const std::string& name, double price, int prepTime,
             int volume, bool cold)
    : MenuItem(id, name, price, prepTime), volume(volume), cold(cold) {}

int Drink::getVolume() const { return volume; }
bool Drink::isCold() const { return cold; }

std::string Drink::getCategory() const { return "Напій"; }

std::string Drink::describe() const {
    return name + " (" + std::to_string(volume) + " мл, "
         + (cold ? "холодний" : "гарячий") + "), "
         + std::to_string(static_cast<int>(price)) + " грн, "
         + "готується " + std::to_string(prepTime) + " хв";
}