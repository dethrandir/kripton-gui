#include "../include/KriptonCore.hpp"
#include <sodium.h>
#include <stdexcept>
#include "../include/Charsets.hpp"
#include "../include/PasswordUtils.hpp"
#include "../include/SecurityUtils.hpp"
#include "../include/EntropyUtils.hpp"

namespace KriptonCore {

namespace {
    // Static guard for sodium_init
    void ensureSodiumInitialized() {
        static bool initialized = (sodium_init() >= 0);
        if (!initialized) {
            throw std::runtime_error("libsodium initialization failed!");
        }
    }
}

std::string KriptonCore::generatePassword(size_t length, const std::string& charset) {
    ensureSodiumInitialized();
    if (length == 0 || charset.empty()) {
        throw std::invalid_argument("Length must be greater than 0 and charset must not be empty.");
    }

    Preferences preferences;
    preferences.passwordLength = length;
    preferences.enableLowercase = charset.find(CharSets::lowercase) != std::string::npos;
    preferences.enableUppercase = charset.find(CharSets::uppercase) != std::string::npos;
    preferences.enableNumbers = charset.find(CharSets::numbers) != std::string::npos;
    preferences.enableSymbols = charset.find(CharSets::symbols) != std::string::npos;

    return PasswordUtils::generatePassword(preferences);
}

std::string KriptonCore::generatePassword(Preferences& preferences) {
    ensureSodiumInitialized();
    return PasswordUtils::generatePassword(preferences);
}

std::string KriptonCore::generateRawString(size_t length) {
    ensureSodiumInitialized();
    return PasswordUtils::generateRawString(length);
}


double KriptonCore::calculateEntropy(const std::string& password) {
    ensureSodiumInitialized();
    return EntropyUtils::calculateEntropy(password);

}

int KriptonCore::calculateEntropySecurityLevel(const double entropy) {
    ensureSodiumInitialized();
    return EntropyUtils::entropyLevel(entropy);
}

int KriptonCore::calculateEntropySecurityLevel(const std::string& password) {
    ensureSodiumInitialized();
    double entropy = EntropyUtils::calculateEntropy(password);
    return EntropyUtils::entropyLevel(entropy);

}

void KriptonCore::secureErase(std::string& str) {
    ensureSodiumInitialized();
    SecurityUtils::secure_erase(str);
    str.clear(); // Clear the string after secure erase
}

}