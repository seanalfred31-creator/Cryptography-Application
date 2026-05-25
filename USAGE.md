# Cryptography Application - Detailed Usage Guide

## Table of Contents

1. [Getting Started](#getting-started)
2. [Encryption Tab](#encryption-tab)
3. [Decryption Tab](#decryption-tab)
4. [Digital Signatures Tab](#digital-signatures-tab)
5. [Advanced Usage](#advanced-usage)
6. [Troubleshooting](#troubleshooting)

## Getting Started

### First Launch

1. Run the application: `./CryptographyApp`
2. The main window will display three tabs: Encryption, Decryption, and Digital Signatures
3. Each tab provides a different cryptographic operation

### Key Concepts

- **Plaintext**: Original, unencrypted data
- **Ciphertext**: Encrypted data
- **Key**: Secret value used for encryption/decryption
- **Algorithm**: Mathematical method for encryption
- **Signature**: Proof of authenticity and integrity

## Encryption Tab

### Basic Encryption

1. **Select Algorithm**
   - AES-256: Recommended for most use cases
   - Blowfish: Faster but less secure than AES
   - RSA: For asymmetric encryption (requires key files)

2. **Provide Encryption Key**
   - Option A: Enter a key manually
   - Option B: Click "Generate Key" to create a random key
   - For AES/Blowfish: Key should be 32 characters (256 bits)

3. **Enter Plaintext**
   - Type or paste the text you want to encrypt
   - Can be any length

4. **Encrypt**
   - Click the "Encrypt" button
   - The ciphertext will appear in the output field
   - A success message will confirm the operation

5. **Save or Copy**
   - Click "Copy Ciphertext" to copy to clipboard
   - Or manually copy from the text field

### Example: Encrypting a Message

```
Algorithm: AES-256
Key: a1b2c3d4e5f6g7h8i9j0k1l2m3n4o5p6
Plaintext: Hello, this is a secret message!
Ciphertext: 7f8e9d0c1b2a3f4e5d6c7b8a9f0e1d2c...
```

### RSA Encryption

1. First, generate RSA keys using the Digital Signatures tab
2. Select "RSA" algorithm
3. Enter the path to your public key file
4. Enter plaintext (limited to ~190 bytes for 2048-bit keys)
5. Click "Encrypt"

**Note**: For large data, use AES encryption instead.

## Decryption Tab

### Basic Decryption

1. **Select Algorithm**
   - Must match the algorithm used for encryption
   - If unsure, try each algorithm

2. **Provide Decryption Key**
   - Must be the same key used for encryption
   - For AES/Blowfish: 32 characters (256 bits)

3. **Enter Ciphertext**
   - Option A: Paste the ciphertext directly
   - Option B: Click "Load Encrypted File" to load from file

4. **Decrypt**
   - Click the "Decrypt" button
   - The plaintext will appear in the output field
   - A success message will confirm the operation

5. **Save or Copy**
   - Click "Copy Plaintext" to copy to clipboard
   - Click "Save Decrypted File" to save to a file

### Example: Decrypting a Message

```
Algorithm: AES-256
Key: a1b2c3d4e5f6g7h8i9j0k1l2m3n4o5p6
Ciphertext: 7f8e9d0c1b2a3f4e5d6c7b8a9f0e1d2c...
Plaintext: Hello, this is a secret message!
```

### File Operations

**Load Encrypted File**
- Click "Load Encrypted File"
- Select a .enc file or any encrypted file
- The file content will be loaded into the ciphertext field

**Save Decrypted File**
- After decryption, click "Save Decrypted File"
- Choose location and filename
- File will be saved as plaintext

## Digital Signatures Tab

### Generating Keys

1. Click "Generate Key Pair"
2. Choose location to save private key (e.g., `private.pem`)
3. Choose location to save public key (e.g., `public.pem`)
4. Keys will be generated (2048-bit RSA)
5. Key paths will be automatically filled in

**Important**: 
- Keep private key secure and never share it
- Public key can be shared freely
- Store keys in a safe location

### Signing Data

1. **Ensure Keys are Set**
   - Private key path should be filled in
   - If not, click "Generate Key Pair" or "Browse"

2. **Enter Data to Sign**
   - Type or paste the data you want to sign
   - Can be any length

3. **Sign**
   - Click "Sign Data"
   - A signature will be generated and displayed
   - Success message will confirm

4. **Share Signature**
   - Copy the signature using "Copy Signature"
   - Share both the original data and signature with others

### Verifying Signatures

1. **Ensure Keys are Set**
   - Public key path should be filled in
   - If not, click "Browse" to select

2. **Enter Original Data**
   - Paste the original data that was signed
   - Must be exactly the same as when signed

3. **Enter Signature**
   - Paste the signature to verify
   - Must be the exact signature generated

4. **Verify**
   - Click "Verify Signature"
   - Result will show: "✓ Signature is VALID" or "✗ Signature is INVALID"
   - A message box will confirm the result

### Example: Digital Signature Workflow

```
1. Alice generates key pair:
   - private.pem (kept secret)
   - public.pem (shared with Bob)

2. Alice signs a message:
   - Data: "I approve this transaction"
   - Signature: 3f4e5d6c7b8a9f0e1d2c3b4a5f6e7d8c...

3. Alice sends data + signature to Bob

4. Bob verifies using Alice's public key:
   - Data: "I approve this transaction"
   - Signature: 3f4e5d6c7b8a9f0e1d2c3b4a5f6e7d8c...
   - Result: ✓ VALID (proves Alice signed it)
```

## Advanced Usage

### Secure File Storage

For sensitive files, use the secure storage feature:

1. Encrypt file with password:
   ```cpp
   crypto::SecureStorage::encryptAndSaveFile(
       "sensitive.txt",
       "sensitive.txt.enc",
       "MyStrongPassword123!"
   );
   ```

2. Decrypt file with password:
   ```cpp
   crypto::SecureStorage::loadAndDecryptFile(
       "sensitive.txt.enc",
       "sensitive.txt",
       "MyStrongPassword123!"
   );
   ```

### Hybrid Encryption

For large files, use hybrid encryption:

1. Generate RSA key pair
2. Generate random AES key
3. Encrypt file with AES
4. Encrypt AES key with RSA public key
5. Send encrypted file + encrypted key

### Batch Processing

To encrypt multiple files:

```cpp
std::vector<std::string> files = {"file1.txt", "file2.txt", "file3.txt"};
std::string key = crypto::Encryption::generateRandomKey(32);

for (const auto& file : files) {
    std::ifstream in(file, std::ios::binary);
    std::string content((std::istreambuf_iterator<char>(in)),
                       std::istreambuf_iterator<char>());
    in.close();
    
    std::string encrypted = crypto::Encryption::encryptAES(content, key);
    
    std::ofstream out(file + ".enc", std::ios::binary);
    out << encrypted;
    out.close();
}
```

## Troubleshooting

### Common Issues

**"Encryption failed" error**
- Ensure key is not empty
- Ensure plaintext is not empty
- Check that algorithm is selected

**"Decryption failed" error**
- Verify you're using the correct key
- Verify you're using the correct algorithm
- Ensure ciphertext is not corrupted

**"Cannot open key file" error**
- Verify file path is correct
- Ensure file exists and is readable
- Check file permissions

**"Signature verification failed" error**
- Ensure data hasn't been modified
- Verify you're using the correct public key
- Ensure signature is correct and not corrupted

### Performance Tips

1. **For Large Files**
   - Use AES instead of RSA
   - Consider using Blowfish for speed
   - Use file operations instead of copying to GUI

2. **For Many Operations**
   - Pre-generate keys
   - Reuse keys when possible
   - Consider batch processing

3. **For Security**
   - Use AES-256 for encryption
   - Use SHA-256 for hashing
   - Use 2048-bit or larger RSA keys
   - Use strong passwords (16+ characters)

### Memory Usage

- AES encryption: ~1 MB per 100 MB of data
- RSA operations: ~1 MB per operation
- GUI: ~50-100 MB base memory

### Key Management Best Practices

1. **Store Keys Securely**
   - Use encrypted storage
   - Restrict file permissions (chmod 600)
   - Consider hardware security modules

2. **Backup Keys**
   - Keep encrypted backups
   - Store in multiple secure locations
   - Document recovery procedures

3. **Rotate Keys**
   - Change keys periodically
   - Re-encrypt data with new keys
   - Securely destroy old keys

4. **Access Control**
   - Limit who has access to keys
   - Use role-based access control
   - Audit key usage

## Security Warnings

⚠️ **Important Security Notes**

1. **Never share private keys** - They must remain secret
2. **Use strong passwords** - At least 16 characters with mixed case, numbers, symbols
3. **Verify key fingerprints** - When receiving public keys, verify authenticity
4. **Keep software updated** - Update OpenSSL and Qt5 regularly
5. **Test recovery procedures** - Ensure you can decrypt files when needed
6. **Secure deletion** - Use secure file deletion for sensitive data
7. **Backup encrypted data** - Keep encrypted backups of important data

## Getting Help

- Check the README.md for API documentation
- Review error messages carefully
- Verify all inputs are correct
- Test with small data first
- Check OpenSSL and Qt5 documentation
