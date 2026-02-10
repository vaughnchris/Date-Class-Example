#include <iostream>
#include "Date.h"

const std::string Date::months[13] = {
    "", "January", "February", "March", "April", "May", "June", "July",
    "August", "September", "October", "November", "December"};
const std::string Date::short_months[13] = {"", "Jan", "Feb",
    "Mar", "Apr", "May", "Jun", "July",
        "Aug", "Sept", "Oct", "Nov", "Dec"};
const Date::locales Date::location = Date::locales::US;

int main() {
    Date d(1,2,2000);
    Date d2(2,2,2000);
    std::cout << (d>d2) << std::endl;
    std::cout << d.isBefore(d2) << std::endl;
    std::cout << d.longDate() << std::endl;
    std::cout << d.shortDate() << std::endl;
    std::cout << d.mediumDate() << std::endl;
    d.addDays(40);
    std::cout << d.longDate() << std::endl;
    d.addMonths(40);
    std::cout << d.longDate() << std::endl;
    d.addYears(40);
    std::cout << d.longDate() << std::endl;
    std::cout << d.getMonth(false) << std::endl;

    d.addDays(44);
    std::cout << d.getMonth() << std::endl;
    return 0;
}