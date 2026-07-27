#pragma once
#include <iostream>
#include "clsDate.h" 

using namespace std;
class clsPeriod
{

private :
	clsDate StartDate, EndDate;
public:
	clsPeriod(clsDate StartDate, clsDate EndDate) {
		this->StartDate = StartDate;
		this->EndDate = EndDate;
	}
	static bool IsOverleap(clsPeriod Period1, clsPeriod Period2) {
		return !((clsDate::CompareDates(Period2.EndDate, Period1.StartDate) == clsDate::Before) || (clsDate::CompareDates(Period2.StartDate, Period1.EndDate) == clsDate::After));
	}

	bool IsOverleap(clsPeriod Period) {
		return IsOverleap(*this, Period);
	}
	void Print()
    {
        cout << "Period Start: ";
        StartDate.Print();


        cout << "Period End: ";
        EndDate.Print();


    }
	static int PeriodLengthInDays(clsPeriod Period, bool IncludeEndDate =
		false)
	{
		return clsDate::GetDifferenceInDays(Period.StartDate, Period.EndDate,
			IncludeEndDate);
	}

	int PeriodLengthInDays() {
		return PeriodLengthInDays(*this);
	}
	
};

