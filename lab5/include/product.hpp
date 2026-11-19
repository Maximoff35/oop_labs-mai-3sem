#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

class Product final {
public:
    using Price = std::int64_t;
    Product(std::string name, std::string category, Price price);
    explicit Product(Price price);
    Product(const Product& other);
    Product(Product&& other) noexcept;
    Product& operator=(const Product&) = default;
    Product& operator=(Product&&) noexcept = default;
    ~Product();
    const std::string& name() const noexcept;
    const std::string& category() const noexcept;
    Price price() const noexcept;
    bool operator<(const Product& other) const noexcept;
    bool operator==(const Product& other) const noexcept;
    static std::size_t live_count() noexcept;
private:
    std::string name_;
    std::string category_;
    Price price_;
    inline static std::size_t live_count_ = 0;
};