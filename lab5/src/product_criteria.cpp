#include "product_criterion.hpp"

PriceBelow::PriceBelow(Product::Price limit) noexcept
    : limit_(limit) {}

bool PriceBelow::matches(const Product& product) const noexcept {
    return product.price() < limit_;
}

bool AllProducts::matches(const Product&) const noexcept {
    return true;
}