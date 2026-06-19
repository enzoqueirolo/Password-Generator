#ifndef GENERATOR_HPP
#define GENERATOR_HPP

#include <string>
#include <cstdint>

class Generator {
public:
    bool secure_number_generator(unsigned char* buffer, size_t length);
    uint32_t get_secure_range(uint32_t min, uint32_t max);
    bool validate_password(const std::string& password, bool uppercase, bool symbols, bool numbers);
    std::string password_generator(size_t length, bool uppercase, bool symbols, bool numbers);
};

#endif
