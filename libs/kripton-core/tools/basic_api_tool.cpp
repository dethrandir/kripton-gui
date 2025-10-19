#include "../include/KriptonCore.hpp"
#include <iostream>
#include <string>

int main(int argc, char** argv) {

    KriptonCore::KriptonCore::Preferences preferences;

    preferences.passwordLength = std::stoi(argv[1]);
    
    if(std::string(argv[2]) == "y") {
        preferences.enableLowercase = true;
    } else {
        preferences.enableLowercase = false;
    }

    if(std::string(argv[3]) == "y") {
        preferences.enableUppercase = true;
    } else {
        preferences.enableUppercase = false;
    }

    if(std::string(argv[4]) == "y") {
        preferences.enableNumbers = true;
    } else {
        preferences.enableNumbers = false;
    }

    if(std::string(argv[5]) == "y") {
        preferences.enableSymbols = true;
    } else {
        preferences.enableSymbols = false;
    }

    preferences.enforceSelectedCharsets = true;

    std::string pw = KriptonCore::KriptonCore::generatePassword(preferences); 
    std::cout << "PW:" << pw << std::endl;
    std::cout << "E:" << KriptonCore::KriptonCore::calculateEntropy(pw) << std::endl;

    return 0;
}