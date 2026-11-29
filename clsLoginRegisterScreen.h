#pragma once
#include <iostream>
#include <iomanip>
#include "clsUser.h"
#include "clsScreen.h"

class clsLoginRegisterScreen : protected clsScreen
{
private:
    static void _PrintRegistersInfoHeader()
    {
        cout << setw(8) << left << "" << "\n\t___________________________________________________________________________________________\n\n";
        cout << setw(8) << left << "" << "| " << left << setw(30) << "DateTime";
        cout << "| " << left << setw(20) << "User Name";
        cout << "| " << left << setw(10) << "Password";
        cout << "| " << left << setw(12) << "Permissions";
        cout << setw(8) << left << "" << "\n\t___________________________________________________________________________________________\n";
    }

    static void _PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord& record)
    {
        cout << setw(8) << left << "" << "| " << setw(30) << left << record.dateTime;
        cout << "| " << setw(20) << left << record.username;
        cout << "| " << setw(10) << left << record.password;
        cout << "| " << setw(12) << left << record.permissions << endl;
    }

public:
    static void ShowLoginRegistersListScreen()
    {
        if (!CheckAccessRights(clsUser::enUserPermissions::pShowLoginRegister))
            return;

        vector <clsUser::stLoginRegisterRecord> vLoginRegisterRecord = clsUser::GetLoginRegisterRecord();

        string title = "\tLogin Register List Screen";
        string subTitle = "\t    (" + to_string(vLoginRegisterRecord.size()) + ") Register(s)";

        _DrawScreenHeader(title, subTitle);

        _PrintRegistersInfoHeader();

        if (vLoginRegisterRecord.empty())
        {
            cout << "\n" << setw(8) << left << "" << "No login registers available in the system.\n\n";
        }
        else
        {
            for (clsUser::stLoginRegisterRecord& record : vLoginRegisterRecord)
            {
                _PrintLoginRegisterRecordLine(record);
            }
        }
        cout << setw(8) << left << "" << "\n\t___________________________________________________________________________________________\n\n";
    }
};