#include <string>
#include "../include/Charsets.hpp"
#include <cmath>

namespace EntropyUtils {

    //password entropy calculator
    double calculateEntropy(const std::string& password){

        //predefine
        auto ensureCharSet = [&](const std::string& charset) {
            return password.find_first_of(charset) != std::string::npos;
        };
        
        //calculate range
        int range = 0;
        if(ensureCharSet(CharSets::lowercase)) range += CharSets::lowercase.length();
        if(ensureCharSet(CharSets::uppercase)) range += CharSets::uppercase.length();
        if(ensureCharSet(CharSets::numbers)) range += CharSets::numbers.length();
        if(ensureCharSet(CharSets::symbols)) range += CharSets::symbols.length();

        if (range == 0) return 0.0;

        //calculate entropy and return
        return password.length() * std::log2(range);
    }


    // Function to determine the security level based on entropy
    int entropyLevel(const double entropy) {
        if (entropy < 28) return 1; // Very Low
        else if (entropy < 56) return 2; // Low
        else if (entropy < 78) return 3; // Medium
        else if (entropy < 128) return 4; // High
        else return 5; // Very High
    }
    int entropyLevel(const std::string& password) {
        double entropy = calculateEntropy(password);
        return entropyLevel(entropy);
    }


    // Function to validate a password against a set of rules
    bool validatePassword(const std::string& password){
        return false; //future implementation
    }

}