#pragma once
#include <iostream>
#include <string>
#include <limits>
#include <cctype>

namespace Utils {

    // Валидация паспорта: ровно 8 буквенно-цифровых символов
    bool isValidPassport(const std::string& p) {
        if (p.size() != 8) return false;
        for (char c : p) {
            if (!std::isalnum(static_cast<unsigned char>(c))) return false;
        }
        return true;
    }

    std::string inputPassport(const std::string& prompt) {
        std::string p;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, p);
            if (isValidPassport(p)) {
                return p;
            }
            std::cout << "Ошибка: паспорт должен содержать ровно 8 буквенно-цифровых символов (например, AB123456).\n";
        }
    }

    const double MAX_TRANSFER_AMOUNT = 1'000'000.0;

    double inputTransferAmount(const std::string& prompt) {
        double amount;
        while (true) {
            std::cout << prompt;
            if (std::cin >> amount) {
                if (amount <= 0) {
                    std::cout << "Ошибка: сумма должна быть больше нуля.\n";
                }
                else if (amount > MAX_TRANSFER_AMOUNT) {
                    std::cout << "Ошибка: максимальная сумма перевода — " << MAX_TRANSFER_AMOUNT << " руб.\n";
                }
                else {
                    return amount;
                }
            }
            else {
                std::cout << "Ошибка: введите корректное число.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }

    double inputNonNegativeDouble(const std::string& prompt) {
        double value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value && value >= 0) {
                return value;
            }
            std::cout << "Ошибка: введите неотрицательное число.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    std::string inputString(const std::string& prompt) {
        std::string str;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, str);
            if (!str.empty()) {
                return str;
            }
            std::cout << "Ошибка: поле не может быть пустым.\n";
        }
    }
}