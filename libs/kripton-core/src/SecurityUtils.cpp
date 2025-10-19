// SecurityUtils.cpp - Implements secure memory handling utilities
// Provides a function to securely erase sensitive data from memory, such as passwords.

#include <string>

namespace SecurityUtils {
    // Securely erases a string's contents from memory to prevent sensitive data leaks
    void secure_erase(std::string& str) noexcept {
        using char_type = std::string::value_type;
        static_assert(std::is_same_v<char_type, char>, "Only char strings supported");
        
        if (str.empty()) {
            // Handle empty string case safely
            return;
        }

        // Step 1: Overwrite current content
        volatile char* p = &str[0];
        for (size_t i = 0; i < str.size(); ++i) {
            p[i] = '\0';
        }

        // Step 2: Overwrite entire capacity (including unused buffer space)
        size_t cap = str.capacity();
        str.resize(cap);  // Expand to full capacity (no reallocation)

        volatile char* buf = &str[0];
        for (size_t i = 0; i < cap; ++i) {
            buf[i] = '\0';
        }

        // Step 3: Explicitly clear internal state
        str.clear();
        str.shrink_to_fit();  // Release memory (optional, but recommended)
    }
}