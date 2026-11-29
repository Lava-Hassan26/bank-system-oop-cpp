#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
#include "clsScreen.h"
#include "clsString.h"
#include "clsUser.h"
#include "clsInputValidation.h"

class clsListUsersScreen : protected clsScreen
{
private:
    static void _PrintUsersInfoHeader()
    {
        cout << setw(8) << left << "" << "\n\t__________________________________________________________________________________________________________\n\n";
        cout << setw(8) << left << "" << "| " << left << setw(12) << "UserName";
        cout << "| " << left << setw(20) << "Full Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(12) << "Permissions";
        cout << setw(8) << left << "" << "\n\t__________________________________________________________________________________________________________\n";
    }

    static void _PrintUserRecordLine(clsUser& user)
    {
        cout << setw(8) << left << "" << "| " << setw(12) << left << user.GetUserName();
        cout << "| " << setw(20) << left << user.GetFullName();
        cout << "| " << setw(12) << left << user.GetPhone();
        cout << "| " << setw(25) << left << user.GetEmail();
        cout << "| " << setw(10) << left << user.GetPassword();
        cout << "| " << setw(12) << left << user.GetPermissions() << endl;
    }

public:
    static void ShowUsersListScreen()
    {
        vector<clsUser> vUsers = clsUser::GetUsersList();
        string title = "\t  User List Screen";
        string subTitle = "\t    (" + to_string(vUsers.size()) + ") User(s).";

        _DrawScreenHeader(title, subTitle);

        _PrintUsersInfoHeader();
        if (vUsers.empty())
        {
            cout << "\n" << setw(8) << left << "" << "No users available in the system.\n\n";
        }
        else
        {
            for (clsUser& user : vUsers)
            {
                _PrintUserRecordLine(user);
            }
        }
        cout << setw(8) << left << "" << "\n\t__________________________________________________________________________________________________________\n\n";
    }
};