#pragma once
#include "Account.h"

enum class CardType
{
    Debit,
    Credit
};

class Card : public Account
{
private:

    CardType type;

public:

    Card(const std::string& name, CardType type, double balance = 0.0)
        : Account(name, balance), type(type) {
    }

    std::string getType() const override
    {
        return (type == CardType::Debit) ? "Debit" : "Credit";
    }

    CardType getCardType() const { return type; }
};