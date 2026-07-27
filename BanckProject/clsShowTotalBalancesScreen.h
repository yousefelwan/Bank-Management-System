#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsUtil.h"

#include <iomanip>
using namespace std;
class clsShowTotalBalancesScreen:protected clsScreen
{
private:
    static void _PrintClientRecordBalanceLine(clsBankClient Client)
    {

        cout <<setw(15)<<"" << "| " << setw(15) << left << Client.GetAccountNumber();
        cout <<   "| " << setw(40) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.AccountBalance;

    }
public:
    static void ShowTotalBalances()
    {

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        string Title = "Total Balances Screen";
        string SubTitle = "(" + to_string(vClients.size()) + ") Client(s).";
        clsScreen::_DrawHeader(Title, SubTitle);
      

        
        cout << setw(25) << left << "" << "\n\t_______________________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(15) << "" << "| " << left << setw(15) << "Account Number";
        cout <<  "| " << left << setw(40) << "Client Name";
        cout << "" << "| " << left << setw(12) << "Balance";
        cout << setw(25) << left << "" << "\n\t_______________________________________________________________";
        cout << "_________________________________________\n" << endl;

        double TotalBalances = clsBankClient::GetTotalBalances();

        if (vClients.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (clsBankClient Client : vClients)
            {
                _PrintClientRecordBalanceLine(Client);
                cout << endl;
            }

        cout << setw(25) << left << "" << "\n\t_______________________________________________________________";
        cout << "_________________________________________\n" << endl;
        cout << "\t\t\t\t\t   Total Balances = " << TotalBalances << endl;
        cout << "\t\t\t\t\t   ( " << clsUtil::NumberToText(TotalBalances) << ")";
    }
};

