#pragma once

#include "product.hpp"

class ProductCriterion {
public:
    virtual ~ProductCriterion() = default;
    virtual bool matches(const Product& product) const = 0;
};

class PriceBelow final : public ProductCriterion {
public:
    explicit PriceBelow(Product::Price limit) noexcept;
    bool matches(const Product& product) const noexcept override;
private:
    Product::Price limit_;
};

class AllProducts final : public ProductCriterion {
public:
    bool matches(const Product&) const noexcept override;
};