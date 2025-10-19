#include "KriptonCore.hpp"
#include <iostream>


int main() {
    // Example usage of the KriptonCore library
    KriptonCore::KriptonCore::Preferences preferences;
    preferences.enableLowercase = true;
    preferences.enableUppercase = true;
    preferences.enableNumbers = true;
    preferences.enableSymbols = true;
    preferences.enforceSelectedCharsets = true;
    preferences.passwordLength = 12;

    std::string password = KriptonCore::KriptonCore::generatePassword(preferences);
    std::cout << "Generated Password: " << password << std::endl;

    double entropy = KriptonCore::KriptonCore::calculateEntropy(password);
    std::cout << "Password Entropy: " << entropy << std::endl;

    int securityLevel = KriptonCore::KriptonCore::calculateEntropySecurityLevel(password);
    std::cout << "Security Level: " << securityLevel << std::endl;

    return 0;
}