#pragma once

#include "product.hpp"
#include "product_selection.hpp"
#include <cstddef>
#include <memory>

class ProductCriterion;

class ProductTree final {
public:
    ProductTree() = default;
    ~ProductTree() = default;
    ProductTree(const ProductTree&) = delete;
    ProductTree& operator=(const ProductTree&) = delete;
    ProductTree(ProductTree&& other) noexcept;
    ProductTree& operator=(ProductTree&& other) noexcept;
    bool insert(const Product& product);
    std::weak_ptr<const Product> find(const Product& key) const noexcept;
    std::size_t size() const noexcept;
    std::size_t height() const noexcept;
    bool erase(const Product& key) noexcept;
    ProductSelection in_order() const;
    ProductSelection reverse_in_order() const;
    ProductSelection select(const ProductCriterion& criterion) const;
private:
    struct Node {
        std::shared_ptr<const Product> product;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        explicit Node(const Product& record);
    };
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
    static std::size_t height_of(const Node* node) noexcept;
    enum class Order { Ascending, Descending };
    static void collect_in_order(const Node* node, ProductSelection& result, Order order, const ProductCriterion* criterion = nullptr);
};