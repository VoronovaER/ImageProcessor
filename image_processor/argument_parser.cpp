#include "argument_parser.h"
#include "exceptions.h"
ParsedArgs ArgumentParser::Parse(int argc, char* argv[]) {
    if (argc < 3) {
        throw ArgumentException("Недостаточно аргументов. Ожидается путь к входному и выходному файлам.");
    }
    ParsedArgs result;
    result.input_file = argv[1];
    result.output_file = argv[2];
    int i = 3;
    while (i < argc) {
        const char* arg = argv[i];
        if (arg[0] != '-') {
            throw ArgumentException("Название фильтра должно начинаться с -: " + std::string(arg));
        }
        std::string filter_name = arg + 1;
        if (filter_name.empty()) {
            throw ArgumentException("Название фильтра не может быть пустым");
        }
        FilterDescriptor desc;
        desc.name = filter_name;
        ++i;
        while (i < argc && argv[i][0] != '-') {
            desc.params.push_back(argv[i]);
            ++i;
        }
        result.filters.push_back(std::move(desc));
    }
    return result;
}