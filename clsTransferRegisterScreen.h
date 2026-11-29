#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include "clsString.h"
#include "clsBankClient.h"
#include "clsScreen.h"

class clsTransferRegisterScreen : protected clsScreen
{
private:
    static void _PrintRegistersInfoHeader()
    {
        cout << setw(8) << left << "" << "\n\t__________________________________________________________________________________________________________________________________\n\n";
        cout << setw(8) << left << "" << "| " << left << setw(22) << "DateTime";
        cout << "| " << left << setw(15) << "Source Account";
        cout << "| " << left << setw(20) << "Destination Account";
        cout << "| " << left << setw(10) << "Amount";
        cout << "| " << left << setw(15) << "Source Balance";
        cout << "| " << left << setw(20) << "Destination Balance";
        cout << "| " << left << setw(10) << "Username";
        cout << setw(8) << left << "" << "\n\t__________________________________________________________________________________________________________________________________\n";
    }

    static void _PrintTransferRegisterRecordLine(clsBankClient::stTransferRegister& record)
    {
        cout << setw(8) << left << "" << "| " << setw(22) << left << record.dateTime;
        cout << "| " << setw(15) << left << record.sourceAccountNo;
        cout << "| " << setw(20) << left << record.destinationAccountNo;
        cout << "| " << setw(10) << left << record.amount;
        cout << "| " << setw(15) << left << record.sourceBalance;
        cout << "| " << setw(20) << left << record.destinationBalance;
        cout << "| " << setw(10) << left << record.username << endl;
    }

public:
	static void TransferRegisterScreen()
	{
        vector <clsBankClient::stTransferRegister> vTransferRegisterRecord = clsBankClient::GetTransferRegisterRecord();

        string title = "\tTransfer Register List Screen";
        string subTitle = "\t    (" + to_string(vTransferRegisterRecord.size()) + ") Register(s)";

        _DrawScreenHeader(title, subTitle);

        _PrintRegistersInfoHeader();

        if (vTransferRegisterRecord.empty())
        {
            cout << "\n" << setw(8) << left << "" << "No transfer registers available in the system.\n\n";
        }
        else
        {
            for (clsBankClient::stTransferRegister& record : vTransferRegisterRecord)
                _PrintTransferRegisterRecordLine(record);
        }

        cout << setw(8) << left << "" << "__________________________________________________________________________________________________________________________________\n\n";
	}
};