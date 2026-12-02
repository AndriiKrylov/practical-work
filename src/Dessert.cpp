#include "Dessert.h"

Dessert::Dessert(int id, const std::string& name, double price, int prepTime,
                 int weight, bool hasNuts)
    : MenuItem(id, name, price, prepTime), weight(weight), hasNuts(hasNuts) {}

int Dessert::getWeight() const { return weight; }
bool Dessert::containsNuts() const { return hasNuts; }

std::string Dessert::getCategory() const { return "Десерт"; }

std::string Dessert::describe() const {
    return name + " (" + std::to_string(weight) + " г"
         + (hasNuts ? ", містить горіхи" : "") + "), "
         + std::to_string(static_cast<int>(price)) + " грн, "
         + "готується " + std::to_string(prepTime) + " хв";
}