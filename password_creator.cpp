#include "generator.hpp"
#include <iostream>

int main() {
    Generator gen;

    bool uppercase;
    bool numbers;
    bool symbols;
    size_t length;

    std::string password = gen.password_generator(length, uppercase, symbols, numbers);
    std::cout << "Generated password: " << password << std::endl;

    return 0;
}
