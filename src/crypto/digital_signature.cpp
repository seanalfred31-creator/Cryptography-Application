#include "crypto/digital_signature.h"
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/sha.h>
#include <openssl/err.h>
#include <sstream>
#include <iomanip>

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

std::string DigitalSignature::signData(const std::string& data, 
                                       const std::string& privateKeyPath) {
    FILE *fp = fopen(privateKeyPath.c_str(), "rb");
    if (!fp) {
        throw std::runtime_error("Cannot open private key file");
    }

    RSA *rsa = PEM_read_RSAPrivateKey(fp, nullptr, nullptr, nullptr);
    fclose(fp);
    
    if (!rsa) {
        throw std::runtime_error("Failed to read private key");
    }

    // Compute SHA256 hash
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, data.c_str(), data.length());
    SHA256_Final(hash, &ctx);

    // Sign the hash
    unsigned char signature[RSA_size(rsa)];
    unsigned int sig_len = 0;
    
    int result = RSA_sign(NID_sha256, hash, SHA256_DIGEST_LENGTH,
                         signature, &sig_len, rsa);
    RSA_free(rsa);

    if (result != 1) {
        throw std::runtime_error("Failed to sign data");
    }

    return bytesToHex(signature, sig_len);
}

bool DigitalSignature::verifySignature(const std::string& data,
                                      const std::string& signature,
                                      const std::string& publicKeyPath) {
    FILE *fp = fopen(publicKeyPath.c_str(), "rb");
    if (!fp) {
        throw std::runtime_error("Cannot open public key file");
    }

    RSA *rsa = PEM_read_RSA_PUBKEY(fp, nullptr, nullptr, nullptr);
    fclose(fp);
    
    if (!rsa) {
        throw std::runtime_error("Failed to read public key");
    }

    // Compute SHA256 hash
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, data.c_str(), data.length());
    SHA256_Final(hash, &ctx);

    // Convert signature from hex
    auto sig = hexToBytes(signature);

    // Verify signature
    int result = RSA_verify(NID_sha256, hash, SHA256_DIGEST_LENGTH,
                           sig.data(), sig.size(), rsa);
    RSA_free(rsa);

    return result == 1;
}

void DigitalSignature::generateSignatureKeyPair(const std::string& publicKeyPath,
                                               const std::string& privateKeyPath,
                                               int keySize) {
    RSA *rsa = RSA_new();
    BIGNUM *bne = BN_new();
    
    if (BN_set_word(bne, RSA_F4) != 1) {
        BN_free(bne);
        RSA_free(rsa);
        throw std::runtime_error("Failed to set exponent");
    }

    if (RSA_generate_key_ex(rsa, keySize, bne, nullptr) != 1) {
        BN_free(bne);
        RSA_free(rsa);
        throw std::runtime_error("Failed to generate RSA key pair");
    }

    // Write public key
    FILE *fp = fopen(publicKeyPath.c_str(), "wb");
    if (!fp) {
        BN_free(bne);
        RSA_free(rsa);
        throw std::runtime_error("Cannot create public key file");
    }
    PEM_write_RSA_PUBKEY(fp, rsa);
    fclose(fp);

    // Write private key
    fp = fopen(privateKeyPath.c_str(), "wb");
    if (!fp) {
        BN_free(bne);
        RSA_free(rsa);
        throw std::runtime_error("Cannot create private key file");
    }
    PEM_write_RSAPrivateKey(fp, rsa, nullptr, nullptr, 0, nullptr, nullptr);
    fclose(fp);

    BN_free(bne);
    RSA_free(rsa);
}

} // namespace crypto
