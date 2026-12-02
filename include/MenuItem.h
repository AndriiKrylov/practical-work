#pragma once
#include <string>

class MenuItem {
protected:
    int id;
    std::string name;
    double price;
    int prepTime;   // час приготування в хвилинах

public:
    MenuItem(int id, const std::string& name, double price, int prepTime);
    virtual ~MenuItem() = default;

    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getPrepTime() const;

    // Чисто віртуальні методи: кожен нащадок реалізує їх по-своєму
    virtual std::string getCategory() const = 0;
    virtual std::string describe() const = 0;
};