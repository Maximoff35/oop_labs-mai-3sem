#pragma once

#include "product.hpp"

#include <cstddef>
#include <memory>

class ProductSelection final {
public:
    using Item = std::weak_ptr<const Product>;
    ProductSelection() = default;
    ~ProductSelection() = default;
    ProductSelection(const ProductSelection& other);
    ProductSelection& operator=(const ProductSelection& other);
    ProductSelection(ProductSelection&& other) noexcept;
    ProductSelection& operator=(ProductSelection&& other) noexcept;
    void push_back(Item item);
    Item at(std::size_t index) const;
    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;
private:
    void grow();
    std::unique_ptr<Item[]> items_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};

