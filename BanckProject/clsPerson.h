#pragma once
#include<iostream>
#include"InterfaceCommunication.h"
using namespace std;

class clsPerson :public InterfaceCommunication
{
private:
	string _FirstName;
	string _LastName;
	string _Phone;
	string _Email;
public:
	clsPerson(string FirstName, string LastName, string Phone, string Email) {
		_FirstName = FirstName;
		_LastName = LastName;
		_Phone = Phone;
		_Email = Email;


	}
	void SetFirstName(string FirstName)
	{
		_FirstName = FirstName;
	}


	string GetFirstName()
	{
		return _FirstName;
	}
	__declspec(property(get = GetFirstName, put = SetFirstName)) string FirstName;
	void SetLastName(string LastName)
	{
		_LastName = LastName;
	}
	string GetLastName()
	{
		return _LastName;
	}
	__declspec(property(put = SetLastName, get = GetLastName)) string LastName;
	void SetPhone(string Phone) {
		_Phone = Phone;
	}
	string GetPhone() {
		return _Phone;
	}
	__declspec(property(put = SetPhone, get = GetPhone)) string Phone;
	void SetEmail(string Email)
	{
		_Email = Email;
	}


	string GetEmail()
	{
		return _Email;
	}
	__declspec(property(get = GetEmail, put = SetEmail)) string Email;
	string FullName() {
		return _FirstName + " " + _LastName;
	}
	void SendSms(string Title, string Body) {


	}
	void SendFax(string Title, string Body) {

	}
	 void SendEmail(string Title, string Body) {

	}
	void Print()
	{
		cout << "\nInfo:";
		cout << "\n___________________";
		cout << "\nFirstName: " << _FirstName;
		cout << "\nLastName : " << _LastName;
		cout << "\nFull Name: " << FullName();
		cout << "\nEmail    : " << _Email;
		cout << "\nPhone    : " << _Phone;
		cout << "\n___________________\n";

	}


};

