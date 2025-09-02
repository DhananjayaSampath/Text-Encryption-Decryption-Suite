# 🔐 Text Encryption & Decryption Suite  

A **C++ GUI application** built with **Qt** that provides text encryption and decryption using classic cipher algorithms.  
This project was developed as part of a **university Object-Oriented Programming (OOP) assignment**.  

---

## ✨ Features
- Modern GUI built with **Qt Widgets**  
- Supports multiple classical ciphers:
  - Caesar Cipher  
  - Atbash Cipher  
  - Substitution Cipher  
  - Vigenère Cipher  
  - XOR Cipher  
  - Columnar Transposition Cipher  
- File handling (save and load text files)  
- Demonstrates **inheritance, polymorphism, and modular design**  
- Cross-platform (Windows, Linux, macOS)  

🎓 Educational Value

This project demonstrates how classic cryptographic algorithms can be implemented in C++ and integrated into a GUI-based application.
It also showcases OOP principles such as:

  -Class hierarchy for different ciphers
  
  -Polymorphism via a common Cipher interface
  
  -File handling and modular project structure

---

## ⚡ Getting Started

### ✅ Prerequisites
- [CMake](https://cmake.org/)  
- [Qt5/Qt6](https://www.qt.io/)  
- C++17 compatible compiler (GCC, Clang, MSVC)  

### 🔨 Build Instructions
```bash
# Clone the repository
git clone https://github.com/your-username/Text-Encryption-Decryption-Suite.git
cd Text-Encryption-Decryption-Suite

# Create build folder
mkdir build && cd build

# Run CMake
cmake ..

# Compile
make

# Run the app
./TextEncryptionSuite

