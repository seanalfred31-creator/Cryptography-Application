#ifndef HASHING_H
#define HASHING_H

#include <string>

namespace crypto {

class Hashing {
public:
    // MD5 hashing
    static std::string hashMD5(const std::string& data);
    
    // SHA-256 hashing
    static std::string hashSHA256(const std::string& data);
    
    // SHA-512 hashing
    static std::string hashSHA512(const std::string& data);
    
    // Verify hash
    static bool verifyHash(const std::string& data, const std::string& hash, 
                          const std::string& algorithm = "SHA256");
};

} // namespace crypto

#endif // HASHING_H
