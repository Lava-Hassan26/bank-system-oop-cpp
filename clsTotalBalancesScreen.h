#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidation.h"

class clsTotalBalancesScreen : protected clsScreen
{
private:
    static void _PrintBalancesListHeader()
    {
        cout << setw(30) << left << "" << "\n\t\t\t__________________________________________________________________\n\n";
        cout << setw(30) << left << "" << "| " << left << setw(16) << "Account Number";
        cout << "| " << left << setw(25) << "Client Name";
        cout << "| " << left << setw(15) << "Balance";
        cout << setw(30) << left << "" << "\n\t\t\t__________________________________________________________________\n";
    }

    static void _PrintClientBalanceRecordLine(clsBankClient& client)
    {
        cout << setw(30) << left << "" << "| " << left << setw(16) << client.GetAccountNumber();
        cout << "| " << left << setw(25) << client.GetFullName();
        cout << "| " << left << setw(15) << client.GetBalance() << endl;
    }

public:
    static void TotalBalancesListScreen()
    {
        vector<clsBankClient> vClients = clsBankClient::GetClientsList();

        string title = "\t  Balances List Screen";
        string subTitle = "\t    (" + to_string(vClients.size()) + ") Client(s).";

        _DrawScreenHeader(title, subTitle);
        _PrintBalancesListHeader();

        if (vClients.empty())
            cout << "\n" << setw(30) << left << "" << "No Clients Available in the System.\n\n";

        else
        {
            for (clsBankClient& client : vClients)
                _PrintClientBalanceRecordLine(client);
        }
        double totalBalances = clsBankClient::GetTotalBalances();
        cout << setw(13) << left << "" << "\t\t__________________________________________________________________\n\n";
        cout << setw(13) << left << "" << "\t\t\t\t\tTotal Balances = " << totalBalances << "\n\n";
    }
};