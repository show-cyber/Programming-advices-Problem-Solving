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
bool Date1IsLessThenDate2(Date date1,Date date2){
    return (date1.Year < date2.Year) ? return true : ((date1.Month < date2.Month) ? true : (date1.Day < date2.Day) ? true : false); 
}
short DiffDates(Date date1, Date date2){
    if (!(Date1IsLessThenDate2(date1,date2))) return ;
    short D1Year = date1.Year;
    short D1Month = date1.Month;
    short D1Day = date1.Day;
    short D2Year = date2.Year;
    short D2Month = date2.Month;
    short D2Day = date2.Day;
}
int main(){
    Date date1,date2;
    date1 = ReadDate(date1);
    date2 = ReadDate(date2);
    return 0;
}