#include "MenuItem.h"

MenuItem::MenuItem(int id, const std::string& name, double price, int prepTime)
    : id(id), name(name), price(price), prepTime(prepTime) {}

int MenuItem::getId() const { return id; }
std::string MenuItem::getName() const { return name; }
double MenuItem::getPrice() const { return price; }
int MenuItem::getPrepTime() const { return prepTime; }