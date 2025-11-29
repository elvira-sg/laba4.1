#include "Account.h"

std::ostream& operator<<(std::ostream& os, const Client& c) {
    os << "[Клиент] Имя: " << c.name << ", Паспорт: " << c.passport
        << ", Баланс: " << c.balance << " руб.";
    return os;
}

Client operator+(const Client& c, double amount) {
    Client res = c;
    res.deposit(amount);
    return res;
}

bool operator==(const Client& c1, const Client& c2) {
    return c1.passport == c2.passport;
}