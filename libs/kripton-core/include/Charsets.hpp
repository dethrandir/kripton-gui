// Charsets.h - Defines character sets used for password generation
// Contains constants for lowercase, uppercase, numbers, symbols.

#pragma once
#include <string>

// Character sets
namespace CharSets {
    // Lowercase alphabet
    static const std::string lowercase = "abcdefghijklmnopqrstuvwxyz";
    // Uppercase alphabet
    static const std::string uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    // Numeric digits
    static const std::string numbers = "0123456789";
    // Common symbol characters
    static const std::string symbols = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";
}