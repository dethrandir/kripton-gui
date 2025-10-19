/*
    Kripton API

    Kripton is a C++ library that provides tools and utilities for password management,
    including password generation, entropy calculation, and character set selection.
    It helps users create secure passwords and manage password-related tasks efficiently.

    The library also provides secure memory handling features, such as safe allocation and deallocation,
    as well as utilities for cryptographic operations.

    Kripton uses libsodium for cryptographic functions, ensuring strong and reliable password generation and entropy calculations.
    It is designed to be easy to integrate into C++ projects and provides a comprehensive set of features for password security.
    [libsodium] https://libsodium.gitbook.io/doc/

    Note: This project is a library, not a standalone application.
    For a command-line interface, please check the Kripton CLI project:
    [kripton-cli] https://github.com/dethrandir23/kripton-cli

    This library is licensed under the MIT License.
    [MIT License] https://mit-license.org/
*/

#pragma once

#include <string>

namespace KriptonCore {

/**
 * @brief Main API class for Kripton password library. All functions are static and the class cannot be instantiated.
 */
class KriptonCore {

public:
    /**
     * @brief Preferences for password generation.
     *
     * Set the desired character types and options for password generation.
     */
    struct Preferences{
        bool enableLowercase = true; ///< Include lowercase letters (a-z)
        bool enableUppercase = true; ///< Include uppercase letters (A-Z)
        bool enableNumbers = true;   ///< Include numbers (0-9)
        bool enableSymbols = true;   ///< Include symbols (e.g. !@#$)
        bool enforceSelectedCharsets = false; ///< Ensure at least one character from each selected set
        size_t passwordLength;       ///< Desired password length
    };

    KriptonCore() = delete; // Prevent instantiation of this class

    /**
     * @brief Generate a secure password with given length and charset.
     * @param length Desired password length
     * @param charset String containing all allowed characters
     * @return Generated password as std::string
     * @throws std::invalid_argument if length is 0 or charset is empty
     */
    static std::string generatePassword(size_t length, const std::string& charset);

    /**
     * @brief Generate a secure password using Preferences struct.
     * @param preferences Password generation preferences (see struct above)
     * @return Generated password as std::string
     */
    static std::string generatePassword(Preferences& preferences);

    /**
     * @brief Generate a random string using all available character sets.
     * @param length Desired string length
     * @return Random string as std::string
     */
    static std::string generateRawString(size_t length);

    /**
     * @brief Calculate the entropy (bit strength) of a password.
     * @param password Password to analyze
     * @return Entropy value (double)
     */
    static double calculateEntropy(const std::string& password);

    /**
     * @brief Get security level (1-5) from password string.
     * @param password Password to analyze
     * @return Security level (1: very low, 5: very high)
     */
    static int calculateEntropySecurityLevel(const std::string& password);

    /**
     * @brief Get security level (1-5) from entropy value.
     * @param entropy Entropy value
     * @return Security level (1: very low, 5: very high)
     */
    static int calculateEntropySecurityLevel(const double entropy);

    /**
     * @brief Securely erase a string from memory.
     * @param str String to erase (will be cleared after)
     */
    static void secureErase(std::string& str);

};

}