#include "book_copy.hpp"
#include <utility>
#include <stdexcept>

BookCopy::BookCopy(int id, std::string title, std::string author, int page_count)
    : id_(id), title_(std::move(title)), author_(std::move(author)), page_count_(page_count) {
    if (id_ <= 0) {
        throw std::invalid_argument("Invalid id");
    }
    if (title_.empty()) {
        throw std::invalid_argument("Invalid title");
    }
    if (author_.empty()) {
        throw std::invalid_argument("Invalid author");
    }
    if (page_count_ <= 0) {
        throw std::invalid_argument("Invalid page count");
    }
}

int BookCopy::id() const {
    return id_;
}

const std::string& BookCopy::title() const {
    return title_;
}

const std::string& BookCopy::author() const {
    return author_;
}

int BookCopy::pageCount() const {
    return page_count_;
}

void BookCopy::setBranch(const std::shared_ptr<const Branch>& branch) {
    branch_ = branch;
}

std::shared_ptr<const Branch> BookCopy::branch() const {
    return branch_.lock();
}

void BookCopy::setTitle(std::string title) {
    if (title.empty()) {
        throw std::invalid_argument("Invalid title");
    }
    title_ = std::move(title);
}

void BookCopy::setAuthor(std::string author) {
    if (author.empty()) {
        throw std::invalid_argument("Invalid author");
    }
    author_ = std::move(author);
}

void BookCopy::setPageCount(int page_count) {
    if (page_count <= 0) {
        throw std::invalid_argument("Invalid page count");
    }
    page_count_ = page_count;
}