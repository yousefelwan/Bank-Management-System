#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include"clsInputValidate.h"
#include <iomanip>
using namespace std;

class clsFindUserScreen:protected clsScreen
{
private:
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
public:
    static void ShowFindUserScreen() {
        clsScreen::_DrawHeader("Find User Screen");
        cout << "Please enter User Name " << endl;
        string UserName = "";
        UserName = clsInputValidate::ReadString();
        clsUser User = clsUser::Find(UserName);
        if (!User.IsEmpty()) {
            cout << "We Found User With UserName " << UserName << endl;
            _PrintUser(User);

        }
        else {
            cout << "We Not Found User With UserName " << UserName << endl;
        }

        
    }
   


};

