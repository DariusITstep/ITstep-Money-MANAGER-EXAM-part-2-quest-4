#pragma once
#include <string>
#include <ctime>

enum class TransactionType
{
    Income,
    Expense
};

class Transaction
{
private:

    double amount;
    std::string category;
    std::time_t time;
    TransactionType type;

public:

    Transaction(double amount, const std::string& category, TransactionType type)
        : amount(amount), category(category), type(type)
    {
        time = std::time(nullptr);
    }

    double getAmount() const { return amount; }
    const std::string& getCategory() const { return category; }
    std::time_t getTime() const { return time; }
    TransactionType getType() const { return type; }
};