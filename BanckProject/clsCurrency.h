#pragma once
#include <iostream>
#include <string>
#include "clsString.h"
#include <vector>
#include <fstream>


class clsCurrency
{
private:
	enum enMode{EmptyMode=0,UpdateMode=1};
	enMode _Mode;
	string _Country;
	string _CurrencyName;
	string _CurrencyCode;
	double _Rate;
	static clsCurrency _ConvertLinetoCurrencyObject(string Line, string Seperator = "#//#")
	{
		vector<string> vCurrencyData;
		vCurrencyData = clsString::SplitString(Line, Seperator);

		return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],
			stod(vCurrencyData[3]));

	}

	static string _ConverCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{

		string stCurrencyRecord = "";
		stCurrencyRecord += Currency.Country() + Seperator;
		stCurrencyRecord += Currency.CurrencyCode() + Seperator;
		stCurrencyRecord += Currency.CurrencyName() + Seperator;
		stCurrencyRecord += to_string(Currency.GetRate());

		return stCurrencyRecord;

	}
	static  vector <clsCurrency> _LoadCurrencysDataFromFile()
	{

		vector <clsCurrency> vCurrencys;

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::in);

		if (MyFile.is_open())
		{

			string Line;

			while (getline(MyFile, Line))
			{

				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);

				vCurrencys.push_back(Currency);
			}

			MyFile.close();

		}

		return vCurrencys;

	}
	static void _SaveCurrencyDataToFile(vector <clsCurrency> vCurrencys)
	{

		fstream MyFile;
		MyFile.open("Currencies.txt", ios::out);

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsCurrency C : vCurrencys)
			{
				DataLine = _ConverCurrencyObjectToLine(C);
				MyFile << DataLine << endl;



			}

			MyFile.close();

		}

	}
	void _Update()
	{
		vector <clsCurrency> _vCurrencys;
		_vCurrencys = _LoadCurrencysDataFromFile();

		for (clsCurrency& C : _vCurrencys)
		{
			if (C.CurrencyCode() == CurrencyCode())
			{
				C = *this;
				break;
			}

		}

		_SaveCurrencyDataToFile(_vCurrencys);

	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(enMode::EmptyMode, "", "", "", 0);
	}


	static clsCurrency _FindByCode() {
		cout << "Please Enter Currency Code " << endl;
		string Code = clsInputValidate::ReadString();
		return FindByCode(Code);

	}
	static clsCurrency _FindByCountry() {
		cout << "Please Enter Currency Country " << endl;
		string Country = clsInputValidate::ReadString();
		return FindByCountry(Country);

	}

public:
	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName,  double Rate) {
		_Mode = Mode;
		_Country = Country;
		_CurrencyName = CurrencyName;
		_CurrencyCode = CurrencyCode;
		_Rate = Rate;
	}
	string Country() {
		return _Country;
	}
	string CurrencyName(){
	return _CurrencyName;
	
	}
	string CurrencyCode() {
		return _CurrencyCode;
	}
	double GetRate() {
		return _Rate;
	}
	void UpdateRate(double Rate) {
		_Rate = Rate;
		_Update();
	}
	__declspec(property(put = UpdateRate, get = GetRate)) double Rate;
	bool IsEmpty() {
		return _Mode == enMode::EmptyMode;
	}
	static clsCurrency FindByCountry(string Country) {
		Country = clsString::UpperAllString(Country);
		fstream File;
		File.open("Currencies.txt", ios::in);
		if (File.is_open()) {
			string Line;
			while (getline(File, Line)) {
				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
				if (clsString::UpperAllString(Currency.Country())== Country) {
					File.close();
					return Currency;

				}


			}
			File.close();


		}

		return _GetEmptyCurrencyObject();
	}
	static clsCurrency FindByCode(string Code) {
		Code = clsString::UpperAllString(Code);
		fstream File;
		File.open("Currencies.txt", ios::in);
		if (File.is_open()) {
			string Line;
			while (getline(File, Line)) {
				clsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
				if (Currency.CurrencyCode() == Code) {
					File.close();
					return Currency;

				}


			}
			File.close();


		}

		return _GetEmptyCurrencyObject();
	}
	static bool IsCurrencyExist(string CurrencyCode) {
		clsCurrency Currency = FindByCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}
	static vector <clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrencysDataFromFile();
	}
	enum enCurrencyFindOption{enFindByCode=1,enFindByCountry=2};
	static short _ReadFindExChangeOptions() {
		short op;
		cout << setw(37) << left << "" << "Choose Find By Code [1] or Country [2] ? ";
		op = clsInputValidate::ReadIntNumberBetween(1, 2, "Enter Number between 1 to 2?");
		return op;

	}
	static clsCurrency FindCurrencyByOption(enCurrencyFindOption Option) {

		switch (Option) {
		case enFindByCode:
			return _FindByCode();
			break;
		case enFindByCountry:
			return _FindByCountry();
			break;
		default:
			cout << "Error";


		}



	}
	float ConvertToUSD(float Amount) {
		return(float) Amount / Rate;
	}

	 float ConvertToOtherCurrency(float Amount, clsCurrency CurrencyTo) {
		
		float AmountInUSD = ConvertToUSD(Amount);
		if (CurrencyTo.CurrencyCode() == "USD") {
			return AmountInUSD;
		}
		

		return (float)AmountInUSD * CurrencyTo.GetRate();
	}
	

};

