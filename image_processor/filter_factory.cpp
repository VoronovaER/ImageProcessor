#include "filter_factory.h"
#include "exceptions.h"
#include <iostream>

FilterFactory::FilterFactory() = default;
void FilterFactory::Register(const std::string& name,
                             std::function<std::unique_ptr<Filter>(const std::vector<std::string>&)> creator_func) {
    registry_[name] = std::move(creator_func);
}
std::unique_ptr<Filter> FilterFactory::Create(const std::string& name, const std::vector<std::string>& params) const {
    const auto it = registry_.find(name);
    if (it == registry_.end()) {
        throw FilterException("Неизвестный фильтр: " + name);
    }
    return it->second(params);
}
FilterFactory& FilterFactory::Instance() {
    static FilterFactory instance;
    return instance;
}