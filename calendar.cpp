#include <iostream>   // Used for cout.
#include <iomanip>    // Used for setw().
#include <conio.h>    // Used for getche().
#include <ctime>      // Used for time(), localtime(), tm, and mktime().
#include <cstdlib>    // Used for system("cls").
#include <string>     // Used for string.
#include <windows.h>  // Used to change console colors.

using namespace std;  // Avoids writing std:: before cout, string, etc.

string months[] = {   // Stores the names of all 12 months.
    "January", "February", "March", "April", "May", "June",
    "July", "August", "September", "October", "November", "December"
};

const int NORMAL_COLOR = 7;    // Light gray text on black background.
const int TODAY_COLOR = 240;   // Black text on bright white background.

void setColor(int color) {     // Changes the console text/background color.
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

int firstDay(int year, int month) {  // Finds which weekday the month starts on.
    tm date = {};                    // Creates an empty date structure.

    date.tm_year = year - 1900;      // tm_year counts years after 1900.
    date.tm_mon = month - 1;         // tm_mon starts from 0, so January is 0.
    date.tm_mday = 1;                // We want the weekday of the 1st day.

    mktime(&date);                   // Lets C++ calculate the weekday.

    return date.tm_wday;             // Returns 0 for Sunday, 1 for Monday, etc.
}

int daysInMonth(int year, int month) { // Finds how many days are in a month.
    tm date = {};                      // Creates an empty date structure.

    date.tm_year = year - 1900;        // tm_year counts years after 1900.
    date.tm_mon = month;               // Moves to the next month.
    date.tm_mday = 0;                  // Day 0 of next month is the last day of this month.

    mktime(&date);                     // Lets C++ calculate the real final date.

    return date.tm_mday;               // The final day number is the number of days in the month.
}

void printDay(int day, bool isToday) { // Prints one day in the calendar.
    if (!isToday) {                    // If this is not today's date.
        cout << setw(5) << day;        // Print it normally using 5 spaces.
        return;                        // Stop this function here.
    }

    cout << (day < 10 ? "  " : " ");   // Adds spacing before the highlight to keep alignment.

    setColor(TODAY_COLOR);             // Starts the highlight color.
    cout << day << " ";                // Prints today's date with a small highlighted space.
    setColor(NORMAL_COLOR);            // Restores the normal color.

    cout << " ";                       // Adds final spacing after the highlighted date.
}

void printCalendar(int year, int todayDay, int todayMonth, int todayYear) {
    cout << "  --------------------------------\n";
    cout << "           Calendar - " << year << "\n";
    cout << "  --------------------------------\n";
    cout << "  Today: " << months[todayMonth - 1] << " " << todayDay << ", " << todayYear << "\n\n";

    for (int month = 1; month <= 12; month++) {         // Prints all 12 months.
        int start = firstDay(year, month);              // Gets the starting weekday of this month.
        int days = daysInMonth(year, month);            // Gets the number of days in this month.
        int weekday = start;                            // Tracks the current weekday while printing.

        cout << "\n  ------------ " << months[month - 1] << " ------------\n";
        cout << "  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n";

        for (int i = 0; i < start; i++)                 // Adds blank spaces before day 1.
            cout << "     ";

        for (int day = 1; day <= days; day++) {         // Prints every day in the month.
            bool isToday = day == todayDay &&
                           month == todayMonth &&
                           year == todayYear;           // True only for the real current date.

            printDay(day, isToday);                     // Prints the day normally or highlighted.

            weekday++;                                  // Moves to the next weekday.

            if (weekday == 7) {                         // If Saturday is reached.
                weekday = 0;                            // Start again from Sunday.
                cout << "\n";                           // Move to the next line.
            }
        }

        if (weekday != 0)                               // If the month did not end on Saturday.
            cout << "\n";                               // Finish the month with a clean new line.
    }
}

int main() {
    time_t now = time(0);                               // Gets the current system time.
    tm* today = localtime(&now);                        // Converts it into local date and time.

    int todayDay = today->tm_mday;                      // Gets today's day.
    int todayMonth = today->tm_mon + 1;                 // Gets today's month, adjusted from 0-based to 1-based.
    int todayYear = today->tm_year + 1900;              // Gets today's full year.

    int year = todayYear;                               // Starts by showing the current year.
    char option;                                        // Stores the user's key press.

    do {
        system("cls");                                  // Clears the screen.

        printCalendar(year, todayDay, todayMonth, todayYear);

        cout << "\nPress\n";
        cout << "- n for next year\n";
        cout << "- p for previous year\n";
        cout << "- e for exit\n";

        option = getche();                              // Reads one key immediately.

        if (option == 'n' || option == 'N')
            year++;                                     // Shows the next year.
        else if (option == 'p' || option == 'P')
            year--;                                     // Shows the previous year.

    } while (option != 'e' && option != 'E');           // Keeps running until the user exits.

    setColor(NORMAL_COLOR);                             // Restores the normal console color.

    return 0;
}