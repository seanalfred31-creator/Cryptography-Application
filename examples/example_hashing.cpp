// Example: Using the Hashing Library

#include <iostream>
#include <string>
#include "../include/crypto/hashing.h"

int main() {
    try {
        // Example 1: MD5 Hashing
        std::cout << "=== MD5 Hashing Example ===" << std::endl;
        
        std::string data1 = "Hello, World!";
        std::string md5_hash = crypto::Hashing::hashMD5(data1);
        
        std::cout << "Data: " << data1 << std::endl;
        std::cout << "MD5 Hash: " << md5_hash << std::endl;
        
        // Example 2: SHA-256 Hashing
        std::cout << "\n=== SHA-256 Hashing Example ===" << std::endl;
        
        std::string data2 = "Secure Hash Algorithm";
        std::string sha256_hash = crypto::Hashing::hashSHA256(data2);
        
        std::cout << "Data: " << data2 << std::endl;
        std::cout << "SHA-256 Hash: " << sha256_hash << std::endl;
        
        // Example 3: SHA-512 Hashing
        std::cout << "\n=== SHA-512 Hashing Example ===" << std::endl;
        
        std::string data3 = "Extended Secure Hash";
        std::string sha512_hash = crypto::Hashing::hashSHA512(data3);
        
        std::cout << "Data: " << data3 << std::endl;
        std::cout << "SHA-512 Hash: " << sha512_hash << std::endl;
        
        // Example 4: Hash Verification
        std::cout << "\n=== Hash Verification Example ===" << std::endl;
        
        std::string original = "Password123";
        std::string stored_hash = crypto::Hashing::hashSHA256(original);
        
        std::cout << "Original: " << original << std::endl;
        std::cout << "Stored Hash: " << stored_hash << std::endl;
        
        // Verify with correct password
        bool is_valid = crypto::Hashing::verifyHash(original, stored_hash, "SHA256");
        std::cout << "Verification (correct): " << (is_valid ? "VALID" : "INVALID") << std::endl;
        
        // Verify with wrong password
        std::string wrong_password = "WrongPassword";
        bool is_invalid = crypto::Hashing::verifyHash(wrong_password, stored_hash, "SHA256");
        std::cout << "Verification (wrong): " << (is_invalid ? "VALID" : "INVALID") << std::endl;
        
        // Example 5: Comparing Different Algorithms
        std::cout << "\n=== Comparing Hash Algorithms ===" << std::endl;
        
        std::string test_data = "Test Data";
        
        std::string md5 = crypto::Hashing::hashMD5(test_data);
        std::string sha256 = crypto::Hashing::hashSHA256(test_data);
        std::string sha512 = crypto::Hashing::hashSHA512(test_data);
        
        std::cout << "Data: " << test_data << std::endl;
        std::cout << "MD5 (128-bit):   " << md5 << std::endl;
        std::cout << "SHA-256 (256-bit): " << sha256 << std::endl;
        std::cout << "SHA-512 (512-bit): " << sha512 << std::endl;
        
        std::cout << "\n✓ All hashing examples completed successfully!" << std::endl;
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
