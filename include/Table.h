#pragma once
#include <string>

enum class TableState {
    Free,
    Reserved,
    Occupied,
    OrderPlaced,
    Cooking,
    Served,
    Paid
};

class Table {
private:
    int id;
    int capacity;
    TableState state;

public:
    Table(int id, int capacity);

    int getId() const;
    int getCapacity() const;
    TableState getState() const;
    std::string getStateName() const;

    bool isFree() const;
    bool changeState(TableState newState);
};