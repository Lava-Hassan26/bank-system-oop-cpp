#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidation.h"

using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{
private:
    static void _PrintCurrencyCard(clsCurrency& currency)
    {
        cout << "\nThe Following are the Currency Details";
        cout << "\n***************************************";
        cout << "\nCountry: " << currency.GetCountry();
        cout << "\nCode   : " << currency.GetCurrencyCode();
        cout << "\nName   : " << currency.GetCurrencyName();
        cout << "\nRate($): " << currency.GetRate();
        cout << "\n***************************************\n\n";
    }

    static void _PrintResult(clsCurrency& currency)
    {
        if (currency.IsEmpty())
        {
            cout << "\nCurrency Not Found.\n";
            return;
        }

        _PrintCurrencyCard(currency);
    }

public:
    static void FindCurrencyScreen()
    {
        _DrawScreenHeader("\tFind Currency Screen");

        cout << "\nFind by [1]: Code or by [2]: Country? ";
        short userChoice = clsInputValidation::ReadNumberBetween(1, 2);

        switch (userChoice)
        {
        case 1:
        {
            string currencyCode = clsInputValidation::ReadString("Enter Currency Code: ");
            clsCurrency currency = clsCurrency::FindByCode(currencyCode);
            _PrintResult(currency);
            break;
        }
        case 2:
        {
            string currencyCountry = clsInputValidation::ReadString("Enter Currency Country: ");
            clsCurrency currency = clsCurrency::FindByCountry(currencyCountry);
            _PrintResult(currency);
            break;
        }
        }
    }
};