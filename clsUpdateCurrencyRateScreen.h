#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidation.h"

using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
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

    static double _ReadNewRate()
    {
        cout << "\nEnter New Rate: ";
        double newRate = clsInputValidation::ReadDoubleNumber();
        while (newRate <= 0)
        {
            cout << "\nInvalid! Rate must be greater than 0. Enter New Rate: ";
            newRate = clsInputValidation::ReadDoubleNumber();
        }
        return newRate;
    }

    static char _ReadConfirmation()
    {
        char answer = 'n';
        cout << "\nAre you sure you want to update the rate of this currency y/n? ";
        cin >> answer;
        return answer;
    }
public:
    static void UpdateCurrencyRateScreen()
    {
        _DrawScreenHeader("\tUpdate Currency Rate Screen");

        string currencyCode = clsInputValidation::ReadString("Enter Currency Code: ");
        clsCurrency currency = clsCurrency::FindByCode(currencyCode);
        while (currency.IsEmpty())
        {
            cout << "\nInvalid! currency code not found!\n";
            currencyCode = clsInputValidation::ReadString("Enter Currency Code: ");
            currency = clsCurrency::FindByCode(currencyCode);
        }
        _PrintCurrencyCard(currency);

        if (toupper(_ReadConfirmation()) == 'Y')
        {
            cout << "\n\nUpdate Currency Rate:";
            cout << "\n____________________\n";
            currency.UpdateRate(_ReadNewRate());
            cout << "\n____________________\n";

            cout << "\nCurrency rate updated successfully.\n";
            _PrintCurrencyCard(currency);
        }
        else
            cout << "\nUpdating cancelled.\n";
    }
};