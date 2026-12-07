#pragma once

#include <string>
#include <memory>

class Branch;

class BookCopy {
private:
    int id_;
    std::string title_;
    std::string author_;
    int page_count_;
    std::weak_ptr<const Branch> branch_;

    friend class Branch;
    void setBranch(const std::shared_ptr<const Branch>& branch);

public:
    BookCopy(int id, std::string title, std::string author, int page_count);
    BookCopy(const BookCopy&) = delete;
    BookCopy& operator=(const BookCopy&) = delete;

    int id() const;
    const std::string& title() const;
    const std::string& author() const;
    int pageCount() const;
    std::shared_ptr<const Branch> branch() const;

    void setTitle(std::string title);
    void setAuthor(std::string author);
    void setPageCount(int page_count);

    virtual int loanPeriodDays() const = 0;
    virtual std::string typeName() const = 0;
    virtual ~BookCopy() = default;
};