#include "printed_book.hpp"

std::string PrintedBook::typeName() const {
    return "Printed";
}

int PrintedBook::loanPeriodDays() const {
    return 14;
}