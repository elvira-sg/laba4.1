#pragma once
#include <string>
#include <iostream>

class Person {
protected:
    std::string name;
    std::string passport;

public:
    Person(const std::string& n = "", const std::string& p = "") : name(n), passport(p) {}
    virtual void printInfo() const {
        std::cout << "Имя: " << name << ", Паспорт: " << passport << "\n";
    }
    const std::string& getPassport() const { return passport; }
    virtual ~Person() = default;
};

class Client : virtual public Person {
protected:
    double balance;

public:
    Client(const std::string& n = "", const std::string& p = "", double b = 0.0)
        : Person(n, p), balance(b < 0 ? 0.0 : b) {}

    void deposit(double amount) {
        if (amount > 0) balance += amount;
    }
    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    }
    double getBalance() const { return balance; }

    friend std::ostream& operator<<(std::ostream& os, const Client& c);
    friend Client operator+(const Client& c, double amount);
    friend bool operator==(const Client& c1, const Client& c2);
};

class Employee : virtual public Person {
protected:
    std::string position;

public:
    Employee(const std::string& n = "", const std::string& p = "", const std::string& pos = "")
        : Person(n, p), position(pos) {}

    void printInfo() const override {
        Person::printInfo();
        std::cout << "Должность: " << position << "\n";
    }
};

class BankManager : public Client, public Employee {
public:
    BankManager(const std::string& n, const std::string& p, double b, const std::string& pos)
        : Person(n, p), Client(n, p, b), Employee(n, p, pos) {}

    void printAllInfo() const {
        std::cout << "=== Менеджер ===\n";
        Client::printInfo();
        std::cout << "Баланс: " << Client::getBalance() << " руб.\n";
        std::cout << "Должность: " << position << "\n";
    }
};