#include <iostream>
#include <limits>
#include "FinanceManager.h"

using namespace std;

// ================= VALIDATION =================

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getInt()
{
    int x;
    while (!(cin >> x))
    {
        cout << "Invalid input. Try again: ";
        clearInput();
    }
    return x;
}

double getDouble()
{
    double x;
    while (!(cin >> x))
    {
        cout << "Invalid number. Try again: ";
        clearInput();
    }
    return x;
}

string getString()
{
    string s;
    cin >> s;
    return s;
}

// ================= MAIN =================

int main()
{
    FinanceManager manager;
    manager.load();

    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "        FINANCE MANAGEMENT SYSTEM   \n";
        cout << "====================================\n";

        cout << "1. Show all accounts\n";
        cout << "2. Create wallet\n";
        cout << "3. Create debit card\n";
        cout << "4. Create credit card\n";
        cout << "------------------------------------\n";
        cout << "5. Deposit money\n";
        cout << "6. Withdraw money\n";
        cout << "7. Transfer between accounts\n";
        cout << "------------------------------------\n";
        cout << "8. Generate full report\n";
        cout << "9. Top 3 expenses\n";
        cout << "10. Top 3 categories\n";
        cout << "------------------------------------\n";
        cout << "0. Exit system\n";
        cout << "====================================\n";

        cout << "Enter choice: ";
        choice = getInt();

        switch (choice)
        {
        case 1:
        {
            cout << "\n--- ACCOUNTS ---\n";

            for (auto acc : manager.getAccounts())
            {
                cout << acc->getType()
                    << " | "
                    << acc->getName()
                    << " | Balance: "
                    << acc->getBalance()
                    << "\n";
            }

            break;
        }

        case 2:
        {
            cout << "\nCreate wallet\nName: ";
            string name = getString();

            manager.addWallet(name);
            cout << "Wallet created\n";
            break;
        }

        case 3:
        {
            cout << "\nCreate debit card\nName: ";
            string name = getString();

            manager.addCard(name, CardType::Debit);
            cout << "Debit card created\n";
            break;
        }

        case 4:
        {
            cout << "\nCreate credit card\nName: ";
            string name = getString();

            manager.addCard(name, CardType::Credit);
            cout << "Credit card created\n";
            break;
        }

        case 5:
        {
            cout << "\nDeposit\nAccount: ";
            string name = getString();

            cout << "Amount: ";
            double amount = getDouble();

            cout << "Category: ";
            string cat = getString();

            manager.deposit(name, amount, cat);
            cout << "Deposit completed\n";
            break;
        }

        case 6:
        {
            cout << "\nWithdraw\nAccount: ";
            string name = getString();

            cout << "Amount: ";
            double amount = getDouble();

            cout << "Category: ";
            string cat = getString();

            manager.withdraw(name, amount, cat);
            cout << "Withdraw completed\n";
            break;
        }

        case 7:
        {
            cout << "\nTransfer\nFrom: ";
            string from = getString();

            cout << "To: ";
            string to = getString();

            cout << "Amount: ";
            double amount = getDouble();

            manager.transfer(from, to, amount);
            cout << "Transfer completed\n";
            break;
        }

        case 8:
        {
            manager.report("report.txt");
            cout << "Report generated\n";
            break;
        }

        case 9:
        {
            manager.topExpenses("top_expenses.txt");
            cout << "Top expenses saved\n";
            break;
        }

        case 10:
        {
            manager.topCategories("top_categories.txt");
            cout << "Top categories saved\n";
            break;
        }

        case 0:
        {
            manager.save();
            cout << "\nSaving data and exiting...\n";
            break;
        }

        default:
        {
            cout << "Invalid choice\n";
            break;
        }

        }

    } while (choice != 0);

    return 0;
}