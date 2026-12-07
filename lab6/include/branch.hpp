#pragma once

#include <string>
#include <memory>
#include <map>
#include <cstddef>

#include "book_copy.hpp"

class Branch final : public std::enable_shared_from_this<Branch> {
private:
    int id_;
    std::string name_;
    std::string address_;
    std::map<int, std::shared_ptr<BookCopy>> books_;
public:
    Branch(int id, std::string name, std::string address);
    Branch(const Branch&) = delete;
    Branch& operator=(const Branch&) = delete;

    int id() const;
    const std::string& name() const;
    const std::string& address() const;

    void setName(std::string name);
    void setAddress(std::string address);

    bool addBook(std::shared_ptr<BookCopy> book);
    std::shared_ptr<BookCopy> removeBook(int id);
    std::weak_ptr<const BookCopy> findBook(int id) const;
    std::size_t bookCount() const;
};