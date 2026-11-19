#include "product.hpp"

#include <stdexcept>
#include <utility>

Product::Product(std::string name, std::string category, Price price) 
    : name_(std::move(name)), category_(std::move(category)), price_(price) {
    if (price < 0) {
        throw std::invalid_argument("Product price cannot be negative");
    }
    ++live_count_;
}

Product::Product(Price price)
    : Product({}, {}, price) {}

Product::Product(const Product& other)
    : name_(other.name_), category_(other.category_), price_(other.price_) {
    ++live_count_;
}

Product::Product(Product&& other) noexcept
    : name_(std::move(other.name_)), category_(std::move(other.category_)), price_(other.price_) {
    ++live_count_;
}

Product::~Product() {
    --live_count_;
}

const std::string& Product::name() const noexcept {
    return name_;
}

const std::string& Product::category() const noexcept {
    return category_;
}

Product::Price Product::price() const noexcept {
    return price_;
}

bool Product::operator<(const Product& other) const noexcept {
    return price_ < other.price_;
}

bool Product::operator==(const Product& other) const noexcept {
    return price_ == other.price_;
}

std::size_t Product::live_count() noexcept {
    return live_count_;
}
