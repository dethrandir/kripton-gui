// src/PasswordUtils.cpp
#include <sodium.h>
#include "../include/PasswordUtils.hpp"
#include <cmath>
#include <algorithm>
#include <vector>
#include <iostream>
#include <cstring>
#include <sstream>
#include <array>
#include "../include/Charsets.hpp"
#include "../include/KriptonCore.hpp"

namespace PasswordUtils {

using Preferences = KriptonCore::KriptonCore::Preferences;

    //custom sodium urbg
    struct SodiumURBG {
            using result_type = uint32_t;
            static constexpr result_type min() { return 0; }
            static constexpr result_type max() { return UINT32_MAX; }

            result_type operator()() const {
                uint32_t num;
                randombytes_buf(&num, sizeof(num));
                return num;
            }
    };

    std::string createSelectedCharsets(const Preferences& preferences) {
        //spaces for generation
        std::string usedCharacters = "";

        //add selected character sets.
        if (preferences.enableLowercase) usedCharacters += CharSets::lowercase;
        if (preferences.enableUppercase) usedCharacters += CharSets::uppercase;
        if (preferences.enableNumbers) usedCharacters += CharSets::numbers;
        if (preferences.enableSymbols) usedCharacters += CharSets::symbols;

        //prohibit it if no character set selected.
        if (usedCharacters.empty()) {
            throw std::invalid_argument("No character types selected in Preferences.");
        }

        return usedCharacters;
    }

    int calculatePartCount(int length){
        // Use constants from Limits
        int partCount = std::max(int(ceil(double(length) / 4)), 4); // Ensure at least 4 parts
        return partCount;
    }

    std::vector<std::string> createSubPasswords(int length, int partCount, const std::string& usedCharacters) {
        std::vector<std::string> subPasswords;

        for (int i = 0; i < partCount; ++i) {
            std::string subPassword;

            for (int j = 0; j < length; ++j) {
                subPassword += usedCharacters[randombytes_uniform(usedCharacters.length())];
            }

            subPasswords.push_back(subPassword);
        }

        return subPasswords;
    }


    std::vector<int> randomizeSubPasswordPartsLengths(int length, int partCount) {
        std::vector<int> lengths(partCount, 1);
        int remaining = length - partCount;
        for (int i = 0; i < remaining; ++i) {
            int index = randombytes_uniform(partCount);
            lengths[index]++;
        }
        return lengths;
    }

    std::string randomlyCutStringToLength(const std::string& str, int length){

        if (length > str.length()) return str; // If length is greater than string length, return the whole string

        std::string result;

        for(int i = 0; i < length; ++i) {
            int randomIndex = randombytes_uniform(str.length());
            result += str[randomIndex];
        }
        return result;
    }


    std::vector<std::string> cutSubPasswordsToSubLengths(const std::vector<std::string>& subPasswords, const std::vector<int>& lengths) {
        std::vector<std::string> finalSubPasswords;

        for (size_t i = 0; i < subPasswords.size(); ++i) {
            if (lengths[i] > subPasswords[i].length()) {
                finalSubPasswords.push_back(subPasswords[i]); // If length is greater than string length, return the whole string
            } else {
                finalSubPasswords.push_back(randomlyCutStringToLength(subPasswords[i], lengths[i]));
            }
        }

        return finalSubPasswords;
    }

    std::string mergeSubPasswords(const std::vector<std::string>& subPasswords) {
        std::string mergedPassword;

        for (const auto& subPassword : subPasswords) {
            mergedPassword += subPassword;
        }

        return mergedPassword;
    }

    std::string shufflePassword(const std::string& password) {
        SodiumURBG rng;
        std::string shuffledPassword = password;
        std::shuffle(shuffledPassword.begin(), shuffledPassword.end(), rng);
        return shuffledPassword;
    }

    std::string hyperShufflePassword(const std::string& password, int times) {
        SodiumURBG rng;
        std::string shuffledPassword = password;

        // Shuffle the password multiple times for better randomness
        for (int i = 0; i < times; ++i) {
            shuffledPassword = shufflePassword(shuffledPassword);
        }

        return shuffledPassword;
    }

    void enforceCharacterSets(std::string& password, const Preferences& preferences) {
            std::vector<int> positions;
            for (int i = 0; i < password.length(); ++i) positions.push_back(i);

            SodiumURBG rng;

            // Karakter seti garantisi için pozisyonlar arasından rastgele seçim yapacağız
            auto getRandomPosition = [&]() -> int {
                std::uniform_int_distribution<> dist(0, positions.size() - 1);
                int idx = dist(rng);
                int pos = positions[idx];
                positions.erase(positions.begin() + idx);
                return pos;
            };

            auto ensureCharSet = [&](const std::string& charset) {
                if (password.find_first_of(charset) == std::string::npos) {
                    int pos = getRandomPosition();
                    password[pos] = charset[randombytes_uniform(charset.length())];
                }
            };

            if (preferences.enableLowercase) ensureCharSet(CharSets::lowercase);
            if (preferences.enableUppercase) ensureCharSet(CharSets::uppercase);
            if (preferences.enableNumbers) ensureCharSet(CharSets::numbers);
            if (preferences.enableSymbols) ensureCharSet(CharSets::symbols);
    }

    // DEBUG:
    /*
    std::string randomPasswordGenerator_debug(int length, const std::string& usedCharacters) {
        std::cout << "[DEBUG] randomPasswordGenerator called with length=" << length << ", usedCharacters.size()=" << usedCharacters.size() << std::endl;
        if (length <= 0) {
            std::cout << "[ERROR] Invalid length: " << length << std::endl;
            return "";
        }
        if (usedCharacters.empty()) {
            std::cout << "[ERROR] usedCharacters is empty!" << std::endl;
            return "";
        }

        int partCount = calculatePartCount(length);
        std::cout << "[DEBUG] partCount=" << partCount << std::endl;
        std::vector<std::string> subPasswords = createSubPasswords(length, partCount, usedCharacters);

        int totalSubLength = 0;
        for (const auto& subPassword : subPasswords) {
            totalSubLength += subPassword.length();
        }
        std::cout << "[DEBUG] totalSubLength=" << totalSubLength << std::endl;

        std::vector<int> subLengths = randomizeSubPasswordPartsLengths(length, partCount);
        std::cout << "[DEBUG] subLengths: ";
        for (auto l : subLengths) std::cout << l << " ";
        std::cout << std::endl;

        std::vector<std::string> finalSubPasswords = cutSubPasswordsToSubLengths(subPasswords, subLengths);
        int totalFinalSubLength = 0;
        for (const auto& subPassword : finalSubPasswords) {
            totalFinalSubLength += subPassword.length();
        }
        std::cout << "[DEBUG] totalFinalSubLength=" << totalFinalSubLength << std::endl;

        std::string mergedPassword = mergeSubPasswords(finalSubPasswords);
        std::cout << "[DEBUG] mergedPassword.length()=" << mergedPassword.length() << std::endl;

        std::string shuffledPassword = shufflePassword(mergedPassword);
        std::cout << "[DEBUG] shuffledPassword.length()=" << shuffledPassword.length() << std::endl;

        return shuffledPassword;
    }
    */

    // Main password generation function
    std::string randomPasswordGenerator(int length, const std::string& usedCharacters) {
        if (length <= 0 || usedCharacters.empty()) {
            return "";
        }
        int partCount = calculatePartCount(length);
        std::vector<std::string> subPasswords = createSubPasswords(length, partCount, usedCharacters);
        std::vector<int> subLengths = randomizeSubPasswordPartsLengths(length, partCount);
        std::vector<std::string> finalSubPasswords = cutSubPasswordsToSubLengths(subPasswords, subLengths);
        std::string mergedPassword = mergeSubPasswords(finalSubPasswords);
        std::string shuffledPassword = shufflePassword(mergedPassword);
        return shuffledPassword;
    }

    std::string generatePassword(const Preferences& preferences) {
        // Create the selected character sets based on user preferences
        std::string usedCharacters = createSelectedCharsets(preferences);
        
        // If no character set is selected, return an empty string
        if (usedCharacters.empty()) {
            return "";
        }

        // Generate the password using the selected character sets
        std::string generatedPassword = randomPasswordGenerator(preferences.passwordLength, usedCharacters);
        // If enforcing selected character sets, ensure at least one character from each set is included
        if (preferences.enforceSelectedCharsets) {
            enforceCharacterSets(generatedPassword, preferences);
        }

        // Shuffle the final password for additional randomness
        std::string finalPassword = hyperShufflePassword(generatedPassword, 10);

        return finalPassword;
    }

    std::string generateRawString(size_t length) {
        std::string result;
        std::string charset = CharSets::lowercase + CharSets::uppercase + CharSets::numbers + CharSets::symbols;

        // Generate a pure string of the specified length
        for (size_t i = 0; i < length; ++i) {
            char c = charset[randombytes_uniform(charset.length())];
            result += c;
        }

        return result;
    }
}