#include "../include/KriptonCore.hpp"
#include <iostream>


int main(int argc, char* argv[]) {

    
    // Preferences struct test
    KriptonCore::KriptonCore::Preferences preferences;
    preferences.enableLowercase = true;
    preferences.enableUppercase = true;
    preferences.enableNumbers = true;
    preferences.enableSymbols = true;
    preferences.enforceSelectedCharsets = true;
    preferences.passwordLength = argv[1] ? std::stoul(argv[1]) : 12; // Default to 12 if no argument is provided

    // Test: generatePassword(Preferences&)
    std::string password1 = KriptonCore::KriptonCore::generatePassword(preferences);
    std::cout << "Generated Password (Preferences): " << password1 << std::endl;
    std::cout << "Password Length: " << password1.length() << std::endl;





    // Uncomment the following lines to test other functionalities
    /*

    // Test: generatePassword(size_t, const std::string&)
    std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*";
    std::string password2 = KriptonCore::KriptonCore::generatePassword(16, charset);
    std::cout << "Generated Password (length+charset): " << password2 << std::endl;

    // Test: generateRawString(size_t)
    std::string raw = KriptonCore::KriptonCore::generateRawString(20);
    std::cout << "Raw String: " << raw << std::endl;

    // Test: calculateEntropy(const std::string&)
    double entropy1 = KriptonCore::KriptonCore::calculateEntropy(password1);
    double entropy2 = KriptonCore::KriptonCore::calculateEntropy(password2);
    std::cout << "Entropy (password1): " << entropy1 << std::endl;
    std::cout << "Entropy (password2): " << entropy2 << std::endl;

    // Test: calculateEntropySecurityLevel(const std::string&)
    int level1 = KriptonCore::KriptonCore::calculateEntropySecurityLevel(password1);
    int level2 = KriptonCore::KriptonCore::calculateEntropySecurityLevel(password2);
    std::cout << "Security Level (password1): " << level1 << std::endl;
    std::cout << "Security Level (password2): " << level2 << std::endl;

    // Test: calculateEntropySecurityLevel(const double)
    int level1_from_entropy = KriptonCore::KriptonCore::calculateEntropySecurityLevel(entropy1);
    std::cout << "Security Level (from entropy1): " << level1_from_entropy << std::endl;

    // Test: secureErase(std::string&)
    KriptonCore::KriptonCore::secureErase(password1);
    std::cout << "Password1 after secureErase: '" << password1 << "' (should be empty)" << std::endl;

    */

    return 0;
}