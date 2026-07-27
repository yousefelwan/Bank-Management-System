#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"
#include <iomanip>
using namespace std;
class clsShowDeleteClientScreen:protected clsScreen
{
private:

    static void _Print(clsBankClient Client)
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
    static void ShowDeleteClientScreen() {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient)) {
            return;
        }

        clsScreen::_DrawHeader("Delete Client Screen");
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber \n";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "Wrong AccountNumber We not found Account Please Enter another AccountNumber\n";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Clinet = clsBankClient::Find(AccountNumber);
        _Print(Clinet);
        cout << "\nDo you went to delete client y/n" << endl;
        char answer;
        cin >> answer;
        if (answer == 'Y' || answer == 'y') {
            if (Clinet.Delete()) {

                cout << "\nClient Deleted Successfully :-)\n";
                _Print(Clinet);


            }
            else {
                cout << "\nError Client Was not Deleted\n";

            }


        }
        else {
            cout << "\nUser Cancelled the Operation.\n";
        }


    }

};

