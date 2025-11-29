#include "Bank.h"
#include <algorithm>
#include <iostream>

void Bank::addClient(const Client& client) {
    if (findClientByPassport(client.getPassport())) {
        throw std::runtime_error("Клиент с таким паспортом уже существует.");
    }
    clients.push_back(client);
    std::cout << "Клиент добавлен успешно.\n";
}

Client* Bank::findClientByPassport(const std::string& passport) {
    auto it = std::find_if(clients.begin(), clients.end(),
        [&passport](const Client& c) { return c.getPassport() == passport; });
    return (it != clients.end()) ? &(*it) : nullptr;
}

void Bank::listAllClients() const {
    if (clients.empty()) {
        std::cout << "Нет зарегистрированных клиентов.\n";
        return;
    }
    std::cout << "\n--- Список клиентов ---\n";
    for (size_t i = 0; i < clients.size(); ++i) {
        std::cout << (i + 1) << ". " << clients[i] << "\n";
    }
}

void Bank::transfer(const std::string& fromPassport, const std::string& toPassport, double amount) {
    if (amount <= 0 || amount > 1'000'000.0) {
        throw std::runtime_error("Сумма перевода вне допустимого диапазона (1 – 1 000 000 руб.).");
    }

    Client* from = findClientByPassport(fromPassport);
    Client* to = findClientByPassport(toPassport);

    if (!from) throw std::runtime_error("Отправитель не найден.");
    if (!to) throw std::runtime_error("Получатель не найден.");

    if (!from->withdraw(amount)) {
        throw std::runtime_error("Недостаточно средств у отправителя.");
    }
    to->deposit(amount);
    std::cout << "Перевод на " << amount << " руб. выполнен успешно.\n";
}