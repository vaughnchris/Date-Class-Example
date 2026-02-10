//
// Created by Christopher Vaughn on 2/10/26.
//

#include "Date.h"
#include <iostream>

/**
 * @brief Helper to determine if a year is a leap year.
 * @param y The year to check.
 * @return true if leap year, false otherwise.
 */
bool Date::isLeapYear(int y) {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

/**
 * @brief Helper to get the number of days in a specific month.
 * @param m The month (1-12).
 * @param y The year.
 * @return Number of days in the month.
 */
int Date::daysInMonth(int m, int y) {
    if (m == 2) return isLeapYear(y) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

/**
 * @brief Checks if the date is the default uninitialized date (1/1/1900).
 * @return true if default date, false otherwise.
 */
bool Date::isDefaultDate() {
    if (day == 1 && month == 1 && year == 1900) {
        std::cerr << "The date has not been set" << std::endl;
        return true;
    }
    return false;
}

// --- Constructors ---

/**
 * @brief Default constructor. Initializes date to 1/1/1900.
 */
Date::Date() { setDate(1, 1, 1900); }

/**
 * @brief Parameterized constructor.
 * @param day The day.
 * @param month The month.
 * @param year The year.
 */
Date::Date(int day, int month, int year) { setDate(day, month, year); }

// --- Addition Methods ---

/**
 * @brief Adds years to the current date.
 * @param years Number of years to add.
 */
void Date::addYears(int years) {
    this->year += years;
    // Handle the leap year edge case: February 29th + 1 year = February 28th
    if (month == 2 && day == 29 && !isLeapYear(this->year)) {
        day = 28;
    }
}

/**
 * @brief Adds months to the current date.
 * @param monthsToAdd Number of months to add.
 */
void Date::addMonths(int monthsToAdd) {
    int totalMonths = (this->month - 1) + monthsToAdd;
    addYears(totalMonths / 12);
    this->month = (totalMonths % 12) + 1;

    // Ensure day is still valid for the new month
    int maxDays = daysInMonth(this->month, this->year);
    if (this->day > maxDays) {
        this->day = maxDays;
    }
}

/**
 * @brief Adds days to the current date.
 * @param daysToAdd Number of days to add.
 */
void Date::addDays(int daysToAdd) {
    day += daysToAdd;
    while (day > daysInMonth(month, year)) {
        day -= daysInMonth(month, year);
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }
}

// --- Getters/Setters ---

/**
 * @brief Sets the full date.
 * @param day The day.
 * @param month The month.
 * @param year The year.
 */
void Date::setDate(int day, int month, int year) {
    setYear(year);
    setMonth(month);
    setDay(day);
}

/**
 * @brief Sets the day, validating against the current month/year.
 * @param day The day to set.
 */
void Date::setDay(int day) {
    if (day < 1 || day > daysInMonth(this->month, this->year))
        std::cerr << "Error: Invalid day for current month/year\n";
    else
        this->day = day;
}

/**
 * @brief Sets the month.
 * @param month The month to set (1-12).
 */
void Date::setMonth(int month) {
    if (month < 1 || month > 12)
        std::cerr << "Error: Bad month input\n";
    else
        this->month = month;
}

/**
 * @brief Sets the year.
 * @param year The year to set.
 */
void Date::setYear(int year) {
    if (year < 1)
        std::cerr << "Error: Bad year input\n";
    else
        this->year = year;
}

/**
 * @brief Gets the day of the month.
 * @return The day.
 */
int Date::getDay() { return day; }

/**
 * @brief Gets the name of the month.
 * @param abreviate If true, returns short name; otherwise full name.
 * @return Month name string.
 */
std::string Date::getMonth(bool abreviate) {
    if (abreviate) {
        return short_months[month];
    }else {
        return months[month];
    }
}

/**
 * @brief Gets the month number.
 * @return The month (1-12).
 */
int Date::getMonth() { return month; }

/**
 * @brief Gets the year.
 * @return The year.
 */
int Date::getYear() { return year; }

// --- Formatting Helpers ---

/**
 * @brief Returns a short string representation of the date based on locale.
 * @return Short date string (e.g., "10/12/23").
 */
std::string Date::shortDate() {
    if(!isDefaultDate()) {
        switch (this->location) {
            case locales::US:
            case locales::CA:
                return std::to_string(day) + '/' + std::to_string(month) + '/' + std::to_string(year).substr(2, 2);
                break;
            case locales::UK:
                return std::to_string(day) + '/' + std::to_string(month) + '/' + std::to_string(year).substr(2, 2);
                break;
            case locales::EU:
                return std::to_string(day) + '.' + std::to_string(month) + '/' + std::to_string(year).substr(2, 2);
                break;
            case locales::JP:
                return std::to_string(year) + '/' + std::to_string(month) + '/' + std::to_string(day);
                break;
        }
        std::string date = std::to_string(month) + "/" +
            std::to_string(day) + "/" + std::to_string(year).substr(2, 2);
        return date;
    }else{
        return "";
    }
}

/**
 * @brief Sets the date and returns its short string representation.
 * @param day The day.
 * @param month The month.
 * @param year The year.
 * @return Short date string.
 */
std::string Date::shortDate(int day, int month, int year){
    setDate(day, month, year);
    return shortDate();
}

/**
 * @brief Returns a medium string representation of the date based on locale.
 * @return Medium date string (e.g., "Oct 12, '23").
 */
std::string Date::mediumDate() {
    if(!isDefaultDate()) {
        std::string date;
        switch (this->location) {
            case locales::US:
            case locales::CA:
                date = short_months[month] + " " + std::to_string(day) + ", '" + std::to_string(year).substr(2, 2);
                break;
            case locales::UK:
            case locales::AU:
            case locales::NZ:
                date = std::to_string(day) + " " + short_months[month] + " '" + std::to_string(year).substr(2, 2);
                break;
            case locales::EU:
                date = std::to_string(day) + "." + std::to_string(month) + "." + std::to_string(year);
                break;
            case locales::JP:
                date = std::to_string(year) + "/" + std::to_string(month) + "/" + std::to_string(day);
                break;
        }
        return date;
    } else {
        return "";
    }
}

/**
 * @brief Sets the date and returns its medium string representation.
 * @param day The day.
 * @param month The month.
 * @param year The year.
 * @return Medium date string.
 */
std::string Date::mediumDate(int day, int month, int year) {
    setDate(day, month, year);
    return mediumDate();
}

/**
 * @brief Returns a long string representation of the date based on locale.
 * @return Long date string (e.g., "October 12, 2023").
 */
std::string Date::longDate() {
    if(!isDefaultDate()) {
        switch (this->location) {
            case locales::US:
            case locales::CA:
                return months[month] + " " + std::to_string(day) + ", " + std::to_string(year);
                break;
            case locales::UK:
                return std::to_string(day) + " " + months[month] + ", " + std::to_string(year);
                break;
            case locales::EU:
                return std::to_string(day) + "." + std::to_string(month) + "." + std::to_string(year);
                break;
            case locales::JP:
                return std::to_string(year) + "/" + std::to_string(month) + "." + std::to_string(year);
                break;
        }
        std::string date = std::to_string(day) + " " +
            months[month] + ", " + std::to_string(year);
        return date;
    } else {
        return "";
    }
}

/**
 * @brief Sets the date and returns its long string representation.
 * @param day The day.
 * @param month The month.
 * @param year The year.
 * @return Long date string.
 */
std::string Date::longDate(int day, int month, int year) {
    setDate(day, month, year);
    return longDate();
}

/**
 * @brief Validates if the provided day, month, and year form a valid date.
 * @param day The day.
 * @param month The month.
 * @param year The year.
 * @return true if valid, false otherwise.
 */
bool Date::isValidDate(const int day,const int month,const int year) {

    if (month < 1 || month > 12) return false;
    if (day < 1 || day > daysInMonth(month, year)) return false;
    return true;
}

/**
 * @brief Checks if this date is chronologically before another date.
 * @param otherDate The date to compare against.
 * @return true if this date is before otherDate.
 */
bool Date::isBefore(const Date & otherDate) const {
    //first year being less ending it
    if (this->year < otherDate.year) return true;
    //if not then check same year and handle
    if (this->year == otherDate.year)
        //if the month is less ending it
            if (this->month < otherDate.month) return true;
    //the years are the same but the month is bigger
            else
                if (this->month == otherDate.month)
                    if (this->day < otherDate.day) return true;
                    else return false;
    return false;
}

/**
 * @brief Checks if this date is chronologically after another date.
 * @param otherDate The date to compare against.
 * @return true if this date is after otherDate.
 */
bool Date::isAfter(const Date & otherDate) const{
    return !isBefore(otherDate);
}