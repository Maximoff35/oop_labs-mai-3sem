#include "product_tree.hpp"
#include "product_criterion.hpp"

#include <utility>
#include <algorithm>

ProductTree::Node::Node(const Product& record)
    : product(std::make_shared<const Product>(record)) {}
    
ProductTree::ProductTree(ProductTree&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {}

ProductTree& ProductTree::operator=(ProductTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

bool ProductTree::insert(const Product& product) {
    std::unique_ptr<Node>* slot = &root_;
    while (*slot) {
        const Product& current = *(*slot)->product;
        if (product < current) {
            slot = &((*slot)->left);
        } else if (current < product) {
            slot = &((*slot)->right);
        } else {
            return false;
        }
    }
    *slot = std::make_unique<Node>(product);
    ++size_;
    return true;
}

std::weak_ptr<const Product> ProductTree::find(const Product& key) const noexcept {
    const Node* node = root_.get();
    while (node) {
        if (key < *node->product) {
            node = node->left.get();
        } else if (*node->product < key) {
            node = node->right.get();
        } else {
            return node->product;
        }
    }
    return {};
}

std::size_t ProductTree::size() const noexcept {
    return size_;
}

std::size_t ProductTree::height() const noexcept {
    return height_of(root_.get());
}

std::size_t ProductTree::height_of(const Node* node) noexcept {
    if (!node) {
        return 0;
    }
    return 1 + std::max(height_of(node->right.get()), height_of(node->left.get()));
}

bool ProductTree::erase(const Product& key) noexcept {
    std::unique_ptr<Node>* slot = &root_;
    while (*slot) {
        const Product& current = *((*slot)->product);
        if (key < current) {
            slot = &((*slot)->left);
        } else if (current < key) {
            slot = &((*slot)->right);
        } else {
            break;
        }
    }
    if (!(*slot)) {
        return false;
    }
    if ((!(*slot)->left) || (!(*slot)->right)) {
        auto removed = std::move(*slot);
        if (removed->left) {
            *slot = std::move(removed->left);
        } else {
            *slot = std::move(removed->right);
        }
    } else {
        auto* successor_slot = &(*slot)->right;
        while ((*successor_slot)->left) {
            successor_slot = &((*successor_slot)->left);
        }
        auto successor = std::move(*successor_slot);
        (*slot)->product = std::move(successor->product);
        *successor_slot = std::move(successor->right);
    }
    --size_;
    return true;
}

ProductSelection ProductTree::in_order() const {
    ProductSelection result;
    collect_in_order(root_.get(), result, Order::Ascending);
    return result;
}

ProductSelection ProductTree::reverse_in_order() const {
    ProductSelection result;
    collect_in_order(root_.get(), result, Order::Descending);
    return result;
}

ProductSelection ProductTree::select(const ProductCriterion& criterion) const {
    ProductSelection result;
    collect_in_order(root_.get(), result, Order::Ascending, &criterion);
    return result;
}

void ProductTree::collect_in_order(const Node* node, ProductSelection& result, Order order, const ProductCriterion* criterion) {
    if (!node) return;
    const bool ascending = order == Order::Ascending;
    const Node* first = ascending ? node->left.get() : node->right.get();
    const Node* second = ascending ? node->right.get() : node->left.get();
    collect_in_order(first, result, order, criterion);
    if ((!criterion) || (criterion->matches(*node->product))) {
        result.push_back(node->product);
    }
    collect_in_order(second, result, order, criterion);
}