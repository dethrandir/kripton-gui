# KriptonGui Password Generator

![KriptonGui Interface](https://github.com/dethrandir23/kripton-gui/blob/main/assets/screenshot.png?raw=true)

**KriptonGui** is a modern, cross-platform, and secure password generator built with Qt6/QML, powered by the [`kripton-core`](https://github.com/dethrandir/collection-of-libraries/tree/main/libs/kripton-core) library. It provides a user-friendly interface to generate high-entropy passwords with ease.

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)
[![GitHub stars](https://img.shields.io/github/stars/dethrandir23/kripton-gui.svg?style=social&label=Star)](https://github.com/dethrandir23/kripton-gui)

---

![Demo](assets/demo.gif)

## ✨ Features

* **Adjustable Password Length:** Create passwords between 4 and 250 characters.
* **Advanced Character Set Selection:**
    * Lowercase letters (`a-z`)
    * Uppercase letters (`A-Z`)
    * Numbers (`0-9`)
    * Symbols (`!@#$%^&*...`)
* **Instant Entropy Calculation:** Instantly see the security level (in bits) of every generated password.
* **Visual Strength Indicator:** Easily understand your password's strength with color codes ranging from "Very Low" to "Very High".
* **Fun "Slot Machine" Animation:** Watch characters lock into place with a delightful animation when generating a new password.
* **One-Click Copy:** Securely copy the generated password to your clipboard.
* **Modern and Clean UI:** A sleek and intuitive user experience developed with Qt Quick Controls and Material Design.
* **Cross-Platform Support:** Works seamlessly on Linux, Windows, and macOS.

---

## 🚀 Installation

You don't need to build KriptonGui from source. Pre-compiled packages for various operating systems are available on the [**Releases**](https://github.com/dethrandir23/kripton-gui/releases) page.

For example, you can download the `.rpm` package for Fedora or other RPM-based Linux distributions and install it directly.

---

## 🔧 Building from Source

If you prefer to compile the project yourself, follow the steps below.

### Prerequisites

* **Qt 6** (`>= 6.5`) (with `qtbase` and `qtdeclarative` modules)
* **CMake** (`>= 3.16`)
* A **C++17** compatible compiler (GCC, Clang, MSVC)
* **Git**

**For Fedora-based distributions:**
```bash
sudo dnf install qt6-qtbase-devel qt6-qtdeclarative-devel cmake g++ git
```

**For Debian/Ubuntu-based distributions:**
```bash
sudo apt-get install qt6-base-dev qt6-declarative-dev cmake g++ git
```

### Build Steps

1.  **Clone the repository:**
    It's important to use the `--recursive` flag, as `kripton-core` is included as a submodule.

    ```bash
    git clone --recursive [https://github.com/dethrandir23/kripton-gui.git](https://github.com/dethrandir23/kripton-gui.git)
    cd kripton-gui
    ```

2.  **Configure the project with CMake:**

    ```bash
    mkdir build && cd build
    cmake ..
    ```

3.  **Build the project:**

    ```bash
    cmake --build .
    ```
    or
    ```bash
    make
    ```

4.  **Run the application:**
    Once the build is complete, the executable will be in the `build` directory.

    ```bash
    ./appKriptonGui
    ```

---

## 📦 Packaging

The project can be easily packaged into an RPM file using CPack. After completing the build steps, run the following command in the `build` directory:

```bash
cpack -G RPM
```

This will create a `.rpm` package that you can install on your system.

---

## 📜 License

This project is licensed under the **GNU General Public License v3.0**. See the `LICENSE` file for more details.

---

## 📬 Contact

Bekir Efe Öztürk - [efeoztrk23@proton.me](mailto:efeoztrk23@proton.me)

Project Link: [https://github.com/dethrandir23/kripton-gui](https://github.com/dethrandir23/kripton-gui)
