#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include"clsClientListScreen.h"
#include"clsAddNewClientScreen.h"
#include"clsShowDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include"clsFindScreen.h"
#include"clsTransactionScreen.h"
#include"clsManageUsersScreen.h"
#include"clsLoginRegisterScreen.h"
#include"clsCurrencyExchangeMainScreen.h"
#include "clsUser.h"
#include"Global.h"


using namespace std;


class clsMainScreen:protected clsScreen
{
private:
    enum enMainMenueOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7,eLoginRegister=8 ,eCurrencyExchange=9,eExit = 10
    };
    static  short ReadMainMenuOptions() {
        short op;
        cout << setw(37) << left << "" << "Choose what do you went to do ? [1 to 10]?";
       op= clsInputValidate::ReadIntNumberBetween(1, 10, "Enter Number between 1 to 10 ?");
       return op;
   }
    static void  _GoBackToMainMenue() {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        ShowMainMenu();


    }
    static void  _ShowAllClientList() {
        clsClientListScreen::ShowClientsList();

    }
    static void _ShowAddNewClientsScreen()
    {
        clsAddNewClientScreen::ShowAddNewClientsScreen();

    }
    static void  _ShowDeleteClientScreen() {
      

        clsShowDeleteClientScreen::ShowDeleteClientScreen();

    }
    static void _ShowUpdateClientScreen()
    {
        clsUpdateClientScreen::ShowUpdateClientScreen();

    }

    static void _ShowFindClientScreen()
    {
        clsFindScreen::ShowFindClientScreen();
    }

    static void _ShowTransactionsMenu()
    {
        clsTransactionScreen::ShowTransactionsMenue();

    }

    static void _ShowManageUsersMenu()
    {
        clsManageUsersScreen::ShowManageUsersMenu();

    }
    static void _ShowLoginRegisterScreen() {
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }

    static void _ShowCurrencyExchangeMenuScreen() {
        clsCurrencyExchangeMainScreen::ShowCurrenciesMenue();
    }
    static void _Logout()
    {
        CurrentUser = clsUser::Find("", "");

    }
    
    static void _PerformMainMenuOption(enMainMenueOptions What) {
        switch (What) {
        case eListClients:
            system("cls");
            _ShowAllClientList();
            _GoBackToMainMenue();
            break;
        case eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;

        case eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;
        case eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;

        case eFindClient:
            system("cls");
           _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;
        case eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenu();
            _GoBackToMainMenue();
            break;

        case eManageUsers:
            system("cls");
            _ShowManageUsersMenu();
            _GoBackToMainMenue();
            break;
        case eLoginRegister:
            system("cls");
            _ShowLoginRegisterScreen();
            _GoBackToMainMenue();
            break;
        case eCurrencyExchange:
            system("cls");
            _ShowCurrencyExchangeMenuScreen();
            _GoBackToMainMenue();
            break;
        case eExit:
            system("cls");
            _Logout();
          

            break;



        }





    }



public:
    static void ShowMainMenu() {
        system("cls");
        clsScreen::_DrawHeader("Main Menu Screen");
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";

        cout << setw(37) << left  <<"" << "\t [1] Show Clients List.\n";
        cout << setw(37) << "" << "\t [2] Add New Client.\n";
        cout << setw(37) << "" << "\t [3] Delete Client.\n ";
        cout << setw(37) << "" << "\t [4] Update Client.\n ";
        cout << setw(37) << "" << "\t [5] Find Client.\n ";
        cout << setw(37) << "" << "\t [6] Transactions.\n ";
        cout << setw(37) << "" << "\t [7] Manage Users.\n ";
        cout << setw(37) << "" << "\t [8] Login Register.\n ";
        cout << setw(37) << "" << "\t [9] CurrencyExchange.\n ";
        cout << setw(37) << "" << "\t [10] Logout.\n ";
        cout << setw(37) << left << "" << "===========================================\n";


        _PerformMainMenuOption((enMainMenueOptions)ReadMainMenuOptions());
        



    }

};

