#pragma once
#include <iostream>
#include "clsScreen.h"
#include"clsMainScreen.h"
#include"clsShowCurrenciesListScreen.h"
#include"clsFindCurrencyScreen.h"
#include"clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"
#include <iomanip>

class clsCurrencyExchangeMainScreen:clsScreen
{
	static short _ReadCurrencyExChangeOptions() {
		short op;
		cout << setw(37) << left << "" << "Choose what do you went to do ? [1 to 5]?";
		op = clsInputValidate::ReadIntNumberBetween(1, 5, "Enter Number between 1 to 5?");
		return op;

	}
	enum enCurrenciesMainMenueOptions{eListCurrencies=1,eFindCurrency,eUpdateCurrencyRate,eCalculator,eMainMenu};
	static void _ShowCurrenciesListScreen() {
        clsShowCurrenciesListScreen::ShowCurrenciesListScreen();

	}
	static void _ShowFindCurrencyScreen() {
        clsFindCurrencyScreen::ShowCurrencyListScreen();

	}
	static void _ShowUpdateCurrencyRateScreen() {
        clsUpdateCurrencyRateScreen::ShowUpdateCurrencyRateScreen();

	}
	static void _ShowCurrencyCalculatorScreen() {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();

	}

	static void _GoBackToCurrenciesMenue()
	{
		cout << "\n\nPress any key to go back to Currencies Menue...";
		system("pause>0");
		ShowCurrenciesMenue();
	}

	static void _PerformCurrencyExchangeOption(enCurrenciesMainMenueOptions  CurrenciesMainMenueOptions) {
        switch (CurrenciesMainMenueOptions)
        {
        case enCurrenciesMainMenueOptions::eListCurrencies:
        {
            system("cls");
            _ShowCurrenciesListScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eFindCurrency:
        {
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eUpdateCurrencyRate:
        {
            system("cls");
            _ShowUpdateCurrencyRateScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eCalculator:
        {
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrenciesMenue();
            break;
        }

        case enCurrenciesMainMenueOptions::eMainMenu:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }

    }

public:

    static void ShowCurrenciesMenue() {
        if (!CheckAccessRights(clsUser::enPermissions::PcurrencyExchange))
        {
            return;
        }
        system("cls");
        _DrawHeader("Currency Exchange Main Screen ");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t  Currency Exchange Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

       _PerformCurrencyExchangeOption((enCurrenciesMainMenueOptions)_ReadCurrencyExChangeOptions());


    }

	

};

