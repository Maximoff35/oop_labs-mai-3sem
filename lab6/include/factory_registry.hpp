#pragma once

#include <string>
#include <vector>
#include <utility>
#include <stdexcept>
#include <functional>
#include <map>

template<typename Result, typename... Args>
class FactoryRegistry final {
public:
    using Factory = std::function<Result(Args...)>;
private:
    std::map<std::string, Factory> factories_;
public:
    bool registerFactory(std::string name, Factory factory);
    Result create(const std::string& name, Args... args) const;
    std::vector<std::string> names() const;
};

#include "factory_registry.tpp"