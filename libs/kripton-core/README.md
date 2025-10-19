
![C++](https://img.shields.io/badge/code-C++-blue.svg)

# Kripton Core

> Core engine behind kripton-cli — now modular, testable, and reusable.

---

Kripton Core is a modern C++ library for secure password generation, entropy calculation, and password policy enforcement. It is designed to be simple, robust, and easy to integrate into your own C++ projects. Kripton Core uses [libsodium](https://libsodium.gitbook.io/doc/) for cryptographic operations, ensuring strong randomness and security.

- **Modular:** Use only what you need.
- **Testable:** Clean API, easy to unit test.
- **Reusable:** Integrate into CLI, GUI, or server projects.

## Features

- Secure password generation with customizable policies
- Entropy calculation and security level scoring
- Secure memory erasure
- Simple, modern C++ API

---

## Installation

1. **Add kripton-core to your project:**
   - Copy the `include/` and `src/` folders into your project.
   - Link with [libsodium](https://libsodium.gitbook.io/doc/installation) (`-lsodium`).

2. **Include the header:**
   ```cpp
   #include "KriptonCore.hpp"
   ```

---

## Quick Start

```cpp
#include <iostream>
#include "KriptonCore.hpp"

int main() {
    // Quick password generation (all charsets)
    std::string password = KriptonCore::KriptonCore::generatePassword(16, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*");
    std::cout << "Generated password: " << password << std::endl;

    // Custom preferences
    KriptonCore::KriptonCore::Preferences prefs;
    prefs.passwordLength = 20;
    prefs.enableLowercase = true;
    prefs.enableUppercase = false;
    prefs.enableNumbers = true;
    prefs.enableSymbols = false;
    prefs.enforceSelectedCharsets = true;
    std::string custom = KriptonCore::KriptonCore::generatePassword(prefs);
    std::cout << "Custom password: " << custom << std::endl;

    // Entropy calculation
    double entropy = KriptonCore::KriptonCore::calculateEntropy(password);
    std::cout << "Entropy: " << entropy << std::endl;
    int level = KriptonCore::KriptonCore::calculateEntropySecurityLevel(password);
    std::cout << "Security level: " << level << std::endl;

    // Secure erase
    KriptonCore::KriptonCore::secureErase(password);
}
```

---

## API Reference

### `struct KriptonCore::Preferences`
Password generation options:
- `bool enableLowercase` — Use lowercase letters (default: true)
- `bool enableUppercase` — Use uppercase letters (default: true)
- `bool enableNumbers` — Use digits (default: true)
- `bool enableSymbols` — Use symbols (default: true)
- `bool enforceSelectedCharsets` — Ensure at least one character from each selected set (default: false)
- `size_t passwordLength` — Desired password length

---

### `static std::string KriptonCore::generatePassword(size_t length, const std::string& charset)`
Generate a secure password of given length using the provided character set.
- **Throws:** `std::invalid_argument` if length is 0 or charset is empty.

### `static std::string KriptonCore::generatePassword(Preferences& preferences)`
Generate a secure password using a `Preferences` struct for fine-grained control.

### `static std::string KriptonCore::generateRawString(size_t length)`
Generate a random string using all available character sets.

### `static double KriptonCore::calculateEntropy(const std::string& password)`
Calculate the entropy (bit strength) of a password.

### `static int KriptonCore::calculateEntropySecurityLevel(const std::string& password)`
Get security level (1-5) from password string.

### `static int KriptonCore::calculateEntropySecurityLevel(const double entropy)`
Get security level (1-5) from entropy value.

### `static void KriptonCore::secureErase(std::string& str)`
Securely erase a string from memory.

---

## Password Security Levels

| Level | Entropy (bits) | Description   |
|-------|----------------|---------------|
| 1     | < 28           | Very Low      |
| 2     | < 56           | Low           |
| 3     | < 78           | Medium        |
| 4     | < 128          | High          |
| 5     | >= 128         | Very High     |

---

## License

MIT License — see [LICENSE](LICENSE)

---

## Links
- [kripton-cli (CLI tool)](https://github.com/dethrandir23/kripton-cli)
- [libsodium documentation](https://libsodium.gitbook.io/doc/)

---

## Contributing
Pull requests and suggestions are welcome!
