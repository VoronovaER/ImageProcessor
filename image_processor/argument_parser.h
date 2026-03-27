#pragma once
#include <string>
#include <vector>
struct FilterDescriptor {
    std::string name;
    std::vector<std::string> params;
};

struct ParsedArgs {
    std::string input_file;
    std::string output_file;
    std::vector<FilterDescriptor> filters;
};
class ArgumentParser {
public:
    static ParsedArgs Parse(int argc, char* argv[]);
};