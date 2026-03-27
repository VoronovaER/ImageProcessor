#include "argument_parser.h"
#include "exceptions.h"
#include <iostream>
#include "processor.h"

void PrintHelp() {
    std::cout << "Формат ввода: image_processor <input> <output> [-filter1 params] [-filter2 params] ...\n";
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1) {
            PrintHelp();
            return 0;
        }
        auto args = ArgumentParser::Parse(argc, argv);
        ImageProcessor processor;
        processor.Process(args);
    } catch (const ArgumentException& e) {
        std::cout << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 2;
    }
    return 0;
}
