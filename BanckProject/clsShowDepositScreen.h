#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;
class clsShowDepositScreen:protected clsScreen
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
    static void ShowDepositScreen() {
        clsScreen::_DrawHeader("DepositScreen");
        cout << "Please Enter Account Number " << endl;
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "Client With AccountNumber[" << AccountNumber << "]  does not exist.";
             AccountNumber = clsInputValidate::ReadString(); 
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);
        double Amount = 0;
       
        cout << "\nPlease enter deposit amount? ";
        Amount = clsInputValidate::ReadDblNumber("Please Enter aNumber not string");
        if (Amount <= 0)
        {
            cout << "\nInvalid Amount! Deposit amount must be greater than 0.\n";
            return;
        }
       
        cout << "\nAre you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {

            if (Client.Deposit(Amount)) {
                cout << "\nAmount Deposited Successfully.\n";
                cout << "\nNew Balance Is: " << Client.AccountBalance;
            }
           
            


        }
        else
            cout << "\nOperation was cancelled.\n";



    }
   
};

