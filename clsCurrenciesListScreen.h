#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsScreen.h"
#include "clsCurrency.h"

using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{
private:
    static void _PrintCurrencyRecordLine(clsCurrency currency)
    {
        cout << setw(8) << left << "" << "| " << setw(30) << left << currency.GetCountry();
        cout << "| " << setw(8) << left << currency.GetCurrencyCode();
        cout << "| " << setw(45) << left << currency.GetCurrencyName();
        cout << "| " << setw(10) << left << currency.GetRate();
    }

public:
    static void CurrenciesListScreen()
    {
        vector<clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();

        string title = "\t  Currencies List Screen";
        string subTitle = "\t    (" + to_string(vCurrencies.size()) + ") Currency.";

        _DrawScreenHeader(title, subTitle);

        cout << "\n" << setw(8) << left << ""
            << "______________________________________________________________________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(8) << "Code";
        cout << "| " << left << setw(45) << "Name";
        cout << "| " << left << setw(10) << "Rate/(1$)";

        cout << "\n" << setw(8) << left << ""
            << "______________________________________________________________________________________________________\n" << endl;

        if (vCurrencies.empty())
        {
            cout << setw(8) << left << "" << "\t\t\t\tNo Currencies Available In the System!\n";
        }
        else
        {
            for (const clsCurrency& currency : vCurrencies)
            {
                _PrintCurrencyRecordLine(currency);
                cout << endl;
            }
        }

        cout << "\n" << setw(8) << left << ""
            << "______________________________________________________________________________________________________\n" << endl;
    }
};