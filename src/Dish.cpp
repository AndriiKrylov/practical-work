#include "Dish.h"

Dish::Dish(int id, const std::string& name, double price, int prepTime, int weight)
    : MenuItem(id, name, price, prepTime), weight(weight) {}

int Dish::getWeight() const { return weight; }

std::string Dish::getCategory() const { return "Страва"; }

std::string Dish::describe() const {
    return name + " (" + std::to_string(weight) + " г), "
         + std::to_string(static_cast<int>(price)) + " грн, "
         + "готується " + std::to_string(prepTime) + " хв";
}