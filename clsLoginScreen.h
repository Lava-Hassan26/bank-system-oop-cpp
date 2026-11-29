#pragma once
#include <iostream>
#include "clsUser.h"
#include "Global.h"
#include "clsScreen.h"
#include "clsMainScreen.h"

class clsLoginScreen : protected clsScreen
{
private:
	static bool _Login()
	{
        bool isLoginFailed = false;
        const short maxLoginAttempts = 3;
        short remainingAttempts = maxLoginAttempts;
        string username = "", password = "";

        do
        {
            if (isLoginFailed)
            {
                system("cls");
                _DrawScreenHeader("\t     Login Screen");
                cout << "Invalid username/password!\n";
                remainingAttempts--;

                if (remainingAttempts == 0)
                {
                    cout << "\n\nYour account is locked after " << maxLoginAttempts
                        << " failed login attempts.\n\n\n";
                    return false;
                }

                cout << "You have " << remainingAttempts
                    << (remainingAttempts == 1 ? " trial" : " trials")
                    << " left.\n";
            }

            cout << "\nEnter username: ";
            cin >> username;

            cout << "\nEnter password: ";
            cin >> password;

            currentUser = clsUser::Find(username, password);
            isLoginFailed = currentUser.IsEmpty();

        } while (isLoginFailed);

        currentUser.LoginRegister();
        return true;
	}

public:
	static bool LoginScreen()
	{
        system("cls");
        _DrawScreenHeader("\t     Login Screen");

        if (_Login())
        {
            clsMainScreen::MainMenuScreen();
            return true;
        }

        return false;
	}
};