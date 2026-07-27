#pragma once
#include <iostream>
#include <string>
#include "clsDate.h"

using namespace std;
class clsInputValidate
{
public:
	static bool IsNumberBetween(int num, int from, int to) {
		return (num >= from && num <= to);
	}
	static bool IsNumberBetween(double num, double from, double to) {
		return (num >= from && num <= to);
	}
	static bool IsDateBetween(clsDate Date1,clsDate From, clsDate To) {
		if (clsDate::IsDate1BeforeDate2(To, From)) {
			clsDate::SwapDates(From, To);
		}
		return (!(clsDate::IsDate1BeforeDate2(Date1, From) && clsDate::IsDate1AfterDate2(Date1, To)));
	}
	static int ReadIntNumber(string massage) {
		int num;
		
		cin >> num;

		while (cin.fail()) {
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << massage << endl;
			cin >> num;
		}
		return num;
	}
	static double ReadDblNumber(string massage) {
		double num;
		cin >> num;
		while (cin.fail()) {
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			cout << massage << endl;
			cin >> num;
		}
		return num;
	}
	static int ReadIntNumberBetween(int from, int to, string massage) {
		int num = 0;
		bool s = false;

		do {
			
			num = ReadIntNumber("invaild Number,Enter agin");
			s = !IsNumberBetween(num, from, to);
			if (s) {
				cout << massage << endl;
			}


		} while (s);
		return num;
	}
	static double ReadDoubleNumberBetween(double from, double to, string massage) {
		double num = 0;
		bool s = false;

		do {

			num = ReadDblNumber("invaild Number,Enter agin");
			s = !IsNumberBetween(num, from, to);

			if (s) {
				cout << massage << endl;
			}
		} while (s);
		return num;
	}
	static bool IsVaildDate(clsDate date) {
		return clsDate::IsValidDate(date);
	}
	static string ReadString() {
		string s;
		getline(cin >> ws, s);
		return s;

	}
};