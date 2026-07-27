#pragma once
#include"clsScreen.h"
#include"clsCurrency.h"
class clsUpdateCurrencyRateScreen: protected clsScreen
{
private:
	static void _PrintCurrency(clsCurrency Currency) {
		cout << "\nCurrency Card:\n";
		cout << "_____________________________\n";
		cout << setw(15) << left << "Country : " << Currency.Country() << endl;
		cout << setw(15) << left << "Code    : " << Currency.CurrencyCode() << endl;
		cout << setw(15) << left << "Name    : " << Currency.CurrencyName() << endl;
		cout << setw(15) << left << "Rate(1$) : " << Currency.GetRate() << endl;
		cout << "_____________________________\n";
	}
	static double _GetRate() {
		cout << "Enter New Rate \n";
		double Rate;
		Rate = clsInputValidate::ReadDblNumber("Please enter number not string ");
		return Rate;
	}


public:
	static void ShowUpdateCurrencyRateScreen() {
		_DrawHeader("Update Currency Screen ");
		cout << "Please Enter Currency Code " << endl;
		string Code = clsInputValidate::ReadString();
		
		while (!clsCurrency::IsCurrencyExist(Code))
		{
			cout << "\nCurrency is not found, choose another one: ";
			Code = clsInputValidate::ReadString();
		}
		clsCurrency Currency = clsCurrency::FindByCode(Code);
		_PrintCurrency(Currency);

		char Answer;
		cout << "\nAre you sure you want to update this currency rate? y/n? ";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y') {
			cout << "Update Currency Rate \n";
			cout << "_____________________________\n";

			Currency.UpdateRate(_GetRate());
			cout << "\nCurrency Rate Updated Successfully :-)\n";
			_PrintCurrency(Currency);

		}
		else {
			cout << "\nUpdate operation was cancelled :-(\n";
		}


	}
};

