#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsString.h"
#include <iomanip>
using namespace std;
class clsShowTransferLog:protected clsScreen
{
private:

	static void _PrintTransferLogRecord(clsBankClient::stTransferregisterRecord Record) {
		cout << setw(8) << "" << "| " <<   setw(23) << Record.DateTime;
		cout <<  "| " << setw(8) << Record.SAccountNumber;
		cout <<  "| " << setw(8) << Record.DAccountNumber;
		cout <<"| " << setw(8) << Record.Amount;
		cout <<"| " << setw(10) << Record.Sbalance;
		cout << "| " << setw(10) << Record.Dbalance;
		cout << "| " << setw(8) << Record.UserName;
	
		
		




	}
public:
	static void ShowTransferLogScreen() {
		vector<clsBankClient::stTransferregisterRecord> Vs = clsBankClient::GetTransferRegisterList();
		string Title = "Transfer Log List Screen ";
		string SubTitle = "(" + to_string(Vs.size()) + ") Record(s).";

		_DrawHeader(Title,SubTitle);
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
		cout << "| " << left << setw(8) << "s.Acct";
		cout << "| " << left << setw(8) << "d.Acct";
		cout << "| " << left << setw(8) << "Amount";
		cout << "| " << left << setw(10) << "s.Balance";
		cout << "| " << left << setw(10) << "d.Balance";
		cout << "| " << left << setw(8) << "User";

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		if (Vs.size() == 0)
			cout << "\t\t\t\tNo Transfers Available In the System!";
		else
			for (clsBankClient::stTransferregisterRecord R : Vs) {
				_PrintTransferLogRecord(R);
				cout << endl;
			}
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;



	}



};

