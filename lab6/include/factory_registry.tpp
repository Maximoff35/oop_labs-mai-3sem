#pragma once

#include "factory_registry.hpp"
#include <ranges>

template<typename Result, typename... Args>
bool FactoryRegistry<Result, Args...>::registerFactory(std::string name, Factory factory) {
    if (name.empty()) {
        return false;
    }
    if (!factory) {
        return false;
    }
    return factories_.emplace(std::move(name), std::move(factory)).second;
}

template<typename Result, typename... Args>
Result FactoryRegistry<Result, Args...>::create(const std::string& name, Args... args) const {
    auto it = factories_.find(name);
    if (it == factories_.end()) {
        throw std::invalid_argument("Unknown factory");
    }
    return it->second(std::forward<Args>(args)...);
}

template<typename Result, typename... Args>
std::vector<std::string> FactoryRegistry<Result, Args...>::names() const {
    auto keys = std::views::keys(factories_);
    return std::vector<std::string>(keys.begin(), keys.end());
}

