#include <iostream>
#include <string>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string accountHolderName;
    double balance;

public:
    BankAccount(int accNum, string name, double bal = 0.0)
    {
        accountNumber = accNum;
        accountHolderName = name;
        balance = bal;
    }

    void deposit(double amount)
    {
        balance += amount;
        cout << "Amount Deposited: " << amount << endl;
    }

    void withdraw(double amount)
    {
        if (amount > balance)
        {
            cout << "Insufficient Balance!" << endl;
            return;
        }
        balance -= amount;
        cout << "Amount Withdrawn: " << amount << endl;
    }

    double getBalance()
    {
        return balance;
    }

    void displayAccountInfo()
    {
        cout << "\n--- Account Details ---\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Balance: " << balance << endl;
    }
};

class SavingAccount : public BankAccount
{
private:
    double interestRate;

public:
    SavingAccount(int accNum, string name, double bal, double rate)
        : BankAccount(accNum, name, bal)
    {
        interestRate = rate;
    }

    double calculateInterest()
    {
        return getBalance() * interestRate / 100.0;
    }
};

class CheckingAccount : public BankAccount
{
private:
    double overdraftLimit;

public:
    CheckingAccount(int accNum, string name, double bal, double limit)
        : BankAccount(accNum, name, bal)
    {
        overdraftLimit = limit;
    }

    bool checkOverdraft(double amount)
    {
        return (amount <= getBalance() + overdraftLimit);
    }

    void withdraw(double amount)
    {
        if (!checkOverdraft(amount))
        {
            cout << "Overdraft limit exceeded!" << endl;
            return;
        }
        BankAccount::withdraw(amount);
    }
};

class FixedDepositAccount : public BankAccount
{
private:
    int term;

public:
    FixedDepositAccount(int accNum, string name, double bal, int t)
        : BankAccount(accNum, name, bal)
    {
        term = t;
    }

    double calculateInterest()
    {
        double rate = 7.5;
        return (getBalance() * rate * term) / (12 * 100);
    }
};

int main()
{
    int choice;

    SavingAccount sa(101, "Utsav", 5000, 4.5);
    CheckingAccount ca(102, "Raj", 3000, 2000);
    FixedDepositAccount fda(103, "Amit", 10000, 12);

    while (true)
    {
        cout << "\n===== BANK MENU =====\n";
        cout << "1. Saving Account Info\n";
        cout << "2. Checking Account Info\n";
        cout << "3. Fixed Deposit Account Info\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 4)
            break;

        double amt;
        switch (choice)
        {
        case 1:
            sa.displayAccountInfo();
            cout << "Interest Earned: " << sa.calculateInterest() << endl;
            break;

        case 2:
            ca.displayAccountInfo();
            cout << "Enter amount to withdraw: ";
            cin >> amt;
            ca.withdraw(amt);
            break;

        case 3:
            fda.displayAccountInfo();
            cout << "FD Interest: " << fda.calculateInterest() << endl;
            break;

        default:
            cout << "Invalid Choice!" << endl;
        }
    }

    return 0;
}
