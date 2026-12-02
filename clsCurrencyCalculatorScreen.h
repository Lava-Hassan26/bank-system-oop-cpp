#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidation.h"

using namespace std;

class clsCurrencyCalculatorScreen : protected clsScreen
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

    static clsCurrency _GetCurrency(string message)
    {
        string currencyCode = clsInputValidation::ReadString(message);
        clsCurrency currency = clsCurrency::FindByCode(currencyCode);

        while (currency.IsEmpty())
        {
            cout << "\nInvalid! currency code not found!\n";
            currencyCode = clsInputValidation::ReadString(message);
            currency = clsCurrency::FindByCode(currencyCode);
        }
        return currency;
    }

    static double _ReadAmount()
    {
        cout << "\nEnter an amount: ";
        double amount = clsInputValidation::ReadDoubleNumber();

        while (amount <= 0)
        {
            cout << "\nInvalid! Amount must be greater than 0. Enter an amount: ";
            amount = clsInputValidation::ReadDoubleNumber();
        }
        return amount;
    }

    static void _PrintCalculationResult(double amount, clsCurrency currencyFrom, clsCurrency currencyTo)
    {
        cout << "\nConvert from:\n";
        _PrintCurrencyCard(currencyFrom);

        double amountInUSD = currencyFrom.ConvertToUSD(amount);
        cout << "\n" << amount << " " << currencyFrom.GetCurrencyCode()
            << " = " << amountInUSD << " USD\n";

        if (clsString::UpperAllLetters(currencyTo.GetCurrencyCode()) != "USD")
        {
            cout << "\nConvert to:\n";
            _PrintCurrencyCard(currencyTo);

            double convertedAmount = currencyFrom.ConvertToAnotherCurrency(amount, currencyTo);
            cout << "\n" << amount << " " << currencyFrom.GetCurrencyCode()
                << " = " << convertedAmount << " " << currencyTo.GetCurrencyCode() << "\n";
        }
    }
public:
    static void CurrencyCalculatorScreen()
    {
        char answer = 'n';
        do
        {
            system("cls");
            _DrawScreenHeader("\tCurrency Calculator Screen");

            clsCurrency currencyFrom = _GetCurrency("\nEnter a currency code to exchange from: ");
            clsCurrency currencyTo = _GetCurrency("\nEnter a currency code to exchange to: ");

            double amount = _ReadAmount();

            _PrintCalculationResult(amount, currencyFrom, currencyTo);
           
            cout << "\nDo you want to perform another calculation? [Y/N]? ";
            cin >> answer;

        } while (toupper(answer) == 'Y');
    }
};