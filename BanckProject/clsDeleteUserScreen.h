#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include"clsInputValidate.h"
#include <iomanip>
#include"clsUser.h"
using namespace std;



class clsDeleteUserScreen:protected clsScreen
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
    static void ShowDeleteUserScreen() {
      


        _DrawHeader("Delete User Screen ");
        cout << "Please enter User Name " << endl;
        string UserName = "";
        UserName = clsInputValidate::ReadString();
        while (!clsUser:: IsUserExist(UserName)) {
            cout << "\nUserName Is Not Found , Choose another one: ";
            UserName = clsInputValidate::ReadString();

        }
        if (UserName == "Admin" || UserName == "admin")
        {
            cout << "\n\nYou cannot Delete This User.\n";
            return; 
        }
        clsUser User = clsUser::Find(UserName);
        _PrintUser(User);
        cout << "\nAre you sure you want to delete this User y/n? ";

        char Answer = 'n';
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {

            if (User.Delete())
            {
                cout << "\nUser Deleted Successfully :-)\n";
                _PrintUser(User);
            }
            else
            {
                cout << "\nError User Was not Deleted\n";
            }
        }
        else {
            cout << "\nUser Cancelled the Operation.\n";
        }

    }
};

