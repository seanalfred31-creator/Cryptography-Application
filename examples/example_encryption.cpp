// Example: Using the Encryption Library

#include <iostream>
#include <string>
#include "../include/crypto/encryption.h"

int main() {
    try {
        // Example 1: AES Encryption
        std::cout << "=== AES Encryption Example ===" << std::endl;
        
        std::string plaintext = "This is a secret message!";
        std::string key = crypto::Encryption::generateRandomKey(32);
        
        std::cout << "Plaintext: " << plaintext << std::endl;
        std::cout << "Key: " << key << std::endl;
        
        std::string ciphertext = crypto::Encryption::encryptAES(plaintext, key);
        std::cout << "Ciphertext: " << ciphertext << std::endl;
        
        std::string decrypted = crypto::Encryption::decryptAES(ciphertext, key);
        std::cout << "Decrypted: " << decrypted << std::endl;
        std::cout << "Match: " << (plaintext == decrypted ? "YES" : "NO") << std::endl;
        
        // Example 2: Blowfish Encryption
        std::cout << "\n=== Blowfish Encryption Example ===" << std::endl;
        
        std::string bf_key = "MySecretKey123";
        std::string bf_plaintext = "Blowfish encrypted message";
        
        std::string bf_ciphertext = crypto::Encryption::encryptBlowfish(bf_plaintext, bf_key);
        std::cout << "Plaintext: " << bf_plaintext << std::endl;
        std::cout << "Ciphertext: " << bf_ciphertext << std::endl;
        
        std::string bf_decrypted = crypto::Encryption::decryptBlowfish(bf_ciphertext, bf_key);
        std::cout << "Decrypted: " << bf_decrypted << std::endl;
        
        // Example 3: RSA Key Generation
        std::cout << "\n=== RSA Key Generation Example ===" << std::endl;
        
        crypto::Encryption::generateRSAKeyPair("public.pem", "private.pem", 2048);
        std::cout << "RSA key pair generated:" << std::endl;
        std::cout << "  Public key: public.pem" << std::endl;
        std::cout << "  Private key: private.pem" << std::endl;
        
        // Example 4: RSA Encryption
        std::cout << "\n=== RSA Encryption Example ===" << std::endl;
        
        std::string rsa_plaintext = "Secret";
        std::string rsa_ciphertext = crypto::Encryption::encryptRSA(rsa_plaintext, "public.pem");
        std::cout << "Plaintext: " << rsa_plaintext << std::endl;
        std::cout << "Ciphertext: " << rsa_ciphertext << std::endl;
        
        std::string rsa_decrypted = crypto::Encryption::decryptRSA(rsa_ciphertext, "private.pem");
        std::cout << "Decrypted: " << rsa_decrypted << std::endl;
        
        std::cout << "\n✓ All encryption examples completed successfully!" << std::endl;
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
