#pragma once
#include <iostream>
#include "clsScreen.h"
#include"clsInputValidate.h"
#include"clsListUserScreen.h"
#include"clsAddNewUserScreen.h"
#include"clsDeleteUserScreen.h"
#include"clsUpdateUserScreen.h"
#include"clsFindUserScreen.h"
#include <iomanip>
using namespace std;
class clsManageUsersScreen:protected clsScreen
{
private:
	static short _ReadManageUsersOptions() {
		short op;
		cout << setw(37) << left << "" << "Choose what do you went to do ? [1 to 6]?";
		op = clsInputValidate::ReadIntNumberBetween(1, 6, "Enter Number between 1 to 6 ?");
		return op;

	}
	enum enManageUserOptions{eListUsers=1,eAddNewUser,eDeleteUser,eUpdateUser,eFindUser,eMainMenu};
	static void _ShowListUserScreen() {

		clsListUserScreen::ShowUsersList();
	}
	static void _GoBackManageUsersMenu() {
		cout << "\n\nPress any key to go back to Manage User Menu..." << endl;
		system("pause>0");
		ShowManageUsersMenu();
	}
	static void _ShowAddNewUserScreen() {
		clsAddNewUserScreen::_ShowAddNewUserScreen();

	}
	static void _ShowDeleteUserScreen() {
		clsDeleteUserScreen::ShowDeleteUserScreen();


	}
	static void _ShowUpdateUserScreen()
	{
		clsUpdateUserScreen::ShowUpdateUserScreen();

	}

	static void _ShowFindUserScreen()
	{
		clsFindUserScreen::ShowFindUserScreen();
	}
	static void _PerformManageUsersMenuOptions(enManageUserOptions Op) {
		switch (Op) {
		case eListUsers:
			system("cls");
			_ShowListUserScreen();
			_GoBackManageUsersMenu();
			break;
		case eAddNewUser:
			system("cls");
			_ShowAddNewUserScreen();
			_GoBackManageUsersMenu();
			break;
		case eDeleteUser:
		
			system("cls");
			_ShowDeleteUserScreen();
			_GoBackManageUsersMenu();
			break;
		

		case eUpdateUser:
		
			system("cls");
			_ShowUpdateUserScreen();
			_GoBackManageUsersMenu();
			break;
		

		case eFindUser:
		
			system("cls");

			_ShowFindUserScreen();
			_GoBackManageUsersMenu();
			break;
		
		case eMainMenu:
		{

			//handle in main menu class


		}
		}


	}
public:

	static void ShowManageUsersMenu() {
		if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
		{
			return;
		}

		system("cls");
		clsScreen::_DrawHeader("Manage Users Screen ");
		cout << setw(37) << "" << " ===========================================\n";
		cout << setw(37) << "" << "\t\tManage Users Menu\n ";
		cout << setw(37) << "" << "===========================================\n";
		cout << setw(37) << "" << "\t[1] Users List.\n";
		cout << setw(37) << "" << "\t[2] Add New User.\n";
		cout << setw(37) << "" << "\t[3] Delete User.\n";
		cout << setw(37) << "" << "\t[4] Update User.\n";
		cout << setw(37) << "" << "\t[5] Find User.\n";
		cout << setw(37) << "" << "\t[6] Main Menu.\n";
		cout << setw(37) << "" << " ===========================================\n";
		_PerformManageUsersMenuOptions((enManageUserOptions)_ReadManageUsersOptions());
		



	}

};

