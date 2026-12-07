#pragma once

#include "factory_registry.hpp"
#include "book_copy.hpp"
#include "book_criterion.hpp"

#include <memory>
#include <string>
#include <iosfwd>

using BookRegistry = FactoryRegistry<
    std::shared_ptr<BookCopy>,
    int,
    std::string,
    std::string,
    int
>;

using CriterionRegistry = FactoryRegistry<
    std::unique_ptr<BookCriterion>,
    std::istream&,
    std::ostream&
>;