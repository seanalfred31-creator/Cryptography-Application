#ifndef SECURE_STORAGE_H
#define SECURE_STORAGE_H

#include <string>
#include <vector>

namespace crypto {

class SecureStorage {
public:
    // Encrypt and save file
    static bool encryptAndSaveFile(const std::string& inputPath,
                                   const std::string& outputPath,
                                   const std::string& password);
    
    // Load and decrypt file
    static bool loadAndDecryptFile(const std::string& inputPath,
                                   const std::string& outputPath,
                                   const std::string& password);
    
    // Securely wipe data from memory
    static void secureWipe(std::string& data);
    static void secureWipe(std::vector<unsigned char>& data);
    
    // Derive key from password using PBKDF2
    static std::string deriveKeyFromPassword(const std::string& password,
                                            const std::string& salt,
                                            int iterations = 100000);
};

} // namespace crypto

#endif // SECURE_STORAGE_H
