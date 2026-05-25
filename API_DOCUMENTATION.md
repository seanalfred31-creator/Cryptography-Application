# Cryptography Application - API Documentation

## Table of Contents

1. [Encryption API](#encryption-api)
2. [Hashing API](#hashing-api)
3. [Digital Signature API](#digital-signature-api)
4. [Secure Storage API](#secure-storage-api)
5. [Error Handling](#error-handling)
6. [Code Examples](#code-examples)

## Encryption API

### Header File
```cpp
#include "crypto/encryption.h"
```

### Class: `crypto::Encryption`

#### Static Methods

##### `encryptAES`
```cpp
static std::string encryptAES(const std::string& plaintext, const std::string& key);
```

**Description**: Encrypts plaintext using AES-256-CBC algorithm.

**Parameters**:
- `plaintext`: Text to encrypt
- `key`: 256-bit encryption key (32 characters)

**Returns**: Hex-encoded ciphertext with IV prepended

**Throws**: `std::runtime_error` on encryption failure

**Example**:
```cpp
std::string plaintext = "Secret message";
std::string key = "a1b2c3d4e5f6g7h8i9j0k1l2m3n4o5p6";
std::string ciphertext = crypto::Encryption::encryptAES(plaintext, key);
```

---

##### `decryptAES`
```cpp
static std::string decryptAES(const std::string& ciphertext, const std::string& key);
```

**Description**: Decrypts AES-256-CBC encrypted ciphertext.

**Parameters**:
- `ciphertext`: Hex-encoded ciphertext with IV
- `key`: 256-bit decryption key (must match encryption key)

**Returns**: Decrypted plaintext

**Throws**: `std::runtime_error` on decryption failure

**Example**:
```cpp
std::string plaintext = crypto::Encryption::decryptAES(ciphertext, key);
```

---

##### `encryptBlowfish`
```cpp
static std::string encryptBlowfish(const std::string& plaintext, const std::string& key);
```

**Description**: Encrypts plaintext using Blowfish-CBC algorithm.

**Parameters**:
- `plaintext`: Text to encrypt
- `key`: Encryption key (variable length, 4-56 bytes)

**Returns**: Hex-encoded ciphertext with IV prepended

**Throws**: `std::runtime_error` on encryption failure

**Example**:
```cpp
std::string plaintext = "Secret message";
std::string key = "MySecretKey";
std::string ciphertext = crypto::Encryption::encryptBlowfish(plaintext, key);
```

---

##### `decryptBlowfish`
```cpp
static std::string decryptBlowfish(const std::string& ciphertext, const std::string& key);
```

**Description**: Decrypts Blowfish-CBC encrypted ciphertext.

**Parameters**:
- `ciphertext`: Hex-encoded ciphertext with IV
- `key`: Decryption key (must match encryption key)

**Returns**: Decrypted plaintext

**Throws**: `std::runtime_error` on decryption failure

---

##### `encryptRSA`
```cpp
static std::string encryptRSA(const std::string& plaintext, const std::string& publicKeyPath);
```

**Description**: Encrypts plaintext using RSA public key encryption.

**Parameters**:
- `plaintext`: Text to encrypt (limited to ~190 bytes for 2048-bit keys)
- `publicKeyPath`: Path to public key file (PEM format)

**Returns**: Hex-encoded ciphertext

**Throws**: `std::runtime_error` on encryption failure or file not found

**Example**:
```cpp
std::string plaintext = "Secret";
std::string ciphertext = crypto::Encryption::encryptRSA(plaintext, "public.pem");
```

---

##### `decryptRSA`
```cpp
static std::string decryptRSA(const std::string& ciphertext, const std::string& privateKeyPath);
```

**Description**: Decrypts RSA encrypted ciphertext using private key.

**Parameters**:
- `ciphertext`: Hex-encoded ciphertext
- `privateKeyPath`: Path to private key file (PEM format)

**Returns**: Decrypted plaintext

**Throws**: `std::runtime_error` on decryption failure or file not found

---

##### `generateRSAKeyPair`
```cpp
static void generateRSAKeyPair(const std::string& publicKeyPath,
                               const std::string& privateKeyPath,
                               int keySize = 2048);
```

**Description**: Generates RSA key pair and saves to files.

**Parameters**:
- `publicKeyPath`: Path where public key will be saved
- `privateKeyPath`: Path where private key will be saved
- `keySize`: Key size in bits (default: 2048, recommended: 2048 or 4096)

**Throws**: `std::runtime_error` on key generation or file write failure

**Example**:
```cpp
crypto::Encryption::generateRSAKeyPair("public.pem", "private.pem", 2048);
```

---

##### `generateRandomKey`
```cpp
static std::string generateRandomKey(int keySize);
```

**Description**: Generates a cryptographically secure random key.

**Parameters**:
- `keySize`: Key size in bytes

**Returns**: Hex-encoded random key

**Throws**: `std::runtime_error` on random number generation failure

**Example**:
```cpp
std::string key = crypto::Encryption::generateRandomKey(32); // 256-bit key
```

---

## Hashing API

### Header File
```cpp
#include "crypto/hashing.h"
```

### Class: `crypto::Hashing`

#### Static Methods

##### `hashMD5`
```cpp
static std::string hashMD5(const std::string& data);
```

**Description**: Computes MD5 hash of data.

**Parameters**:
- `data`: Data to hash

**Returns**: Hex-encoded MD5 hash (32 characters)

**Example**:
```cpp
std::string hash = crypto::Hashing::hashMD5("Hello, World!");
// Returns: "65a8e27d8d55e25c3d666491b6fac4d9"
```

---

##### `hashSHA256`
```cpp
static std::string hashSHA256(const std::string& data);
```

**Description**: Computes SHA-256 hash of data.

**Parameters**:
- `data`: Data to hash

**Returns**: Hex-encoded SHA-256 hash (64 characters)

**Example**:
```cpp
std::string hash = crypto::Hashing::hashSHA256("Hello, World!");
// Returns: "dffd6021bb2bd5b0af676290809ec3a53191dd81c7f70a4b28688a362182986f"
```

---

##### `hashSHA512`
```cpp
static std::string hashSHA512(const std::string& data);
```

**Description**: Computes SHA-512 hash of data.

**Parameters**:
- `data`: Data to hash

**Returns**: Hex-encoded SHA-512 hash (128 characters)

---

##### `verifyHash`
```cpp
static bool verifyHash(const std::string& data,
                      const std::string& hash,
                      const std::string& algorithm = "SHA256");
```

**Description**: Verifies if data matches the given hash.

**Parameters**:
- `data`: Data to verify
- `hash`: Hash to compare against
- `algorithm`: Hash algorithm ("MD5", "SHA256", "SHA512")

**Returns**: `true` if hash matches, `false` otherwise

**Throws**: `std::runtime_error` on unknown algorithm

**Example**:
```cpp
std::string password = "MyPassword";
std::string stored_hash = crypto::Hashing::hashSHA256(password);

bool is_valid = crypto::Hashing::verifyHash(password, stored_hash, "SHA256");
```

---

## Digital Signature API

### Header File
```cpp
#include "crypto/digital_signature.h"
```

### Class: `crypto::DigitalSignature`

#### Static Methods

##### `signData`
```cpp
static std::string signData(const std::string& data,
                           const std::string& privateKeyPath);
```

**Description**: Signs data using RSA private key and SHA-256.

**Parameters**:
- `data`: Data to sign
- `privateKeyPath`: Path to private key file (PEM format)

**Returns**: Hex-encoded signature

**Throws**: `std::runtime_error` on signing failure or file not found

**Example**:
```cpp
std::string data = "Important document";
std::string signature = crypto::DigitalSignature::signData(data, "private.pem");
```

---

##### `verifySignature`
```cpp
static bool verifySignature(const std::string& data,
                           const std::string& signature,
                           const std::string& publicKeyPath);
```

**Description**: Verifies RSA signature using public key.

**Parameters**:
- `data`: Original data that was signed
- `signature`: Hex-encoded signature to verify
- `publicKeyPath`: Path to public key file (PEM format)

**Returns**: `true` if signature is valid, `false` otherwise

**Throws**: `std::runtime_error` on verification failure or file not found

**Example**:
```cpp
bool is_valid = crypto::DigitalSignature::verifySignature(
    data,
    signature,
    "public.pem"
);
```

---

##### `generateSignatureKeyPair`
```cpp
static void generateSignatureKeyPair(const std::string& publicKeyPath,
                                    const std::string& privateKeyPath,
                                    int keySize = 2048);
```

**Description**: Generates RSA key pair for digital signatures.

**Parameters**:
- `publicKeyPath`: Path where public key will be saved
- `privateKeyPath`: Path where private key will be saved
- `keySize`: Key size in bits (default: 2048)

**Throws**: `std::runtime_error` on key generation or file write failure

**Example**:
```cpp
crypto::DigitalSignature::generateSignatureKeyPair(
    "sig_public.pem",
    "sig_private.pem",
    2048
);
```

---

## Secure Storage API

### Header File
```cpp
#include "crypto/secure_storage.h"
```

### Class: `crypto::SecureStorage`

#### Static Methods

##### `encryptAndSaveFile`
```cpp
static bool encryptAndSaveFile(const std::string& inputPath,
                               const std::string& outputPath,
                               const std::string& password);
```

**Description**: Encrypts a file and saves it with password protection.

**Parameters**:
- `inputPath`: Path to file to encrypt
- `outputPath`: Path where encrypted file will be saved
- `password`: Password for encryption

**Returns**: `true` on success, `false` on failure

**Example**:
```cpp
bool success = crypto::SecureStorage::encryptAndSaveFile(
    "sensitive.txt",
    "sensitive.txt.enc",
    "MyPassword123"
);
```

---

##### `loadAndDecryptFile`
```cpp
static bool loadAndDecryptFile(const std::string& inputPath,
                               const std::string& outputPath,
                               const std::string& password);
```

**Description**: Loads and decrypts an encrypted file.

**Parameters**:
- `inputPath`: Path to encrypted file
- `outputPath`: Path where decrypted file will be saved
- `password`: Password for decryption

**Returns**: `true` on success, `false` on failure

**Example**:
```cpp
bool success = crypto::SecureStorage::loadAndDecryptFile(
    "sensitive.txt.enc",
    "sensitive.txt",
    "MyPassword123"
);
```

---

##### `secureWipe` (std::string)
```cpp
static void secureWipe(std::string& data);
```

**Description**: Securely wipes sensitive data from memory.

**Parameters**:
- `data`: String to wipe

**Example**:
```cpp
std::string password = "SecretPassword";
// Use password...
crypto::SecureStorage::secureWipe(password);
```

---

##### `secureWipe` (std::vector)
```cpp
static void secureWipe(std::vector<unsigned char>& data);
```

**Description**: Securely wipes sensitive data from memory.

**Parameters**:
- `data`: Vector to wipe

---

##### `deriveKeyFromPassword`
```cpp
static std::string deriveKeyFromPassword(const std::string& password,
                                        const std::string& salt,
                                        int iterations = 100000);
```

**Description**: Derives encryption key from password using PBKDF2.

**Parameters**:
- `password`: Password to derive key from
- `salt`: Salt value (hex-encoded)
- `iterations`: Number of iterations (default: 100000)

**Returns**: Hex-encoded derived key (256-bit)

**Throws**: `std::runtime_error` on key derivation failure

**Example**:
```cpp
std::string key = crypto::SecureStorage::deriveKeyFromPassword(
    "MyPassword",
    "RandomSalt123",
    100000
);
```

---

## Error Handling

All functions throw `std::runtime_error` on failure. Recommended error handling:

```cpp
try {
    std::string ciphertext = crypto::Encryption::encryptAES(plaintext, key);
} catch (const std::exception &e) {
    std::cerr << "Encryption failed: " << e.what() << std::endl;
    // Handle error
}
```

### Common Errors

| Error | Cause | Solution |
|-------|-------|----------|
| "Encryption initialization failed" | Invalid key or algorithm | Verify key size and format |
| "Cannot open key file" | File not found or unreadable | Check file path and permissions |
| "Failed to generate RSA key pair" | Insufficient memory or invalid key size | Reduce key size or free memory |
| "Decryption failed" | Wrong key or corrupted ciphertext | Verify key and ciphertext |
| "Signature verification failed" | Invalid signature or wrong key | Verify signature and public key |

---

## Code Examples

### Example 1: Complete Encryption Workflow

```cpp
#include "crypto/encryption.h"
#include <iostream>

int main() {
    try {
        // Generate key
        std::string key = crypto::Encryption::generateRandomKey(32);
        
        // Encrypt
        std::string plaintext = "Secret message";
        std::string ciphertext = crypto::Encryption::encryptAES(plaintext, key);
        
        // Decrypt
        std::string decrypted = crypto::Encryption::decryptAES(ciphertext, key);
        
        std::cout << "Original: " << plaintext << std::endl;
        std::cout << "Decrypted: " << decrypted << std::endl;
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}
```

### Example 2: Digital Signature Workflow

```cpp
#include "crypto/digital_signature.h"
#include <iostream>

int main() {
    try {
        // Generate keys
        crypto::DigitalSignature::generateSignatureKeyPair(
            "public.pem",
            "private.pem"
        );
        
        // Sign data
        std::string data = "Important document";
        std::string signature = crypto::DigitalSignature::signData(
            data,
            "private.pem"
        );
        
        // Verify signature
        bool is_valid = crypto::DigitalSignature::verifySignature(
            data,
            signature,
            "public.pem"
        );
        
        std::cout << "Signature valid: " << (is_valid ? "YES" : "NO") << std::endl;
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}
```

### Example 3: Secure File Storage

```cpp
#include "crypto/secure_storage.h"
#include <iostream>

int main() {
    try {
        // Encrypt file
        bool success = crypto::SecureStorage::encryptAndSaveFile(
            "data.txt",
            "data.txt.enc",
            "MyPassword123"
        );
        
        if (success) {
            std::cout << "File encrypted successfully" << std::endl;
            
            // Decrypt file
            success = crypto::SecureStorage::loadAndDecryptFile(
                "data.txt.enc",
                "data_decrypted.txt",
                "MyPassword123"
            );
            
            if (success) {
                std::cout << "File decrypted successfully" << std::endl;
            }
        }
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}
```

---

## Performance Characteristics

| Operation | Time (approx) | Notes |
|-----------|---------------|-------|
| AES-256 encryption (1 MB) | 10 ms | Depends on CPU |
| RSA-2048 encryption | 1-5 ms | Limited to ~190 bytes |
| SHA-256 hash (1 MB) | 2 ms | Very fast |
| RSA key generation | 1-5 seconds | One-time operation |
| PBKDF2 key derivation | 100-500 ms | Depends on iterations |

---

## Thread Safety

- All functions are thread-safe for reading
- Key generation and file operations should be serialized
- Use locks if calling from multiple threads

---

## Memory Requirements

- AES encryption: ~1 MB overhead
- RSA operations: ~2 MB per operation
- Key storage: ~4 KB per key
- Temporary buffers: Automatically cleaned

---

## Compatibility

- **C++ Standard**: C++17 or later
- **OpenSSL**: 1.1.1 or later
- **Platforms**: Linux, macOS, Windows
- **Architectures**: x86, x86_64, ARM

---

## Security Notes

1. Always use strong passwords (16+ characters)
2. Store private keys securely
3. Use SHA-256 for hashing (not MD5)
4. Use AES-256 for symmetric encryption
5. Use 2048-bit or larger RSA keys
6. Verify key fingerprints when receiving public keys
7. Keep OpenSSL updated
8. Use secure memory wiping for sensitive data

---

## License

This API is provided as-is for educational and commercial use.
