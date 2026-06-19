/*
 * The random number generator
 */

#include <vector>
#include "generator.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cstdint>

#if defined(_WIN32)
    #include <windows.h>
    #include <bcrypt.h>
    #undef max
    #undef min
#else
    #include <sys/random.h>
#endif


bool Generator::secure_number_generator(unsigned char* buffer, size_t length) {
    #if defined(_WIN32)
        HCRYPTPROV hProv;
        if (!CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) {
            return false;
        }
        if (!CryptGenRandom(hProv, length, buffer)) {
            return false;
        }
        CryptReleaseContext(hProv, 0);
    #else
        if (getrandom(buffer, length, 0) == -1) {
            return false;
        }
    #endif
    return true;
}

uint32_t Generator::get_secure_range(uint32_t min, uint32_t max) {
    if (min > max) std::swap(min, max);

    uint32_t range = max - min + 1;

    // Eliminate modulo bias by finding the uniform limit
    // Any value equal to or above this limit gets thrown out
    uint32_t limit = std::numeric_limits<uint32_t>::max() -
        (std::numeric_limits<uint32_t>::max() % range);

    uint32_t random_val;

    while (true) {
        // Fetch 4 secure bytes (32 bits) directly from the OS
        if (!secure_number_generator(reinterpret_cast<unsigned char*>(&random_val), sizeof(random_val))) {
            throw std::runtime_error("OS entropy read failed.");
        }

        // Accept the number only if it is within the unbiased ceiling
        if (random_val < limit) {
            return min + (random_val % range);
        }
    }
}

bool Generator::validate_password(const std::string& password, bool uppercase, bool symbols, bool numbers) {
    if (uppercase && !std::any_of(password.begin(), password.end(), ::isupper)) {
        return false;
    }
    if (symbols && !std::any_of(password.begin(), password.end(), ::ispunct)) {
        return false;
    }
    if (numbers && !std::any_of(password.begin(), password.end(), ::isdigit)) {
        return false;
    }
    return true;
}

std::string Generator::password_generator(size_t length, bool uppercase, bool symbols, bool numbers) {
    std::vector<char> useable;

    for (char c = 'a'; c <= 'z'; c++) useable.push_back(c);
    if (uppercase) for (char c = 'A'; c <= 'Z'; c++) useable.push_back(c);
    if (numbers)   for (char c = '0'; c <= '9'; c++) useable.push_back(c);
    if (symbols) {
        useable.insert(useable.end(), {'!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '-', '_', '=', '+', '[', ']', '{', '}', '|', '\\', ';', ':', '\'', '"', ',', '.', '<', '>', '/', '?'});
    }

    std::string password;

    do {
        password.clear();
        for (size_t i = 0; i < length; ++i) {
            uint32_t index = get_secure_range(0, useable.size()-1);
            password.push_back(useable[index]);
        }
    } while (!validate_password(password, uppercase, symbols, numbers));

    return password;
}
