#include "Table.h"

Table::Table(int id, int capacity)
    : id(id), capacity(capacity), state(TableState::Free) {}

int Table::getId() const { return id; }
int Table::getCapacity() const { return capacity; }
TableState Table::getState() const { return state; }

bool Table::isFree() const { return state == TableState::Free; }

std::string Table::getStateName() const {
    switch (state) {
        case TableState::Free:        return "Вільний";
        case TableState::Reserved:    return "Заброньований";
        case TableState::Occupied:    return "Зайнятий";
        case TableState::OrderPlaced: return "Замовлення прийнято";
        case TableState::Cooking:     return "Готується";
        case TableState::Served:      return "Страви подано";
        case TableState::Paid:        return "Сплачено";
    }
    return "Невідомо";
}

bool Table::changeState(TableState newState) {
    bool allowed = false;
    switch (state) {
        case TableState::Free:        allowed = (newState == TableState::Reserved); break;
        case TableState::Reserved:    allowed = (newState == TableState::Occupied
                                              || newState == TableState::Free); break;
        case TableState::Occupied:    allowed = (newState == TableState::OrderPlaced); break;
        case TableState::OrderPlaced: allowed = (newState == TableState::Cooking); break;
        case TableState::Cooking:     allowed = (newState == TableState::Served); break;
        case TableState::Served:      allowed = (newState == TableState::Paid); break;
        case TableState::Paid:        allowed = (newState == TableState::Free); break;
    }
    if (allowed) state = newState;
    return allowed;
}