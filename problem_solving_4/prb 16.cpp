#include <iostream>
#include <string>
using namespace std;
struct Date {
	short Year = 0;
	short Month = 0;
	short Day = 0;
};
Date ReadDate(Date &date) {
	cout << "Enter a Year :";
	cin >> date.Year;
	cout << "\nEnter a Month :";
	cin >> date.Month;
	cout << "\nEnter a Day :";
	cin >> date.Day;
	return date;
}
bool isleapyear(short year)
{
	return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
short NumberOfDaysInMonth(short year,short month) {
	return (month == 2) ? (isleapyear(year) ? 29:28): (month == 1 || month == 3 || month == 5 ||month == 7 || month ==8||month==10||month==12) ? 31 : 30;
}
bool IsLastMonthInYear(Date date) {
	return (date.Month == 12) ?  true :  false ;
}
bool IsLastDayInMonth(Date date) {
	short TotalDaysInMonth = NumberOfDaysInMonth(date.Year,date.Month);
	return (date.Day == TotalDaysInMonth) ?  true :  false;
}
Date Add1DayToDate(Date date) {
	short NOfDaysInMonth = NumberOfDaysInMonth(date.Year,date.Month);
	if (IsLastDayInMonth(date)) {
		if (IsLastMonthInYear(date)) {
			date.Day = 1;
			date.Month = 1;
			date.Year++;
		} else {
			date.Month++;
			date.Day = 1;
		}
	} else {
		date.Day++;
	}
	return date;
}
int main () {
	Date date;
	date = ReadDate(date);
	date = Add1DayToDate(date);
	cout << "\n\n after adding 1 day to the date : "<<date.Year<<"/"<<date.Month<<"/"<<date.Day;
	return 0;
}


