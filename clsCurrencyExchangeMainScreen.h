#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidation.h"
#include "clsFindCurrencyScreen.h"
#include "clsCurrenciesListScreen.h"
#include "clsCurrencyCalculatorScreen.h"
#include "clsUpdateCurrencyRateScreen.h"

using namespace std;

class clsCurrencyExchangeMainScreen : protected clsScreen
{
private:
    enum enCurrencyMainMenu
    {
        ListCurrencies = 1, FindCurrency, UpdateRate, CurrencyCalculator, MainMenu
    };

    static enCurrencyMainMenu _ReadCurrencyMainMenu()
    {
        short userChoice = 0;

        cout << setw(37) << left << "" << "Enter your choice [1-5]: ";
        userChoice = clsInputValidation::ReadNumberBetween(1, 5);

        return (enCurrencyMainMenu)userChoice;
    }

    static void _GoBackToCurrencyMainMenu()
    {
        cout << setw(37) << left << "" << "Press any key to go back to currency menu . . . ";
        system("pause>0");
        system("cls");
        CurrencyExchangeMainMenuScreen();
    }

    static void _CurrenciesListScreen()
    {
        clsCurrenciesListScreen::CurrenciesListScreen();
    }

    static void _FindCurrencyScreen()
    {
        clsFindCurrencyScreen::FindCurrencyScreen();
    }

    static void _UpdateRateScreen()
    {
        clsUpdateCurrencyRateScreen::UpdateCurrencyRateScreen();
    }

    static void _CurrencyCalculatorScreen()
    {
        clsCurrencyCalculatorScreen::CurrencyCalculatorScreen();
    }

    static void _ExecuteMainMenu(enCurrencyMainMenu userChoice)
    {
        switch (userChoice)
        {
        case enCurrencyMainMenu::ListCurrencies:
            system("cls");
            _CurrenciesListScreen();
            _GoBackToCurrencyMainMenu();
            break;

        case enCurrencyMainMenu::FindCurrency:
            system("cls");
            _FindCurrencyScreen();
            _GoBackToCurrencyMainMenu();
            break;

        case enCurrencyMainMenu::UpdateRate:
            system("cls");
            _UpdateRateScreen();
            _GoBackToCurrencyMainMenu();
            break;

        case enCurrencyMainMenu::CurrencyCalculator:
            system("cls");
            _CurrencyCalculatorScreen();
            _GoBackToCurrencyMainMenu();
            break;

        case enCurrencyMainMenu::MainMenu:
            system("cls");
            break;
        }
    }

public:
	static void CurrencyExchangeMainMenuScreen()
	{
        system("cls");
        _DrawScreenHeader("   Currency Exchange Main Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tCurrency Exchange Main\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator\n";
        cout << setw(37) << left << "" << "\t[5] Main Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _ExecuteMainMenu(_ReadCurrencyMainMenu());
	}
};