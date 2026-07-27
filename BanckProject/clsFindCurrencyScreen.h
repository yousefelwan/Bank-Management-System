#pragma once
#pragma once
#include <iostream>
#include "clsScreen.h"
#include"clsCurrency.h"
#include <iomanip>
class clsFindCurrencyScreen:protected clsScreen
{
    static void _PrintCurrency(clsCurrency Currency) {
        cout << "\nCurrency Card:\n";
        cout << "_____________________________\n";
        cout << setw(15) << left << "Country : " << Currency.Country() << endl;
        cout << setw(15) << left << "Code    : " << Currency.CurrencyCode() << endl;
        cout << setw(15) << left << "Name    : " << Currency.CurrencyName() << endl;
        cout << setw(15) << left << "Rate(1$) : " << Currency.GetRate() << endl;
        cout << "_____________________________\n";
    }
public:
    static void ShowCurrencyListScreen() {
        _DrawHeader("Find Currency Screen ");
        clsCurrency Currency = clsCurrency::FindCurrencyByOption(static_cast<clsCurrency::enCurrencyFindOption>(clsCurrency::_ReadFindExChangeOptions()));
        if (!Currency.IsEmpty()) {
            cout << "\nCurrency Found :-)\n";
            _PrintCurrency(Currency);
        }
        else {
            cout << "\nCurrency Was not Found :-(\n";
        }



    }

};

