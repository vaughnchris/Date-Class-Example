//
// Created by Christopher Vaughn on 2/10/26.
//

#ifndef CLASSPREP_4_DATE_H
#define CLASSPREP_4_DATE_H
#include <string>

/**
 * @class Date
 * @brief A class to represent a specific date (day, month, year).
 *
 * This class provides functionality to manipulate dates, including adding days/months/years,
 * comparing dates, and formatting dates as strings. It handles leap years and variable
 * days in months.
 */
class Date {
private:
    int day;   ///< The day of the month (1-31)
    int month; ///< The month of the year (1-12)
    int year;  ///< The year (e.g., 2023)

    /**
     * @brief Checks if a given year is a leap year.
     * @param year The year to check.
     * @return true if the year is a leap year, false otherwise.
     */
    bool isLeapYear(int);

    /**
     * @brief Returns the number of days in a specific month of a specific year.
     * @param month The month (1-12).
     * @param year The year.
     * @return The number of days in the month.
     */
    int daysInMonth(int, int);

    /**
     * @brief Checks if the current date object holds default/uninitialized values.
     * @return true if it is a default date.
     */
    bool isDefaultDate();

public:
    /**
     * @enum locales
     * @brief Enum representing supported locale formats for date strings.
     */
    enum locales {US, UK, EU, JP, CA, AU, NZ};

    // Static constants shared by all instances of the class
    static const std::string months[13];       ///< Full names of months (1-based index)
    static const std::string short_months[13]; ///< Short names of months (1-based index)
    static const locales location;             ///< The default locale for the class

    // --- Constructors ---

    /**
     * @brief Default constructor. Initializes date to a default value.
     */
    Date();

    /**
     * @brief Parameterized constructor.
     * @param day The day of the month.
     * @param month The month of the year.
     * @param year The year.
     */
    Date(int, int, int);

    // --- Addition Methods ---

    /**
     * @brief Adds a number of years to the current date.
     * @param years The number of years to add.
     */
    void addYears(int);

    /**
     * @brief Adds a number of months to the current date.
     * @param months The number of months to add.
     */
    void addMonths(int);

    /**
     * @brief Adds a number of days to the current date.
     * @param days The number of days to add.
     */
    void addDays(int);

    // --- Getters/Setters ---

    /**
     * @brief Sets the date to specific values.
     * @param day The day.
     * @param month The month.
     * @param year The year.
     */
    void setDate(int, int, int);

    void setDay(int);   ///< Sets the day.
    void setMonth(int); ///< Sets the month.
    void setYear(int);  ///< Sets the year.

    int getDay();       ///< Returns the day.

    /**
     * @brief Returns the name of the month.
     * @param shortFormat If true, returns abbreviated name; otherwise full name.
     * @return The name of the month.
     */
    std::string getMonth(bool);

    int getMonth();     ///< Returns the month number (1-12).
    int getYear();      ///< Returns the year.

    // --- Formatting Methods ---

    std::string shortDate();
    std::string shortDate(int , int, int);
    std::string mediumDate();
    std::string mediumDate(int , int , int);
    std::string longDate();
    std::string longDate(int , int , int);

    // --- Validation and Comparison ---

    /**
     * @brief Validates if the given day, month, and year form a valid date.
     * @return true if valid, false otherwise.
     */
    bool isValidDate(int, int, int);

    bool isBefore(const Date &) const; ///< Checks if this date is before the other.
    bool isAfter(const Date &) const;  ///< Checks if this date is after the other.

    // --- Operator Overloads ---

    bool operator==(const Date & otherDate) const;
    bool operator>(const Date & otherDate) const;
    bool operator<(const Date & otherDate) const;
    bool operator!=(const Date & otherDate) const;
    bool operator>=(const Date & otherDate) const;
    bool operator<=(const Date & otherDate) const;

    /**
     * @brief Adds days to the current date in place.
     */
    bool operator+=(const int days) {
        addDays(days);
        return true;
    }

    /**
     * @brief Subtracts days from the current date in place.
     */
    bool operator-=(const int days) {
        addDays(-days);
        return true;
    }

    /**
     * @brief Returns a new Date object with days added.
     */
    Date operator+(const int days) {
        Date newDate = *this;
        newDate += days;
        return newDate;
    }

    /**
     * @brief Returns a new Date object with days subtracted.
     */
    Date operator-(const int days) {
        Date newDate = *this;
        newDate -= days;
        return newDate;
    }

    /**
     * @brief Post-increment operator. Adds one day.
     */
    Date operator++(int) {
        Date temp = *this;
        addDays(1);
        return temp;
    }

    /**
     * @brief Post-decrement operator. Subtracts one day.
     */
    Date operator--(int) {
        Date temp = *this;
        addDays(-1);
        return temp;
    }
};

// --- Inline Implementations ---

inline bool Date::operator==(const Date & otherDate) const {
    return (this->day == otherDate.day &&
            this->month == otherDate.month &&
            this->year == otherDate.year);
}

inline bool Date::operator>(const Date & otherDate) const {
    return isAfter(otherDate);
}

inline bool Date::operator<(const Date & otherDate) const {
    return isBefore(otherDate);
}

inline bool Date::operator!=(const Date & otherDate) const {
    return !(*this == otherDate);
}

inline bool Date::operator>=(const Date & otherDate) const {
    return (this->isAfter(otherDate) || *this == otherDate);
}

inline bool Date::operator<=(const Date & otherDate) const {
    return (this->isBefore(otherDate) || *this == otherDate);
}

#endif //CLASSPREP_4_DATE_H