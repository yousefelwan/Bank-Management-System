#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include"clsInputValidate.h"
#include <iomanip>
using namespace std;
class clsAddNewUserScreen: protected clsScreen
{
private:
	static void _ReadUserInfo(clsUser& User) {
		cout << "\nPlease Enter FristName" << endl;
		User.FirstName = clsInputValidate::ReadString();
        cout << "Please Enter LastName \n";
        User.LastName = clsInputValidate::ReadString();
        cout << "Please Enter Email \n";
        User.Email = clsInputValidate::ReadString();
        cout << "Please Enter Phone \n";
        User.Phone = clsInputValidate::ReadString();
        cout << "Please Enter Password \n";
        User.Password = clsInputValidate::ReadString();
        cout << "Please Enter Permissions " << endl;
        User.Permissions = _ReadPermissionsToSet();


	}
    static void _PrintUser(clsUser User) {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

        
    }
    static int _ReadPermissionsToSet() {
        int Permissions=0;
        char Answer = 'n';
        cout << "Do you went to give full access? y/n \n";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {
            return -1;
        }
        cout << "Do you went to give access to :" << endl;
        cout << "Show Client List? y/n \n";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {
            Permissions += clsUser::enPermissions::pListClients;
        }
        cout << "Add New Client? y/n\n";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }
        cout << "Delete Client? y/n ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y') {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }
        cout << "\nUpdate Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << "\nFind Client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }
        cout << "\nTransaction? y/n ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }
        cout << "\nManage Users? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }
        cout << "\nLogin Register Screen y/n?";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::PLoginResiter;
        }
        cout << "\nCurrency Exchange? y/n ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::PcurrencyExchange;
        }

        return Permissions;



    }
public:
    static void _ShowAddNewUserScreen() {

        _DrawHeader("Add New User Screen ");
        cout << "Please enter User Name " << endl;
        string UserName="";
        UserName = clsInputValidate::ReadString();
        while (clsUser::IsUserExist(UserName)) {
            cout << "\nUserName Is Already Used, Choose another one: ";
            UserName = clsInputValidate::ReadString();

        }
        clsUser User = clsUser::GetAddNewUserObject(UserName);
        _ReadUserInfo(User);
        clsUser::enSaveResults Result;
        Result = User.Save();
        switch (Result)
        {
        case  clsUser::enSaveResults::svSucceeded:
        {
            cout << "\nUser Addeded Successfully :-)\n";
            _PrintUser(User);
            break;
        }
        case clsUser::enSaveResults::svFaildEmptyObject:
        {
            cout << "\nError User was not saved because it's Empty";
            break;

        }
        case clsUser::enSaveResults::svFaildUserExists:
        {
            cout << "\nError User was not saved because UserName is used!\n";
            break;

        }
        }



        
    }


};

