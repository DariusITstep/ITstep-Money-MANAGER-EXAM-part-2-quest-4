#pragma once
#include "Account.h"

class Wallet : public Account
{
public:

    Wallet(const std::string& name, double balance = 0.0)
        : Account(name, balance) {
    }

    std::string getType() const override
    {
        return "Wallet";
    }
};