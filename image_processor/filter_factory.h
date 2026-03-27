#pragma once
#include <string>
#include <map>
#include <memory>
#include <functional>
#include "filters/filter.h"

class FilterFactory {
public:
    FilterFactory();
    std::unique_ptr<Filter> Create(const std::string& name, const std::vector<std::string>& params) const;
    void Register(const std::string& name,
                  std::function<std::unique_ptr<Filter>(const std::vector<std::string>&)> creator_func);
    static FilterFactory& Instance();

private:
    std::map<std::string, std::function<std::unique_ptr<Filter>(const std::vector<std::string>&)>> registry_;
};