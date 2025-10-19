#include <string>

namespace EntropyUtils {

    // Function to calculate the entropy of a password
    double calculateEntropy(const std::string& password);

    // Function to determine the security level based on entropy
    int entropyLevel(const double entropy);

    // Function to validate a password against a set of rules
    bool validatePassword(const std::string& password);

} // namespace EntropyUtils