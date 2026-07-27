#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"
#include <iomanip>
using namespace std;
class clsUpdateClientScreen:protected clsScreen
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
    static void ShowUpdateClientScreen()
    {

        if (!CheckAccessRights(clsUser::enPermissions::pUpdateClients))
        {
            return;
        }


        clsScreen::_DrawHeader("Update Client Screen");
        string AccountNumber = "";
        cout << "\nPlease enter AccountNumber \n";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "Wrong AccountNumber Please Enter Vild AccountNumber\n";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);
       
        cout << "\nAre you sure you want to update this client y/n? ";

        char Answer = 'n';
        cin >> Answer;


        if (Answer == 'y' || Answer == 'Y') {
            cout << "\n\nUpdate Client Info:";
            cout << "\n______________________________\n";


            _ReadClientInfo(Client);

            clsBankClient::enSave SaveResult;

            SaveResult = Client.Save();

            switch (SaveResult)
            {
            case  clsBankClient::enSave::svSucceded:
            {
                cout << "\nAccount Updated Successfully :-)\n";

                _PrintClient(Client);
                break;
            }
            case clsBankClient::enSave::svFailedEmptyObject:
            {
                cout << "\nError account was not saved because it's Empty";
                break;

            }

            }
        }
        else {
            cout << "\nUser Cancelled the Operation.\n";
        }
      



        
    }
};

