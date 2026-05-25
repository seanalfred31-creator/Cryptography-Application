#include "crypto/hashing.h"
#include <openssl/md5.h>
#include <openssl/sha.h>
#include <sstream>
#include <iomanip>
#include <cstring>

namespace crypto {

static std::string bytesToHex(const unsigned char* data, size_t len) {
    std::stringstream ss;
    for (size_t i = 0; i < len; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)data[i];
    }
    return ss.str();
}

std::string Hashing::hashMD5(const std::string& data) {
    unsigned char digest[MD5_DIGEST_LENGTH];
    MD5_CTX ctx;
    MD5_Init(&ctx);
    MD5_Update(&ctx, data.c_str(), data.length());
    MD5_Final(digest, &ctx);
    
    return bytesToHex(digest, MD5_DIGEST_LENGTH);
}

std::string Hashing::hashSHA256(const std::string& data) {
    unsigned char digest[SHA256_DIGEST_LENGTH];
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, data.c_str(), data.length());
    SHA256_Final(digest, &ctx);
    
    return bytesToHex(digest, SHA256_DIGEST_LENGTH);
}

std::string Hashing::hashSHA512(const std::string& data) {
    unsigned char digest[SHA512_DIGEST_LENGTH];
    SHA512_CTX ctx;
    SHA512_Init(&ctx);
    SHA512_Update(&ctx, data.c_str(), data.length());
    SHA512_Final(digest, &ctx);
    
    return bytesToHex(digest, SHA512_DIGEST_LENGTH);
}

bool Hashing::verifyHash(const std::string& data, const std::string& hash,
                        const std::string& algorithm) {
    std::string computed;
    
    if (algorithm == "MD5") {
        computed = hashMD5(data);
    } else if (algorithm == "SHA256") {
        computed = hashSHA256(data);
    } else if (algorithm == "SHA512") {
        computed = hashSHA512(data);
    } else {
        throw std::runtime_error("Unknown hash algorithm: " + algorithm);
    }
    
    return computed == hash;
}

} // namespace crypto
