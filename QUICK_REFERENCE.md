# Cryptography Application - Quick Reference

## Installation (30 seconds)

### Linux/macOS
```bash
./build.sh
cd build && ./CryptographyApp
```

### Windows
```cmd
build.bat
cd build && CryptographyApp.exe
```

## GUI Usage

### Encryption Tab
```
1. Algorithm: Select AES-256, Blowfish, or RSA
2. Key: Enter key or click "Generate Key"
3. Plaintext: Enter text to encrypt
4. Click "Encrypt"
5. Copy ciphertext or save
```

### Decryption Tab
```
1. Algorithm: Select same as encryption
2. Key: Enter decryption key
3. Ciphertext: Paste or load from file
4. Click "Decrypt"
5. View plaintext or save to file
```

### Digital Signatures Tab
```
1. Generate: Click "Generate Key Pair"
2. Sign: Enter data, click "Sign Data"
3. Verify: Enter data + signature, click "Verify"
4. Result: Shows ✓ VALID or ✗ INVALID
```

## API Quick Start

### Encryption
```cpp
#include "crypto/encryption.h"

// Generate key
std::string key = crypto::Encryption::generateRandomKey(32);

// Encrypt
std::string cipher = crypto::Encryption::encryptAES(plaintext, key);

// Decrypt
std::string plain = crypto::Encryption::decryptAES(cipher, key);
```

### Hashing
```cpp
#include "crypto/hashing.h"

// Hash
std::string hash = crypto::Hashing::hashSHA256(data);

// Verify
bool valid = crypto::Hashing::verifyHash(data, hash, "SHA256");
```

### Digital Signatures
```cpp
#include "crypto/digital_signature.h"

// Generate keys
crypto::DigitalSignature::generateSignatureKeyPair(
    "public.pem", "private.pem"
);

// Sign
std::string sig = crypto::DigitalSignature::signData(data, "private.pem");

// Verify
bool valid = crypto::DigitalSignature::verifySignature(
    data, sig, "public.pem"
);
```

### Secure Storage
```cpp
#include "crypto/secure_storage.h"

// Encrypt file
crypto::SecureStorage::encryptAndSaveFile(
    "file.txt", "file.enc", "password"
);

// Decrypt file
crypto::SecureStorage::loadAndDecryptFile(
    "file.enc", "file.txt", "password"
);
```

## Key Sizes

| Algorithm | Key Size | Format |
|-----------|----------|--------|
| AES-256 | 32 bytes | Hex string |
| Blowfish | 4-56 bytes | Any string |
| RSA | 2048+ bits | PEM file |

## Hash Output Sizes

| Algorithm | Output | Format |
|-----------|--------|--------|
| MD5 | 128 bits | 32 hex chars |
| SHA-256 | 256 bits | 64 hex chars |
| SHA-512 | 512 bits | 128 hex chars |

## Common Tasks

### Encrypt a Message
```cpp
std::string key = crypto::Encryption::generateRandomKey(32);
std::string cipher = crypto::Encryption::encryptAES("Secret", key);
```

### Verify a Password
```cpp
std::string stored = crypto::Hashing::hashSHA256(password);
bool valid = crypto::Hashing::verifyHash(input, stored, "SHA256");
```

### Sign a Document
```cpp
std::string sig = crypto::DigitalSignature::signData(doc, "private.pem");
bool valid = crypto::DigitalSignature::verifySignature(doc, sig, "public.pem");
```

### Protect a File
```cpp
crypto::SecureStorage::encryptAndSaveFile("data.txt", "data.enc", "pwd");
crypto::SecureStorage::loadAndDecryptFile("data.enc", "data.txt", "pwd");
```

## Error Handling

```cpp
try {
    std::string result = crypto::Encryption::encryptAES(data, key);
} catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << std::endl;
}
```

## File Formats

| File Type | Format | Extension |
|-----------|--------|-----------|
| Public Key | PEM | .pem |
| Private Key | PEM | .pem |
| Encrypted Data | Hex | .enc |
| Signature | Hex | .sig |

## Performance Tips

1. **Large Files**: Use AES instead of RSA
2. **Many Operations**: Pre-generate keys
3. **Speed**: Use Blowfish instead of AES
4. **Security**: Use AES-256 and SHA-256

## Security Checklist

- ✅ Use strong passwords (16+ characters)
- ✅ Store private keys securely
- ✅ Use SHA-256 for hashing
- ✅ Use AES-256 for encryption
- ✅ Use 2048-bit RSA keys
- ✅ Keep OpenSSL updated
- ✅ Verify key fingerprints
- ✅ Backup encrypted data

## Troubleshooting

| Problem | Solution |
|---------|----------|
| "Cannot open key file" | Check file path and permissions |
| "Encryption failed" | Verify key size and format |
| "Decryption failed" | Use correct key and algorithm |
| "Signature invalid" | Verify data hasn't changed |
| "Build failed" | Install dependencies (see INSTALLATION.md) |

## Documentation

- **README.md**: Overview and features
- **INSTALLATION.md**: Setup instructions
- **USAGE.md**: Detailed user guide
- **API_DOCUMENTATION.md**: Complete API reference
- **PROJECT_SUMMARY.md**: Project details
- **examples/**: Working code examples

## Build Commands

```bash
# Create build directory
mkdir build && cd build

# Configure
cmake ..

# Build
cmake --build .

# Run
./CryptographyApp
```

## Example Programs

```bash
cd build
./example_encryption
./example_hashing
./example_signatures
./example_secure_storage
```

## Supported Platforms

- ✅ Linux (Ubuntu, Debian, Fedora, etc.)
- ✅ macOS (10.12+)
- ✅ Windows (7+)

## Dependencies

- C++17 compiler
- OpenSSL 1.1.1+
- Qt5 5.12+
- Boost 1.70+
- CMake 3.16+

## Key Algorithms

### Encryption
- AES-256-CBC (recommended)
- Blowfish-CBC (fast)
- RSA-2048 (asymmetric)

### Hashing
- MD5 (legacy)
- SHA-256 (recommended)
- SHA-512 (extended)

### Signatures
- RSA with SHA-256

### Key Derivation
- PBKDF2 with SHA-256

## Memory Usage

- Base GUI: ~50-100 MB
- Per encryption: ~1 MB
- Per RSA operation: ~2 MB
- Per key: ~4 KB

## Thread Safety

- ✅ Read operations: Thread-safe
- ⚠️ Key generation: Serialize
- ⚠️ File operations: Serialize

## Limitations

- RSA: Limited to ~190 bytes per operation
- GUI: Single-threaded
- No certificate support (yet)
- No hardware acceleration (yet)

## Next Steps

1. Read [INSTALLATION.md](INSTALLATION.md) to install
2. Read [USAGE.md](USAGE.md) to learn usage
3. Check [examples/](examples/) for code samples
4. Review [API_DOCUMENTATION.md](API_DOCUMENTATION.md) for API details

## Support

- Check documentation files
- Review example programs
- Check error messages
- Verify dependencies installed

---

**Quick Reference v1.0** | Last Updated: May 25, 2026
