#pragma once
#include<iostream>
#include"clsInputValidate.h"
#include"clsMainScreen.h"
#include"clsUser.h"
#include"clsScreen.h"
#include<string>
#include"Global.h"
using namespace std;
class clsLoginScreen:protected clsScreen
{
private:
	static bool _Login() {

		bool LoginFailed = false;
		short FaildLoginCount = 0;

		string UserName, PassWord;
		do {
			if (LoginFailed) {
				FaildLoginCount++;
				cout << "\nInvalid UserName/PassWord \n";
				cout << "you have " <<(3-FaildLoginCount )<<" Trial(s) to login " << endl<<endl;

			}
			if (FaildLoginCount == 3) {
				cout << "you are locked after 3 fails trials ";
				return false;
			}
			cout << "Please Enter UserName\n";
			cin >> UserName;
			cout << "Please Enter PassWord\n";
			cin >> PassWord;
			CurrentUser = clsUser::Find(UserName, PassWord);
			LoginFailed = CurrentUser.IsEmpty();
			

		} while (LoginFailed);
		
		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenu();
		return true;
	}

public:
	
	static bool ShowLoginScreen() {
		system("cls");
		_DrawHeader(" Login Screen ");
		return _Login();
	}
};


