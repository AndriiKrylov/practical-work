#include "Menu.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <vector>

Menu::Menu(Restaurant& restaurant) : restaurant(restaurant) {}

int Menu::readInt(const std::string& prompt, int min, int max) const {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return min;   // кінець вводу
        try {
            size_t pos = 0;
            int value = std::stoi(line, &pos);
            if (pos != line.size()) throw std::invalid_argument("extra");
            if (value >= min && value <= max) return value;
        } catch (...) {
        }
        std::cout << "Некоректне значення. Введіть число від "
                  << min << " до " << max << ".\n";
    }
}

std::string Menu::readLine(const std::string& prompt) const {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

void Menu::printMenu() const {
    std::cout << "\n===== РЕСТОРАН =====\n"
              << " 1. Забронювати столик\n"
              << " 2. Прихід гостей\n"
              << " 3. Прийняти замовлення\n"
              << " 4. Кухня: почати готувати\n"
              << " 5. Кухня: страви готові\n"
              << " 6. Подати страви\n"
              << " 7. Оплата\n"
              << " 8. Звільнити столик\n"
              << " 9. Стан столиків\n"
              << "10. Бронювання (за часом)\n"
              << "11. Меню (за ціною)\n"
              << "12. Пошук у меню\n"
              << "13. Історія дій\n"
              << " 0. Вихід\n";
}

void Menu::orderDialog() {
    int table = readInt("Номер столика: ", 1, 100);
    restaurant.showMenu();
    std::string line = readLine("Номери позицій через пропуск (напр. 1 3 5): ");

    std::istringstream input(line);
    std::vector<int> ids;
    std::string token;
    while (input >> token) {
        try {
            size_t pos = 0;
            int value = std::stoi(token, &pos);
            if (pos != token.size()) throw std::invalid_argument("extra");
            ids.push_back(value);
        } catch (...) {
            std::cout << "Помилка: \"" << token << "\" не є номером позиції.\n";
            return;
        }
    }
    restaurant.takeOrder(table, ids);
}

void Menu::run() {
    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("Ваш вибір: ", 0, 13);

        switch (choice) {
            case 1: {
                std::string name = readLine("Ім'я гостя: ");
                int count = readInt("Кількість гостей: ", 1, 20);
                int hour = readInt("Година (0-23): ", 0, 23);
                restaurant.bookTable(name, count, hour);
                break;
            }
            case 2:
                restaurant.guestsArrived(readInt("Номер броні: ", 1, 100000));
                break;
            case 3:
                orderDialog();
                break;
            case 4:
                restaurant.startCooking();
                break;
            case 5:
                restaurant.finishCooking(readInt("Номер столика: ", 1, 100));
                break;
            case 6:
                restaurant.serveOrder(readInt("Номер столика: ", 1, 100));
                break;
            case 7:
                restaurant.payBill(readInt("Номер столика: ", 1, 100));
                break;
            case 8:
                restaurant.releaseTable(readInt("Номер столика: ", 1, 100));
                break;
            case 9:
                restaurant.showTables();
                break;
            case 10:
                restaurant.showReservationsByTime();
                break;
            case 11:
                restaurant.showMenuByPrice();
                break;
            case 12:
                restaurant.searchMenu(readLine("Назва або частина назви: "));
                break;
            case 13:
                restaurant.showHistory();
                break;
            case 0:
                std::cout << "До побачення!\n";
                break;
        }
    }
}