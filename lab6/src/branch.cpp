#include "branch.hpp"
#include <utility>
#include <stdexcept>

Branch::Branch(int id, std::string name, std::string address) 
    : id_(id), name_(std::move(name)), address_(std::move(address)) {
    if (id_ <= 0) {
        throw std::invalid_argument("Invalid id");
    }
    if (name_.empty()) {
        throw std::invalid_argument("Invalid name");
    }
    if (address_.empty()) {
        throw std::invalid_argument("Invalid address");
    }
}

int Branch::id() const {
    return id_;
}

const std::string& Branch::name() const {
    return name_;
}

const std::string& Branch::address() const {
    return address_;
}

void Branch::setName(std::string name) {
    if (name.empty()) {
        throw std::invalid_argument("Invalid name");
    }
    name_ = std::move(name);
}

void Branch::setAddress(std::string address) {
    if (address.empty()) {
        throw std::invalid_argument("Invalid address");
    }
    address_ = std::move(address);
}

bool Branch::addBook(std::shared_ptr<BookCopy> book) {
    if ((!book) || (book->branch())) {
        return false;
    }
    auto self = weak_from_this().lock();
    if (!self) {
        return false;
    }
    auto [it, inserted] = books_.emplace(book->id(), book);
    if (!inserted) {
        return false;
    }
    book->setBranch(self);
    return true;
}

std::shared_ptr<BookCopy> Branch::removeBook(int id) {
    auto it = books_.find(id);
    if (it == books_.end()) {
        return nullptr;
    }
    auto book = std::move(it->second);
    books_.erase(it);
    book->setBranch(nullptr);
    return book;
}

std::weak_ptr<const BookCopy> Branch::findBook(int id) const {
    auto it = books_.find(id);
    if (it == books_.end()) {
        return {};
    }
    return it->second;
}

std::size_t Branch::bookCount() const {
    return books_.size();
}
