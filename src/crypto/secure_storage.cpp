#include "crypto/secure_storage.h"
#include "crypto/encryption.h"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <fstream>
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

static std::vector<unsigned char> hexToBytes(const std::string& hex) {
    std::vector<unsigned char> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byteString = hex.substr(i, 2);
        unsigned char byte = (unsigned char)strtol(byteString.c_str(), nullptr, 16);
        bytes.push_back(byte);
    }
    return bytes;
}

bool SecureStorage::encryptAndSaveFile(const std::string& inputPath,
                                       const std::string& outputPath,
                                       const std::string& password) {
    try {
        // Read input file
        std::ifstream infile(inputPath, std::ios::binary);
        if (!infile) {
            return false;
        }
        
        std::stringstream buffer;
        buffer << infile.rdbuf();
        std::string fileContent = buffer.str();
        infile.close();

        // Generate salt
        unsigned char salt[16];
        if (!RAND_bytes(salt, sizeof(salt))) {
            return false;
        }

        // Derive key from password
        std::string saltHex = bytesToHex(salt, sizeof(salt));
        std::string key = deriveKeyFromPassword(password, saltHex);

        // Encrypt content
        std::string encrypted = Encryption::encryptAES(fileContent, key);

        // Write to output file: salt + encrypted content
        std::ofstream outfile(outputPath, std::ios::binary);
        if (!outfile) {
            return false;
        }

        outfile << saltHex << "\n" << encrypted;
        outfile.close();

        return true;
    } catch (...) {
        return false;
    }
}

bool SecureStorage::loadAndDecryptFile(const std::string& inputPath,
                                       const std::string& outputPath,
                                       const std::string& password) {
    try {
        // Read encrypted file
        std::ifstream infile(inputPath, std::ios::binary);
        if (!infile) {
            return false;
        }

        std::string saltHex;
        std::getline(infile, saltHex);
        
        std::stringstream buffer;
        buffer << infile.rdbuf();
        std::string encrypted = buffer.str();
        infile.close();

        // Derive key from password
        std::string key = deriveKeyFromPassword(password, saltHex);

        // Decrypt content
        std::string decrypted = Encryption::decryptAES(encrypted, key);

        // Write to output file
        std::ofstream outfile(outputPath, std::ios::binary);
        if (!outfile) {
            return false;
        }

        outfile << decrypted;
        outfile.close();

        return true;
    } catch (...) {
        return false;
    }
}

void SecureStorage::secureWipe(std::string& data) {
    if (!data.empty()) {
        OPENSSL_cleanse(&data[0], data.length());
        data.clear();
    }
}

void SecureStorage::secureWipe(std::vector<unsigned char>& data) {
    if (!data.empty()) {
        OPENSSL_cleanse(data.data(), data.size());
        data.clear();
    }
}

std::string SecureStorage::deriveKeyFromPassword(const std::string& password,
                                                const std::string& salt,
                                                int iterations) {
    unsigned char key[32]; // 256-bit key
    auto saltBytes = hexToBytes(salt);

    if (PKCS5_PBKDF2_HMAC(password.c_str(), password.length(),
                         saltBytes.data(), saltBytes.size(),
                         iterations, EVP_sha256(),
                         32, key) != 1) {
        throw std::runtime_error("Key derivation failed");
    }

    return bytesToHex(key, sizeof(key));
}

} // namespace crypto
