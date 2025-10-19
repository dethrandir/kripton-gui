// include/PasswordUtils.h
#pragma once

#include <string>
#include "../include/Charsets.hpp"
#include "../include/KriptonCore.hpp"
#include <vector>

namespace PasswordUtils {

    using Preferences = KriptonCore::KriptonCore::Preferences;

    std::string createSelectedCharsets(const Preferences& preferences);
    int calculatePartCount(int length);


    std::vector<std::string> createSubPasswords(int length, int partCount, const std::string& usedCharacters);
    std::vector<int> randomizeSubPasswordPartsLengths(int length, int partCount);
    std::string randomlyCutStringToLength(const std::string& str, int length);
    std::vector<std::string> cutSubPasswordsToSubLengths(const std::vector<std::string>& subPasswords, const std::vector<int>& lengths);
    std::string mergeSubPasswords(const std::vector<std::string>& subPasswords);
    std::string shufflePassword(const std::string& password);
    std::string hyperShufflePassword(const std::string& password, int length);
    void enforceCharacterSets(std::string& password, const Preferences& preferences);


    std::string randomPasswordGenerator(int length, const std::string& usedCharacters);
    std::string generatePassword(const Preferences& preferences);

    std::string generateRawString(size_t length);
}
