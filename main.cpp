#include <iostream>
#include <string>
#include <ctime>

using namespace std;

short EnterNumber(string massage)
{
short Number;
cout << massage;
cin >> Number;
return Number;
}

bool IsLeapyear(short Year)
{
    return(Year%400==0) || (Year%4==0 && Year%100!=0);
}

short daysinMonth(short month,short year)
{
    if(month<1 || month>12)
    return 0;

    short arr31[12]={31,28,31,30,31,30,31,31,30,31,30,31};

    return (month==2)? (IsLeapyear(year)? 29 : 28) : (month=arr31[month-1]);
}

struct stDate
{
    short Year;
    short Month;
    short Day;

};

bool LastDayinMonth(stDate Date1)
{
    return (Date1.Day>=daysinMonth(Date1.Month,Date1.Year));
}

bool LastMonthinyear (stDate Date1)
{
    return (Date1.Month==12);
}

stDate increaseTheDateoneDay(stDate &Date)
{
    if(LastDayinMonth(Date))
    {
       if(LastMonthinyear(Date))
       {
         Date.Day=1;
         Date.Month=1;
         Date.Year++;
       }
       else
       {
           Date.Day=1;
           Date.Month++;
       }
    }
    else
    {
        Date.Day++;
    }

    return  Date;
}

bool IsDate1BeforeDate2(stDate Date1, stDate Date2)
{
return (Date1.Year < Date2.Year) ? true :

((Date1.Year ==Date2.Year) ? (Date1.Month < Date2.Month ? true :

(Date1.Month ==Date2.Month ? Date1.Day < Date2.Day : false)) : false);

}

void SwapDates(stDate& Date1, stDate& Date2)
{
stDate TempDate;
TempDate.Year = Date1.Year;
TempDate.Month = Date1.Month;
TempDate.Day = Date1.Day;

Date1.Year = Date2.Year;
Date1.Month = Date2.Month;
Date1.Day = Date2.Day;

Date2.Year = TempDate.Year;
Date2.Month = TempDate.Month;
Date2.Day = TempDate.Day;
}

short CounttheDiffrience(stDate Date1,stDate Date2,bool incluodEndday=false)
{
 int counter=0;
 short SwapFlgsValue=1;

 if(!IsDate1BeforeDate2(Date1,Date2))
 {
     SwapDates(Date1,Date2);
     SwapFlgsValue=-1;
 }

while (IsDate1BeforeDate2(Date1,Date2))
{
    counter++;
   Date1=increaseTheDateoneDay(Date1);
}


 return incluodEndday? ++counter*SwapFlgsValue : counter*SwapFlgsValue;
}

stDate SystemTime()
{
    stDate Date;

    time_t t = time(NULL);
    tm* now = localtime(&t);

    Date.Year=now->tm_year+1900;

    Date.Month=now->tm_mon+1;

    Date.Day=now->tm_mday;

    return Date;
}

stDate FullDateData()
{
 stDate Date;

Date.Day=EnterNumber("\nEnter Number of Day: ");

Date.Month=EnterNumber("\nEnter Number of Month: ");

Date.Year=EnterNumber("\nEnter Number of Year: ");

 return Date;
}

int main()
{
cout << "\n====================================\n";

stDate Date1 = FullDateData();
cout << "\n====================================\n";
stDate Date2= FullDateData();

cout << "\n====================================\n";


cout << "\nAge is: " << CounttheDiffrience(Date1,Date2) << " Day(s)." << endl;

cout << "\nAge (include End Day) is: " << CounttheDiffrience(Date1,Date2,true) << " Day(s)." << endl;
system("pause>0");
}
