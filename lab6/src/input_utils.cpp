#include "input_utils.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

int readInt(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) {
        throw std::invalid_argument("Invalid input");
    }
    std::istringstream stream(line);
    int value;
    char extra;
    if ((!(stream >> value)) || (stream >> extra)) {
        throw std::invalid_argument("Invalid integer");
    }
    return value;
}

std::string readString(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) {
        throw std::invalid_argument("Invalid input");
    }
    return line;
}