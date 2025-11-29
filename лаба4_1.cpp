#include "Bank.h"
#include "Utils.h"
#include <iostream>
#include <clocale>
#include <Windows.h> 

int main() {
    SetConsoleCP(1251);      // ввод в консоли — кириллица
    SetConsoleOutputCP(1251); // вывод в консоль — кириллица
    setlocale(LC_ALL, "Russian");
    Bank bank;
    int choice;

    while (true) {
        std::cout << "\n=== Банковская система ===\n";
        std::cout << "1. Добавить клиента\n";
        std::cout << "2. Пополнить счёт\n";
        std::cout << "3. Показать всех клиентов\n";
        std::cout << "4. Перевести деньги\n";
        std::cout << "5. Показать информацию о менеджере\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите действие: ";

        std::cin >> choice;
        std::cin.ignore();

        try {
            switch (choice) {
            case 1: {
                std::string name = Utils::inputString("Введите имя клиента: ");
                std::string passport = Utils::inputPassport("Введите паспорт (8 букв/цифр, например AB123456): ");
                double balance = Utils::inputNonNegativeDouble("Введите начальный баланс: ");
                bank.addClient(Client(name, passport, balance));
                break;
            }
            case 2: {
                std::string passport = Utils::inputPassport("Введите паспорт клиента: ");
                Client* c = bank.findClientByPassport(passport);
                if (!c) {
                    std::cout << "Клиент не найден.\n";
                    break;
                }
                double amount = Utils::inputNonNegativeDouble("Введите сумму пополнения: ");
                c->deposit(amount);
                std::cout << "Счёт пополнен. Новый баланс: " << c->getBalance() << " руб.\n";
                break;
            }
            case 3:
                bank.listAllClients();
                break;
            case 4: {
                std::string from = Utils::inputPassport("Паспорт отправителя: ");
                std::string to = Utils::inputPassport("Паспорт получателя: ");
                double amount = Utils::inputTransferAmount("Сумма перевода (макс. 1 000 000 руб.): ");
                bank.transfer(from, to, amount);
                break;
            }
            case 5: {
                BankManager mgr("Ева Иванова", "EF987654", 5000.0, "Руководитель отдела");
                mgr.printAllInfo();
                break;
            }
            case 0:
                std::cout << "До свидания!\n";
                return 0;
            default:
                std::cout << "Неверный выбор. Попробуйте снова.\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Ошибка: " << e.what() << "\n";
        }
    }
}