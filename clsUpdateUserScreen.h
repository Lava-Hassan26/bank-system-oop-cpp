#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidation.h"

class clsUpdateUserScreen : protected clsScreen
{
private:
    static void _ReadUserInfo(clsUser& user)
    {
        user.SetFirstName(clsInputValidation::ReadString("Enter first name: "));
        user.SetLastName(clsInputValidation::ReadString("Enter last name: "));
        user.SetPhone(clsInputValidation::ReadString("Enter phone: "));
        user.SetEmail(clsInputValidation::ReadString("Enter email: "));
        user.SetPassword(clsInputValidation::ReadString("Enter password: "));
        user.SetPermissions(_ReadPermissions());
    }

    static bool _HasPermissionAccess(const string& prompt)
    {
        char answer = 'n';
        cout << "\n" << prompt << " [Y/N]? ";
        cin >> answer;

        return (tolower(static_cast<unsigned char>(answer)) == 'y');
    }

    static int _ReadPermissions()
    {
        if (_HasPermissionAccess("Do you want to give full access?"))
            return -1;

        int permissions = 0;
        cout << "\nDo you want to give access to:\n";

        if (_HasPermissionAccess("Show Clients List?"))
            permissions |= clsUser::enUserPermissions::pShowClientsList;

        if (_HasPermissionAccess("Add New Client?"))
            permissions |= clsUser::enUserPermissions::pAddClient;

        if (_HasPermissionAccess("Delete Client?"))
            permissions |= clsUser::enUserPermissions::pDeleteClient;

        if (_HasPermissionAccess("Update Client?"))
            permissions |= clsUser::enUserPermissions::pUpdateClientInfo;

        if (_HasPermissionAccess("Find Client?"))
            permissions |= clsUser::enUserPermissions::pFindClient;

        if (_HasPermissionAccess("Transactions?"))
            permissions |= clsUser::enUserPermissions::pTransactions;

        if (_HasPermissionAccess("Manage Users?"))
            permissions |= clsUser::enUserPermissions::pManageUsers;

        return permissions;
    }

    static void _PrintUserCard(clsUser& user)
    {
        cout << "\nThe Following are the User Details";
        cout << "\n***************************************";
        cout << "\nFirstName   : " << user.GetFirstName();
        cout << "\nLastName    : " << user.GetLastName();
        cout << "\nFull Name   : " << user.GetFullName();
        cout << "\nEmail       : " << user.GetEmail();
        cout << "\nPhone       : " << user.GetPhone();
        cout << "\nUser Name   : " << user.GetUserName();
        cout << "\nPassword    : " << user.GetPassword();
        cout << "\nPermissions : " << user.GetPermissions();
        cout << "\n***************************************\n\n";
    }

public:
    static void UpdateUserScreen()
    {
        _DrawScreenHeader("\t  Update User Screen");
        string username = clsInputValidation::ReadString("\nEnter username: ");
        clsUser user = clsUser::Find(username);

        while (user.IsEmpty())
        {
            cout << "\nInvalid! Username not found.\n";
            username = clsInputValidation::ReadString("\nEnter username: ");
            user = clsUser::Find(username);
        }

        _PrintUserCard(user);

        char answer = 'n';
        cout << "\nAre you sure you want to update this user? [Y/N]? ";
        cin >> answer;

        if (toupper(answer) == 'Y')
        {
            cout << "\n\nUpdate User Info:";
            cout << "\n____________________\n";
            _ReadUserInfo(user);

            clsUser::enSaveResultsMode saveResult = user.Save();

            switch (saveResult)
            {
            case  clsUser::enSaveResultsMode::svSucceeded:
            {
                cout << "\nUser updated successfully.\n";
                _PrintUserCard(user);
                break;
            }

            case clsUser::enSaveResultsMode::svFailedEmptyObject:
            {
                cout << "\nError! User not saved because it's empty.\n";
                break;
            }
            }
        }
        else
            cout << "\nUpdate cancelled.\n";
    }
};