#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"

class clsWithdrawScreen : protected clsScreen
{
private:
    static string _ReadAccountNumber()
    {
        return clsInputValidation::ReadString("Enter the account number: ");
    }

    static void _PrintClientCard(clsBankClient& client)
    {
        cout << "\nThe Following are the Client Details";
        cout << "\n***************************************";
        cout << "\nFirst Name     : " << client.GetFirstName();
        cout << "\nLast Name      : " << client.GetLastName();
        cout << "\nFull Name      : " << client.GetFullName();
        cout << "\nEmail          : " << client.GetEmail();
        cout << "\nPhone Number   : " << client.GetPhone();
        cout << "\nAccount Number : " << client.GetAccountNumber();
        cout << "\nPin Code       : " << client.GetPinCode();
        cout << "\nAccount Balance: " << client.GetBalance();
        cout << "\n***************************************\n\n";
    }

    static double _ReadWithdrawAmount(double currentBalance)
    {
        cout << "\nEnter Withdraw Amount: ";
        double amount = clsInputValidation::ReadDoubleNumber();

        while (amount <= 0 || amount > currentBalance)
        {
            if (amount <= 0)
            {
                cout << "Invalid amount! Please enter a positive number: ";
            }
            else
            {
                cout << "The amount exceeds the balance. Enter a smaller amount: ";
            }
            amount = clsInputValidation::ReadDoubleNumber();
        }

        return amount;
    }

public:
    static void WithdrawScreen()
    {
        _DrawScreenHeader("\t   Withdraw Screen");

        string accountNumber = _ReadAccountNumber();
        clsBankClient client = clsBankClient::Find(accountNumber);

        while (client.IsEmpty())
        {
            cout << "\nClient with account number " << accountNumber << " not found!\n\n";
            accountNumber = _ReadAccountNumber();
            client = clsBankClient::Find(accountNumber);
        }

        _PrintClientCard(client);

        double withdrawAmount = _ReadWithdrawAmount(client.GetBalance());

        char userChoice = 'y';
        cout << "Are you sure you want to withdraw this amount? [y/n]? ";
        cin >> userChoice;

        if (tolower(userChoice) == 'y')
        {
            if (client.Withdraw(withdrawAmount))
            {
                cout << "\nWithdraw done successfully.\n";
                cout << "New Account Balance: " << client.GetBalance() << "\n\n";
            }
            else
            {
                cout << "\nError! Unable to complete withdrawal.\n\n";
            }
        }
        else
            cout << "\nWithdraw cancelled.\n\n";
    }
};