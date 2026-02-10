# Date Class Documentation

The `Date` class is a comprehensive C++ utility for managing calendar dates. It supports date arithmetic (adding days, months, years), comparison operations, and locale-aware string formatting.

## Features

*   **Date Arithmetic**: Add days, months, or years to a date while automatically handling month boundaries and leap years.
*   **Comparisons**: Full support for standard comparison operators (`==`, `!=`, `<`, `>`, `<=`, `>=`).
*   **Formatting**: Output dates in Short, Medium, or Long formats, customized for various locales (US, UK, EU, JP, etc.).
*   **Validation**: Built-in logic to ensure dates are valid (e.g., handling leap years correctly).

## Usage Examples

### Initialization

```cpp
#include "Date.h"

// Default constructor (defaults to 1/1/1900)
Date defaultDate;

// Parameterized constructor (Day, Month, Year)
Date myBirthday(15, 8, 1995); // August 15, 1995
```

### Date Arithmetic

You can modify dates using helper methods or operator overloads.

```cpp
Date today(10, 2, 2024);

// Using methods
today.addDays(5);   // Feb 15, 2024
today.addMonths(1); // Mar 15, 2024
today.addYears(1);  // Mar 15, 2025

// Using operators
today += 10;        // Mar 25, 2025
Date nextWeek = today + 7; 
today++;            // Increment by one day
```

### Comparisons

The class supports all standard comparison operators.

```cpp
Date d1(1, 1, 2023);
Date d2(1, 1, 2024);

if (d1 < d2) {
    // This block will execute
}

if (d1 == d2) {
    // This will not execute
}
```

### Formatting

Retrieve string representations of the date. The format depends on the `locales` setting (default is US).

```cpp
Date d(25, 12, 2023);

std::string s = d.shortDate();  // "25/12/23" (depending on locale)
std::string m = d.mediumDate(); // "Dec 25, '23"
std::string l = d.longDate();   // "December 25, 2023"
```

## API Reference

### Constructors
*   `Date()`: Initializes to January 1, 1900.
*   `Date(int day, int month, int year)`: Initializes to the specified date.

### Modifiers
*   `void addDays(int days)`: Adds the specified number of days.
*   `void addMonths(int months)`: Adds the specified number of months.
*   `void addYears(int years)`: Adds the specified number of years.
*   `void setDate(int day, int month, int year)`: Sets the date to a new value.

### Accessors
*   `int getDay()`: Returns the day of the month.
*   `int getMonth()`: Returns the month number (1-12).
*   `std::string getMonth(bool abbreviate)`: Returns the month name (e.g., "January" or "Jan").
*   `int getYear()`: Returns the year.

### Operators
*   `+`, `-`, `+=`, `-=`: Add or subtract days.
*   `++`, `--`: Increment or decrement by one day.
*   `==`, `!=`, `<`, `>`, `<=`, `>=`: Compare two `Date` objects.
