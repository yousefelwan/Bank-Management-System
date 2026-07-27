#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <fstream>
using namespace std;

class clsBankClient :public clsPerson
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float  _AccountBalance;
	bool _MarkForDelete = false;
	static clsBankClient _ConvertLinetoClientObject(string line, string Seperator = "#//#") {
		vector<string> v = clsString::SplitString(line, Seperator);
		return clsBankClient(clsBankClient::UpdateMode, v[0], v[1], v[2], v[3], v[4], v[5], stod(v[6]));
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}
	static string _ConvertClientObjectToLine(clsBankClient Client, string Seperator = "#//#") {
		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.GetAccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;



	}
	static void _SaveClientDateToFile(vector<clsBankClient>vs) {
		fstream File;
		File.open("Clients.txt", ios::out);
		if (File.is_open()) {
			string line;
			for (clsBankClient& s : vs) {
				if (s.MarkedForDeleted() == false) {
					line = _ConvertClientObjectToLine(s);
					File << line << endl;
				}



			}
			File.close();

		}


	}
	static vector<clsBankClient> _LoadClientsDateFromFile() {
		vector<clsBankClient> Vs;
		fstream File;
		File.open("Clients.txt", ios::in);
		if (File.is_open()) {
			string line;

			while (getline(File, line)) {
				clsBankClient Client = _ConvertLinetoClientObject(line);
				Vs.push_back(Client);

			}
			File.close();
		}

		return Vs;

	}
	void _Update() {
		vector<clsBankClient> Vs;
		Vs = _LoadClientsDateFromFile();
		for (clsBankClient& C : Vs) {
			if (C.GetAccountNumber() == GetAccountNumber()) {
				C = *this;
				break;
			}


		}

		_SaveClientDateToFile(Vs);



	}
	void TransferLog(double Amount, clsBankClient Destination) {
		string Line = _PrepareLogInRecord(Amount, Destination);
		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << Line << endl;

			MyFile.close();
		}
	}
	static void _AddDateLineToFile(string Line) {
		fstream file;
		file.open("Clients.txt", ios::app);
		if (file.is_open()) {
			file << Line << endl;
			file.close();


		}



	}
	void _AddNew() {
		_AddDateLineToFile(_ConvertClientObjectToLine(*this));
	}
	string _PrepareLogInRecord(double Amount,clsBankClient Destination,string Seperator = "#//#")
	{
		string LoginRecord = "";
		LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
		LoginRecord += GetAccountNumber() + Seperator;
		LoginRecord += Destination.GetAccountNumber() + Seperator;
		LoginRecord += to_string(Amount) + Seperator;
		LoginRecord += to_string(AccountBalance) + Seperator;
		LoginRecord += to_string(Destination.AccountBalance) + Seperator;
		LoginRecord += CurrentUser.UserName ;

		
		return LoginRecord;
	}
	struct stTransferregisterRecord;
	static stTransferregisterRecord _ConvertTransferRegisterLineToRecord(string Line, string Seperator = "#//#") {
		vector<string>Vs=clsString::SplitString(Line, Seperator);
		stTransferregisterRecord Record;
		Record.DateTime = Vs[0];
		Record.SAccountNumber = Vs[1];
		Record.DAccountNumber = Vs[2];
		Record.Amount = stod(Vs[3]);
		Record.Sbalance= stod(Vs[4]);
		Record.Dbalance= stod(Vs[5]);
		Record.UserName = Vs[6];


		return Record;

	}

public:
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string Pincode, float AccountBalance)
		:clsPerson(FirstName, LastName, Phone, Email) {
		_Mode = Mode;
		_AccountBalance = AccountBalance;
		_PinCode = Pincode;
		_AccountNumber = AccountNumber;
	}
	struct stTransferregisterRecord
	{
		string DateTime;
		string SAccountNumber;
		string DAccountNumber;
		double Sbalance;
		double Dbalance;
		double Amount;
		string UserName;

	};





	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	string GetAccountNumber() {
		return _AccountNumber;
	}


	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}


	string GetPinCode() {
		return _PinCode;
	}
	bool MarkedForDeleted()
	{
		return _MarkForDelete;
	}



	__declspec(property(put = SetPinCode, get = GetPinCode))string PinCode;

	void SetAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}


	float GetAccountBalance() {
		return _AccountBalance;
	}
	__declspec(property(put = SetAccountBalance, get = GetAccountBalance)) float AccountBalance;

	static clsBankClient Find(string AccountNumber) {
		fstream file;
		vector<clsBankClient> Clients;
		file.open("Clients.txt", ios::in);
		if (file.is_open()) {
			string line;
			while (getline(file, line)) {
				clsBankClient Client = _ConvertLinetoClientObject(line);
				if (Client.GetAccountNumber() == AccountNumber) {
					file.close();
					return Client;
				}



				Clients.push_back(Client);
			}


			file.close();

		}
		return _GetEmptyClientObject();


	}
	static clsBankClient Find(string AccountNumber, string PinCode) {
		vector<clsBankClient> Clients;
		fstream File;
		File.open("Clients.txt", ios::in);
		if (File.is_open()) {
			string line;
			while (getline(File, line)) {
				clsBankClient Client = _ConvertLinetoClientObject(line);
				if (Client.GetAccountNumber() == AccountNumber && Client.PinCode == PinCode) {
					File.close();
					return Client;
				}
				Clients.push_back(Client);

			}
			File.close();

			

		}
		return _GetEmptyClientObject();
	}
	static bool IsClientExist(string AccountNumber) {

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());

	}
	enum enSave { svFailedEmptyObject = 0, svSucceded = 1, svFaildAccountNumberExist };
	enSave Save() {
		switch (_Mode) {

		case EmptyMode:
			return svFailedEmptyObject;
		case UpdateMode:
			_Update();
			return svSucceded;


		case AddNewMode:
			if (clsBankClient::IsClientExist(_AccountNumber)) {
				return svFaildAccountNumberExist;
			}
			else {
				_AddNew();
				_Mode = UpdateMode;
				return svSucceded;
			}

		}




	}
	static clsBankClient GetAddNewClientObject(string AccountNumber) {
		return clsBankClient(AddNewMode, "", "", "", "", AccountNumber, "", 0);
	}
	bool Delete() {
		vector <clsBankClient>Vs = _LoadClientsDateFromFile();
		for (clsBankClient& C : Vs) {
			if (C.GetAccountNumber() == _AccountNumber) {
				C._MarkForDelete = true;
				break;
			}
		}
		_SaveClientDateToFile(Vs);
		*this = _GetEmptyClientObject();
		return true;

	}
	static vector<clsBankClient>GetClientsList() {
		return _LoadClientsDateFromFile();
	}
	static float GetTotalBalances()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientsList();

		double TotalBalances = 0;

		for (clsBankClient Client : vClients)
		{

			TotalBalances += Client.AccountBalance;
		}

		return TotalBalances;

	}
	bool Deposit(double Amount) {
		if (Amount <= 0)
			return false;
		_AccountBalance += Amount;
		Save();
		return true;
	}
	bool Withdraw(double Amount) {
		if (Amount <= 0||Amount>_AccountBalance)
			return false;
		_AccountBalance -= Amount;
		Save();
		return true;
	}
	bool Transfer(double Amount, clsBankClient& Destination) {
		if (Amount > AccountBalance) {
			return false;
		}

		Withdraw(Amount);
		Destination.Deposit(Amount);
		TransferLog(Amount, Destination);
		
		return true;


	}
	static vector<stTransferregisterRecord>GetTransferRegisterList() {
		vector<stTransferregisterRecord>Vs;
		fstream File;
		File.open("TransferLog.txt", ios::in);
		if (File.is_open()) {
			string Line;
			stTransferregisterRecord Record;
			while (getline(File, Line)) {
				Record = _ConvertTransferRegisterLineToRecord(Line);
				Vs.push_back(Record);

			}
			File.close();
		}

		return Vs;
		

	}

	

};

