#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"
#include <iomanip>
using namespace std;
class clsAddNewClientScreen:protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient& Client) {
     
        
        cout << "Please Enter FristName\n";
        Client.FirstName = clsInputValidate::ReadString();
        cout << "Please Enter LastName \n";
        Client.LastName = clsInputValidate::ReadString();
        cout << "Please Enter Email \n";
        Client.Email = clsInputValidate::ReadString();
        cout << "Please Enter Phone \n";
        Client.Phone = clsInputValidate::ReadString();
        cout << "Please Enter PinCode \n";
        Client.PinCode = clsInputValidate::ReadString();
        cout << "Please Enter AccountBalance \n";
        Client.AccountBalance = clsInputValidate::ReadDblNumber("Please Enter AccountBalance \n");

    }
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
	static void ShowAddNewClientsScreen() {
        if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient)) {
            return;
        }

		clsScreen::_DrawHeader("Add New Client Screen");
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber \n";
        AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber)) {
            cout << "Wrong AccountNumber Existence Please Enter another AccountNumber\n";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::GetAddNewClientObject(AccountNumber);
        _ReadClientInfo(Client);
        clsBankClient::enSave Result = Client.Save();
        switch (Result)
        {
        case clsBankClient::svSucceded:
        {
            cout << "\nAccount Addended Successfully :-)\n";
            _PrintClient(Client);
            break;
        }
        case clsBankClient::enSave::svFailedEmptyObject:
        {
            cout << "\nError account was not saved because it's Empty";
            break;

        }
        case clsBankClient::enSave::svFaildAccountNumberExist:
        {
            cout << "\nError account was not saved because account number is used!\n";
            break;

        }
        }




	}


};

