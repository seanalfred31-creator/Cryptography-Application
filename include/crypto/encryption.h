#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <string>
#include <vector>
#include <memory>

namespace crypto {

class Encryption {
public:
    // AES Encryption/Decryption
    static std::string encryptAES(const std::string& plaintext, const std::string& key);
    static std::string decryptAES(const std::string& ciphertext, const std::string& key);
    
    // RSA Encryption/Decryption
    static std::string encryptRSA(const std::string& plaintext, const std::string& publicKeyPath);
    static std::string decryptRSA(const std::string& ciphertext, const std::string& privateKeyPath);
    
    // Blowfish Encryption/Decryption
    static std::string encryptBlowfish(const std::string& plaintext, const std::string& key);
    static std::string decryptBlowfish(const std::string& ciphertext, const std::string& key);
    
    // Generate RSA key pair
    static void generateRSAKeyPair(const std::string& publicKeyPath, 
                                   const std::string& privateKeyPath, 
                                   int keySize = 2048);
    
    // Generate random key
    static std::string generateRandomKey(int keySize);
};

} // namespace crypto

#endif // ENCRYPTION_H
