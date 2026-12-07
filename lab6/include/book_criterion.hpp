#pragma once

class BookCopy;

class BookCriterion {
public:
    virtual bool matches(const BookCopy& book) const = 0;
    virtual ~BookCriterion() = default;
};