#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

#include "Account.h"
#include "Wallet.h"
#include "Card.h"

class FinanceManager
{
private:

    std::vector<Account*> accounts;
    std::string fileName = "data.txt";

    Account* find(const std::string& name)
    {
        for (auto acc : accounts)
            if (acc->getName() == name)
                return acc;

        return nullptr;
    }

public:

    // CLEAN MEMORY
    ~FinanceManager()
    {
        save();
        for (auto acc : accounts)
        {
            delete acc;
        }
        accounts.clear();
    }

    // ADD
    void addWallet(const std::string& name)
    {
        if (name.empty()) return;

        accounts.push_back(new Wallet(name));
        save();
    }

    void addCard(const std::string& name, CardType type)
    {
        if (name.empty()) return;

        accounts.push_back(new Card(name, type));
        save();
    }

    // OPERATIONS
    void deposit(const std::string& name, double amount, const std::string& cat)
    {
        if (amount <= 0) return;

        Account* acc = find(name);
        if (!acc) return;

        acc->deposit(amount, cat);
        save();
    }

    void withdraw(const std::string& name, double amount, const std::string& cat)
    {
        if (amount <= 0) return;

        Account* acc = find(name);
        if (!acc) return;

        acc->withdraw(amount, cat);
        save();
    }

    void transfer(const std::string& from, const std::string& to, double amount)
    {
        if (amount <= 0) return;

        Account* a = find(from);
        Account* b = find(to);

        if (!a || !b) return;

        a->withdraw(amount, "Transfer");
        b->deposit(amount, "Transfer");

        save();
    }

    // TOTAL
    double totalBalance() const
    {
        double sum = 0;

        for (auto acc : accounts)
            sum += acc->getBalance();

        return sum;
    }

    const std::vector<Account*>& getAccounts() const
    {
        return accounts;
    }

    // REPORT
    void report(const std::string& file)
    {
        std::ofstream out(file);

        for (auto acc : accounts)
        {
            out << "ACCOUNT | "
                << acc->getType() << " | "
                << acc->getName() << " | "
                << acc->getBalance()
                << "\n";

            for (const auto& t : acc->getHistory())
            {
                out << (t.getType() == TransactionType::Income ? "IN" : "OUT")
                    << " | " << t.getAmount()
                    << " | " << t.getCategory()
                    << "\n";
            }

            out << "----------------\n";
        }
    }

    // TOP EXPENSES
    void topExpenses(const std::string& file)
    {
        std::vector<Transaction> all;

        for (auto acc : accounts)
            for (const auto& t : acc->getHistory())
                if (t.getType() == TransactionType::Expense)
                    all.push_back(t);

        std::sort(all.begin(), all.end(), [](const Transaction& a, const Transaction& b)
            {
                return a.getAmount() > b.getAmount();
            });

        std::ofstream out(file);

        out << "TOP 3 EXPENSES\n";

        for (size_t i = 0; i < all.size() && i < 3; i++)
            out << all[i].getAmount() << " | " << all[i].getCategory() << "\n";
    }

    // TOP CATEGORIES
    void topCategories(const std::string& file)
    {
        std::vector<std::pair<std::string, double>> cats;

        for (auto acc : accounts)
        {
            for (const auto& t : acc->getHistory())
            {
                if (t.getType() == TransactionType::Expense)
                {
                    auto it = std::find_if(cats.begin(), cats.end(), [&](auto& p)
                        {
                            return p.first == t.getCategory();
                        });

                    if (it == cats.end())
                        cats.push_back({ t.getCategory(), t.getAmount() });
                    else
                        it->second += t.getAmount();
                }
            }
        }

        std::sort(cats.begin(), cats.end(), [](auto& a, auto& b)
            {
                return a.second > b.second;
            });

        std::ofstream out(file);

        out << "TOP 3 CATEGORIES\n";

        for (size_t i = 0; i < cats.size() && i < 3; i++)
            out << cats[i].first << " | " << cats[i].second << "\n";
    }

    // SAVE
    void save()
    {
        std::ofstream out(fileName);

        for (auto acc : accounts)
        {
            out << "ACC | "
                << acc->getType() << " | "
                << acc->getName() << " | "
                << acc->getBalance()
                << "\n";
        }
    }

    // LOAD
    void load()
    {
        std::ifstream in(fileName);
        if (!in.is_open()) return;

        std::string tag, type, name;
        double balance;

        while (true)
        {
            if (!(in >> tag)) break;

            in.ignore(100, '|');   // after  ACC
            in >> type;

            in.ignore(100, '|');
            in >> name;

            in.ignore(100, '|');
            in >> balance;

            if (tag == "ACC")
            {
                if (type == "Wallet")
                    accounts.push_back(new Wallet(name, balance));

                else if (type == "Debit")
                    accounts.push_back(new Card(name, CardType::Debit, balance));

                else if (type == "Credit")
                    accounts.push_back(new Card(name, CardType::Credit, balance));
            }
        }
    }
};