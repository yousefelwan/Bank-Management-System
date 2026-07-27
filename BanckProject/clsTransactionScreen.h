#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include"clsInputValidate.h"
#include"clsShowDepositScreen.h"
#include"clsShowWithdrawScreen.h"
#include"clsShowTotalBalancesScreen.h"
#include"clsShowTransferScreen.h"
#include"clsShowTransferLog.h"
#include <iomanip>
using namespace std;
class clsTransactionScreen :protected clsScreen
{
private:

	static short _ReadTransactionOptions() {
		short op;
		cout << setw(37) << left << "" << "Choose what do you went to do ? [1 to 6]?";
		op = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter Number between 1 to 6 ?");
		return op;

	}
	enum enTransactionMenuOption { eDeposit = 1, eWithdraw, eShowTotalBalances,eTransfer,eTransferLog ,eShowMainMenue };
	static void _ShowWithdrawScreen() {

		clsShowWithdrawScreen::ShowWithdrawScreen();
	}
	static void _ShowDepositScreen() {
		clsShowDepositScreen::ShowDepositScreen();
	}
	static void _ShowTotalBalancesScreen() {
		clsShowTotalBalancesScreen::ShowTotalBalances();
	}
	static void _GoBackToTransactionMenu() {

		cout << "\n\nPress any key to go back to Transactions Menue...";
		system("pause>0");
		ShowTransactionsMenue();

	}
	static void _ShowTransferScreen() {
		clsShowTransferScreen::ShowTransferScreen();
	}
	static void _ShowTransferLog() {
		clsShowTransferLog::ShowTransferLogScreen();
	}
	static void _PerformTransactionsMenuOptions(enTransactionMenuOption Option) {

		switch (Option) {
		case eDeposit:
			system("cls");
			_ShowDepositScreen();
			_GoBackToTransactionMenu();
			break;
		case eWithdraw:
			system("cls");
			_ShowWithdrawScreen();
			_GoBackToTransactionMenu();
			break;
		case eShowTotalBalances:
			system("cls");
			_ShowTotalBalancesScreen();
			_GoBackToTransactionMenu();
			break;
		case eTransfer:
			system("cls");
			_ShowTransferScreen();
			_GoBackToTransactionMenu();
			break;
		case eTransferLog:
			system("cls");
			_ShowTransferLog();
			_GoBackToTransactionMenu();
			break;
		case eShowMainMenue: {


		}



		}

	}
public:
	static void ShowTransactionsMenue()
	{

		if (!CheckAccessRights(clsUser::enPermissions::pTranactions))
		{
			return;
		}



		system("cls");
		_DrawHeader("Transactions Screen");

		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t\t  Transactions Menu\n";
		cout << setw(37) << left << "" << "===========================================\n";
		cout << setw(37) << left << "" << "\t[1] Deposit.\n";
		cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
		cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
		cout << setw(37) << left << "" << "\t[4] Transfer.\n";
		cout << setw(37) << left << "" << "\t[5] TransferLog.\n";
		cout << setw(37) << left << "" << "\t[6] Main Menu.\n";
		cout << setw(37) << left << "" << "===========================================\n";

		_PerformTransactionsMenuOptions((enTransactionMenuOption)_ReadTransactionOptions());
	}




};

