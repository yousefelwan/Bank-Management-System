#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"
#include <iomanip>
using namespace std;
class clsFindScreen:protected clsScreen
{
private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card:";
        cout << "\n_________________________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc. Number : " << Client.GetAccountNumber();
        cout << "\nPassword    : " << Client.PinCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n_________________________________";

    }

public:
	static void ShowFindClientScreen() {
        if (!CheckAccessRights(clsUser::enPermissions::pFindClient)) {
            return;
        }

		clsScreen::_DrawHeader("Find Client Screen");
        cout << "\nPlease Enter Account Number: ";
		string AccountNumber = clsInputValidate::ReadString();
        clsBankClient Client = clsBankClient::Find(AccountNumber);
		if (!Client.IsEmpty()){
			cout << "We Found Client With AccountNumber  " << AccountNumber << endl;
            _PrintClient(Client);

		}
        else {
            cout<<"We Not Found Client With AccountNumber  " << AccountNumber << endl;
        }


	}
};

