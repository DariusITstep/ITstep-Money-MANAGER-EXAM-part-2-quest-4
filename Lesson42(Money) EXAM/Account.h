#pragma once
#include <string>
#include <vector>
#include "Transaction.h"

class Account
{
protected:

    std::string name;
    double balance = 0.0;
    std::vector<Transaction> history;

public:

    Account(const std::string& name, double balance = 0.0)
        : name(name), balance(balance) {
    }

    virtual ~Account() = default;

    virtual std::string getType() const
    {
        return "Account";
    }

    void deposit(double amount, const std::string& category)
    {
        if (amount <= 0) return;

        balance += amount;
        history.emplace_back(amount, category, TransactionType::Income);
    }

    void withdraw(double amount, const std::string& category)
    {
        if (amount <= 0) return;

        balance -= amount;
        history.emplace_back(amount, category, TransactionType::Expense);
    }

    const std::string& getName() const { return name; }
    double getBalance() const { return balance; }

    const std::vector<Transaction>& getHistory() const
    {
        return history;
    }
};