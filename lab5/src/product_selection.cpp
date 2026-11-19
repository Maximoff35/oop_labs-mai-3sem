#include "product_selection.hpp"

#include <stdexcept>
#include <utility>

ProductSelection::ProductSelection(const ProductSelection& other)
    : size_(other.size_), capacity_(other.capacity_) {
    if (capacity_ != 0) {
        items_ = std::make_unique<Item[]>(capacity_);
        for (std::size_t i = 0; i < size_; ++i) {
            items_[i] = other.items_[i];
        }
    }
}

ProductSelection& ProductSelection::operator=(const ProductSelection& other) {
    if (this != &other) {
        ProductSelection copy{other};
        *this = std::move(copy);
    }
    return *this;
}

ProductSelection::ProductSelection(ProductSelection&& other) noexcept 
    : items_(std::move(other.items_)), size_(std::exchange(other.size_, 0)), capacity_(std::exchange(other.capacity_, 0)) {}

ProductSelection& ProductSelection::operator=(ProductSelection&& other) noexcept {
    if (this != &other) {
        items_ = std::move(other.items_);
        size_ = std::exchange(other.size_, 0);
        capacity_ = std::exchange(other.capacity_, 0);
    }
    return *this;
}

void ProductSelection::grow() {
    const std::size_t new_capacity = capacity_ == 0 ? 1 : capacity_ * 2;
    auto new_items = std::make_unique<Item[]>(new_capacity);
    for (std::size_t i = 0; i < size_; ++i) {
        new_items[i] = std::move(items_[i]);
    }
    items_ = std::move(new_items);
    capacity_ = new_capacity;
}

void ProductSelection::push_back(Item item) {
    if (size_ == capacity_) {
        grow();
    }
    items_[size_] = std::move(item);
    ++size_;
}

ProductSelection::Item ProductSelection::at(const std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("ProductSelection index out of range");
    }
    return items_[index];
}

std::size_t ProductSelection::size() const noexcept {
    return size_;
}

std::size_t ProductSelection::capacity() const noexcept {
    return capacity_;
}

bool ProductSelection::empty() const noexcept {
    return size_ == 0;
}