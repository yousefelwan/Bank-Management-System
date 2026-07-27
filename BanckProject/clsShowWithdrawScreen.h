#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;
class clsShowWithdrawScreen:clsScreen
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
    static void ShowWithdrawScreen() {
        clsScreen::_DrawHeader("WithdrawScreen");
        cout << "Please Enter Account Number " << endl;
        string AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber)) {
            cout << "Client With AccountNumber[" << AccountNumber << "]  does not exist.";
            AccountNumber = clsInputValidate::ReadString();
        }
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);
        double Amount = 0;

        cout << "\nPlease enter withdraw amount? ";
        Amount = clsInputValidate::ReadDblNumber("Please Enter aNumber");
        if (Amount <= 0)
        {
            cout << "\nInvalid Amount! Transaction Cancelled.\n";
            return;
        }
        if (Amount > Client.AccountBalance)
        {
            cout << "\nCannot withdraw, Insufficient Balance!\n";
            cout << "Amount to withdraw: " << Amount << "\n";
            cout << "Your Balance is: " << Client.AccountBalance << "\n";
            return; 
        }
       

        cout << "\nAre you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {
            if (Client.Withdraw(Amount)) {
                cout << "\nAmount Withdrawn Successfully.\n";
                cout << "\nNew Balance Is: " << Client.AccountBalance;
            }
           
           


        }
        else
            cout << "\nOperation was cancelled.\n";



    }
};

