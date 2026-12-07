#include "electronic_book.hpp"

std::string ElectronicBook::typeName() const {
    return "Electronic";
}

int ElectronicBook::loanPeriodDays() const {
    return 30;
}