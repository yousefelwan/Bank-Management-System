#pragma once
#include <iostream>
#include "clsScreen.h"
#include"clsCurrency.h"
#include <iomanip>

class clsShowCurrenciesListScreen:protected clsScreen
{
private:
	static void _PrintOneCurrency(clsCurrency Currency) {
		cout << setw(8) << left << "" << "| " << setw(30) << left << Currency.Country();
		cout << "| " << setw(8) << left << Currency.CurrencyCode();
		cout << "| " << setw(40) << left << Currency.CurrencyName();
		cout << "| " << setw(12) << left << Currency.GetRate() << "\n";

	}

public:
	static void ShowCurrenciesListScreen() {
		vector <clsCurrency>VsCurren=clsCurrency::GetCurrenciesList();

		string Title = "Currencies List Screen ";
		string SubTitle = "(" + to_string(VsCurren.size()) + ") Currency(s).";

		_DrawHeader(Title, SubTitle);


		cout << setw(8) << left << "" << "\n\t______________________________________________________________________________________________________\n";
		cout << setw(8) << left << "" << "\n";
		cout << setw(8) << left << "" << "| " << setw(30) << left << "Country";
		cout << "| " << setw(8) << left << "Code";
		cout << "| " << setw(40) << left << "Name";
		cout << "| " << setw(12) << left << "Rate" << "\n";
		cout << setw(8) << left << "" << "\n\t______________________________________________________________________________________________________\n\n";
		
		
		if(VsCurren.empty())
			cout << "\t\t\t\tNo Currencies Available In the System!";
		else {
			for (clsCurrency C : VsCurren) {
				_PrintOneCurrency(C);
				cout << endl;
			}




		}
		cout << setw(8) << left << "" << "\n\t_____________________________________________________________________________________________________\n";

		
	}



};

