// DateClass.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

class Date {
private:
    int month;
    int day;
    int year;

    bool isLeapYear(int y) const;
    int lastDay(int month, int year) const;

public:
    Date(int m = 1, int d = 1, int y = 1900); // Constructor with default parameters
    void setDate(int m, int d, int y);        // Mutator function to set date

    int getMonth() const;
    int getDay() const;
    int getYear() const;

    bool isLeapYear() const;

    void printNumericFormat() const;
    void printMonthNameFormat() const;
    void printDayMonthFormat() const;
};

#include <iostream>
#include <string>

// Function to check if a year is a leap year
bool Date::isLeapYear(int y) const {
    return (y % 4 == 0 && (y % 100 != 0 || y % 400 == 0));
}

// Function to get the last day of a given month
int Date::lastDay(int m, int y) const {
    switch (m) {
    case 1: case 3: case 5: case 7: case 8: case 10: case 12: return 31;
    case 4: case 6: case 9: case 11: return 30;
    case 2: return isLeapYear(y) ? 29 : 28;
    default: return 0;
    }
}

// Constructor with parameters, default is 1/1/1900
Date::Date(int m, int d, int y) {
    setDate(m, d, y);
}

// Mutator function to set the date
// If ANY part is invalid, default the entire date to 1/1/1900
void Date::setDate(int m, int d, int y) {
    bool valid = true;

    if (y < 1) {
        valid = false;
    }
    else if (m < 1 || m > 12) {
        valid = false;
    }
    else if (d < 1 || d > lastDay(m, y)) {
        valid = false;
    }

    if (!valid) {
        month = 1;
        day = 1;
        year = 1900;
    }
    else {
        month = m;
        day = d;
        year = y;
    }
}

// Accessor functions
int Date::getMonth() const {
    return month;
}

int Date::getDay() const {
    return day;
}

int Date::getYear() const {
    return year;
}

// Function to check if current year is a leap year
bool Date::isLeapYear() const {
    return isLeapYear(year);
}

// Print the date in numeric format (MM/DD/YYYY)
void Date::printNumericFormat() const {
    std::cout << month << "/" << day << "/" << year << std::endl;
}

// Print the date in Month Day, Year format (e.g., December 25, 2021)
void Date::printMonthNameFormat() const {
    static const std::string months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    std::cout << months[month - 1] << " " << day << ", " << year << std::endl;
}

// Print the date in Day Month Year format (e.g., 25 December 2021)
void Date::printDayMonthFormat() const {
    static const std::string months[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    std::cout << day << " " << months[month - 1] << " " << year << std::endl;
}

#include <iostream>

int main() {
    Date d1; // Default constructor
    std::cout << "Test default constructor: ";
    d1.printNumericFormat(); // Expected: 1/1/1900

    Date d2(2, 28, 2009); // Valid date
    std::cout << "Test constructor with valid date: ";
    d2.printMonthNameFormat(); // Expected: February 28, 2009

    Date d3(45, 2, 2009); // Invalid month
    std::cout << "Test constructor with invalid month (45, 2, 2009): ";
    d3.printNumericFormat(); // Expected: 1/1/1900

    Date d4(2, 29, 2009); // Invalid day in non-leap year
    std::cout << "Test constructor with invalid day (2/29/2009): ";
    d4.printNumericFormat(); // Expected: 1/1/1900

    Date d5(12, 31, 2020); // Valid date
    std::cout << "Test constructor with valid date: ";
    d5.printDayMonthFormat(); // Expected: 31 December 2020

    return 0;
}