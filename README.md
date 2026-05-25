# Cryptography Application

A comprehensive C++ application for encryption, decryption, and digital signatures with a modern GUI interface.

## Features

### Encryption & Decryption
- **AES-256**: Advanced Encryption Standard with 256-bit keys
- **Blowfish**: Fast symmetric block cipher
- **RSA**: Asymmetric encryption for secure key exchange
- File encryption/decryption with secure storage
- Random key generation

### Hashing Algorithms
- **MD5**: Fast hash function (legacy support)
- **SHA-256**: Secure hash algorithm (recommended)
- **SHA-512**: Extended secure hash algorithm
- Hash verification

### Digital Signatures
- RSA-based digital signatures
- Sign data with private keys
- Verify signatures with public keys
- Automatic key pair generation
- SHA-256 based signing

### Secure Storage
- Password-based file encryption
- PBKDF2 key derivation
- Secure memory wiping
- Salt-based encryption

## Technologies Used

- **C++17**: Modern C++ standard
- **OpenSSL**: Cryptographic library
- **Qt5**: GUI framework
- **Boost**: Data structures and utilities
- **CMake**: Build system

## Project Structure

```
CryptographyApplication/
├── CMakeLists.txt              # Build configuration
├── include/
│   ├── crypto/
│   │   ├── encryption.h        # Encryption algorithms
│   │   ├── hashing.h           # Hashing algorithms
│   │   ├── digital_signature.h # Digital signature operations
│   │   └── secure_storage.h    # Secure file storage
│   └── gui/
│       ├── main_window.h       # Main application window
│       ├── encryption_widget.h # Encryption UI
│       ├── decryption_widget.h # Decryption UI
│       └── signature_widget.h  # Digital signature UI
├── src/
│   ├── crypto/
│   │   ├── encryption.cpp
│   │   ├── hashing.cpp
│   │   ├── digital_signature.cpp
│   │   └── secure_storage.cpp
│   ├── gui/
│   │   ├── main_window.cpp
│   │   ├── encryption_widget.cpp
│   │   ├── decryption_widget.cpp
│   │   └── signature_widget.cpp
│   └── main.cpp                # Application entry point
├── README.md                   # This file
└── USAGE.md                    # Detailed usage guide
```

## Installation

### Prerequisites

- C++17 compatible compiler (GCC, Clang, MSVC)
- CMake 3.16 or higher
- OpenSSL development libraries
- Qt5 development libraries
- Boost libraries

### Ubuntu/Debian

```bash
sudo apt-get install build-essential cmake
sudo apt-get install libssl-dev
sudo apt-get install qt5-qmake qt5-default libqt5core5a libqt5gui5 libqt5widgets5
sudo apt-get install libboost-all-dev
```

### macOS

```bash
brew install cmake openssl qt5 boost
```

### Windows

- Install Visual Studio 2019 or later
- Install OpenSSL (https://slproweb.com/products/Win32OpenSSL.html)
- Install Qt5 (https://www.qt.io/download)
- Install Boost (https://www.boost.org/)

## Building

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Running

```bash
./CryptographyApp
```

## Usage

### Encryption Tab

1. Select an encryption algorithm (AES-256, Blowfish, or RSA)
2. Enter or generate an encryption key
3. Enter the plaintext to encrypt
4. Click "Encrypt"
5. Copy the ciphertext or save it to a file

### Decryption Tab

1. Select the same algorithm used for encryption
2. Enter the decryption key
3. Enter or load the ciphertext
4. Click "Decrypt"
5. View the plaintext or save it to a file

### Digital Signatures Tab

1. Generate a key pair or select existing keys
2. Enter data to sign
3. Click "Sign Data" to create a signature
4. Share the data and signature with others
5. Use "Verify Signature" to verify authenticity

## API Usage

### Encryption

```cpp
#include "crypto/encryption.h"

// AES Encryption
std::string ciphertext = crypto::Encryption::encryptAES(plaintext, key);
std::string plaintext = crypto::Encryption::decryptAES(ciphertext, key);

// RSA Encryption
std::string ciphertext = crypto::Encryption::encryptRSA(plaintext, publicKeyPath);
std::string plaintext = crypto::Encryption::decryptRSA(ciphertext, privateKeyPath);

// Generate RSA key pair
crypto::Encryption::generateRSAKeyPair(publicKeyPath, privateKeyPath, 2048);
```

### Hashing

```cpp
#include "crypto/hashing.h"

// Hash data
std::string hash = crypto::Hashing::hashSHA256(data);

// Verify hash
bool isValid = crypto::Hashing::verifyHash(data, hash, "SHA256");
```

### Digital Signatures

```cpp
#include "crypto/digital_signature.h"

// Sign data
std::string signature = crypto::DigitalSignature::signData(data, privateKeyPath);

// Verify signature
bool isValid = crypto::DigitalSignature::verifySignature(data, signature, publicKeyPath);

// Generate key pair
crypto::DigitalSignature::generateSignatureKeyPair(publicKeyPath, privateKeyPath, 2048);
```

### Secure Storage

```cpp
#include "crypto/secure_storage.h"

// Encrypt and save file
crypto::SecureStorage::encryptAndSaveFile(inputPath, outputPath, password);

// Load and decrypt file
crypto::SecureStorage::loadAndDecryptFile(inputPath, outputPath, password);

// Derive key from password
std::string key = crypto::SecureStorage::deriveKeyFromPassword(password, salt);
```

## Security Considerations

1. **Key Management**: Store private keys securely and never share them
2. **Password Strength**: Use strong passwords for file encryption
3. **Algorithm Selection**: 
   - Use AES-256 for symmetric encryption
   - Use RSA for asymmetric encryption
   - Use SHA-256 for hashing
4. **Memory Security**: The library uses secure memory wiping for sensitive data
5. **Random Number Generation**: Uses OpenSSL's cryptographically secure PRNG

## Performance

- AES-256: ~100 MB/s on modern hardware
- RSA-2048: ~1-5 ms per operation
- SHA-256: ~500 MB/s on modern hardware
- Blowfish: ~200 MB/s on modern hardware

## Limitations

- RSA encryption is limited to key size minus padding (typically ~190 bytes for 2048-bit keys)
- For large data, use hybrid encryption (RSA for key exchange, AES for data)
- GUI is single-threaded; long operations may freeze the interface

## Future Enhancements

- [ ] Elliptic Curve Cryptography (ECC)
- [ ] ECDSA digital signatures
- [ ] Hybrid encryption support
- [ ] Batch file processing
- [ ] Key management interface
- [ ] Certificate support
- [ ] Multi-threaded operations
- [ ] Hardware acceleration support

## License

This project is provided as-is for educational and commercial use.

## Contributing

Contributions are welcome. Please ensure:
- Code follows C++17 standards
- All functions are properly documented
- Security best practices are followed
- Changes are tested thoroughly

## Support

For issues, questions, or suggestions, please refer to the USAGE.md file or contact the development team.

## References

- [OpenSSL Documentation](https://www.openssl.org/docs/)
- [Qt5 Documentation](https://doc.qt.io/qt-5/)
- [NIST Cryptographic Standards](https://csrc.nist.gov/)
- [OWASP Cryptographic Storage Cheat Sheet](https://cheatsheetseries.owasp.org/cheatsheets/Cryptographic_Storage_Cheat_Sheet.html)
