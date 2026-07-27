#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"

using namespace std;
class clsShowTransferScreen:protected clsScreen
{
	static string _ReadAccountNumber() {
		string AccountNumber = "";
		AccountNumber = clsInputValidate::ReadString();
		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Account Number Not Found Please Enter another one " << endl;
			AccountNumber = clsInputValidate::ReadString();
		}

		return AccountNumber;

	}
	static double _ReadAmount(clsBankClient& Source) {
		double Amount = 0;
		Amount = clsInputValidate::ReadDblNumber("Please enter Number not string ");

		while (Amount > Source.AccountBalance || Amount <= 0) {
			if (Amount <= 0)
			{
				cout << "\nInvalid Amount! Transfer amount must be greater than 0 Please enter another one.\n";
			
			}
			else {
				
				
				cout << "\nAmount Exceeds the available Balance, Enter another Amount ? ";

			
			
			}

			Amount = clsInputValidate::ReadDblNumber("Please enter Number not string ");

		}
		return Amount;
	}
	static void _PrintClient(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________\n";
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.GetAccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}
public:

	static void ShowTransferScreen() {
		_DrawHeader("Transfer Screen ");
		cout << "Please Enter Account Number to Transfer From " << endl;
		clsBankClient Source = clsBankClient::Find(_ReadAccountNumber());
		_PrintClient(Source);
		cout << "Please Enter Account Number to Transfer to " << endl;
		clsBankClient Destination= clsBankClient::Find(_ReadAccountNumber());
		_PrintClient(Destination);
		cout << "Please enter transfer amount " << endl;
		double Amount = _ReadAmount(Source);
		cout << "\nAre you sure you want to perform this operation? y/n? ";
		char Answer = 'n';
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y') {
			if (Source.Transfer(Amount, Destination)) {
				cout << "\nTransfer done successfully\n";
				

			}
			else {
				cout << "\nTransfer Failed \n";

			}
		}
		else {
			cout << "User cancalled opertion " << endl;
		}
		_PrintClient(Source);
		_PrintClient(Destination);


	}

};

