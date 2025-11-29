#pragma once
#include "Account.h"
#include <vector>
#include <stdexcept>

class Bank {
private:
    std::vector<Client> clients;

public:
    void addClient(const Client& client);
    Client* findClientByPassport(const std::string& passport);
    void listAllClients() const;
    void transfer(const std::string& fromPassport, const std::string& toPassport, double amount);
};