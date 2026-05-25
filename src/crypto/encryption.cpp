#include "crypto/encryption.h"
#include <openssl/aes.h>
#include <openssl/rand.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/err.h>
#include <openssl/evp.h>
#include <sstream>
#include <iomanip>
#include <cstring>

namespace crypto {

// Helper function to convert bytes to hex string
static std::string bytesToHex(const unsigned char* data, size_t len) {
    std::stringstream ss;
    for (size_t i = 0; i < len; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)data[i];
    }
    return ss.str();
}

// Helper function to convert hex string to bytes
static std::vector<unsigned char> hexToBytes(const std::string& hex) {
    std::vector<unsigned char> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byteString = hex.substr(i, 2);
        unsigned char byte = (unsigned char)strtol(byteString.c_str(), nullptr, 16);
        bytes.push_back(byte);
    }
    return bytes;
}

std::string Encryption::encryptAES(const std::string& plaintext, const std::string& key) {
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    unsigned char iv[EVP_MAX_IV_LENGTH];
    unsigned char ciphertext[plaintext.length() + EVP_MAX_BLOCK_LENGTH];
    int len = 0;
    int ciphertext_len = 0;

    // Generate random IV
    if (!RAND_bytes(iv, sizeof(iv))) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Failed to generate IV");
    }

    // Encrypt
    if (!EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, 
                           (unsigned char*)key.c_str(), iv)) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Encryption initialization failed");
    }

    if (!EVP_EncryptUpdate(ctx, ciphertext, &len, 
                          (unsigned char*)plaintext.c_str(), plaintext.length())) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Encryption failed");
    }
    ciphertext_len = len;

    if (!EVP_EncryptFinal_ex(ctx, ciphertext + len, &len)) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Encryption finalization failed");
    }
    ciphertext_len += len;
    EVP_CIPHER_CTX_free(ctx);

    // Combine IV and ciphertext
    std::string result = bytesToHex(iv, sizeof(iv)) + 
                        bytesToHex(ciphertext, ciphertext_len);
    return result;
}

std::string Encryption::decryptAES(const std::string& ciphertext, const std::string& key) {
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    unsigned char plaintext[ciphertext.length()];
    int len = 0;
    int plaintext_len = 0;

    // Extract IV and ciphertext
    std::string ivHex = ciphertext.substr(0, EVP_MAX_IV_LENGTH * 2);
    std::string ctHex = ciphertext.substr(EVP_MAX_IV_LENGTH * 2);
    
    auto iv = hexToBytes(ivHex);
    auto ct = hexToBytes(ctHex);

    // Decrypt
    if (!EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, 
                           (unsigned char*)key.c_str(), iv.data())) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Decryption initialization failed");
    }

    if (!EVP_DecryptUpdate(ctx, plaintext, &len, ct.data(), ct.size())) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Decryption failed");
    }
    plaintext_len = len;

    if (!EVP_DecryptFinal_ex(ctx, plaintext + len, &len)) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Decryption finalization failed");
    }
    plaintext_len += len;
    EVP_CIPHER_CTX_free(ctx);

    return std::string((char*)plaintext, plaintext_len);
}

std::string Encryption::encryptRSA(const std::string& plaintext, const std::string& publicKeyPath) {
    FILE *fp = fopen(publicKeyPath.c_str(), "rb");
    if (!fp) {
        throw std::runtime_error("Cannot open public key file");
    }

    RSA *rsa = PEM_read_RSA_PUBKEY(fp, nullptr, nullptr, nullptr);
    fclose(fp);
    
    if (!rsa) {
        throw std::runtime_error("Failed to read public key");
    }

    unsigned char ciphertext[RSA_size(rsa)];
    int ciphertext_len = RSA_public_encrypt(plaintext.length(),
                                           (unsigned char*)plaintext.c_str(),
                                           ciphertext,
                                           rsa,
                                           RSA_PKCS1_OAEP_PADDING);
    RSA_free(rsa);

    if (ciphertext_len == -1) {
        throw std::runtime_error("RSA encryption failed");
    }

    return bytesToHex(ciphertext, ciphertext_len);
}

std::string Encryption::decryptRSA(const std::string& ciphertext, const std::string& privateKeyPath) {
    FILE *fp = fopen(privateKeyPath.c_str(), "rb");
    if (!fp) {
        throw std::runtime_error("Cannot open private key file");
    }

    RSA *rsa = PEM_read_RSAPrivateKey(fp, nullptr, nullptr, nullptr);
    fclose(fp);
    
    if (!rsa) {
        throw std::runtime_error("Failed to read private key");
    }

    auto ct = hexToBytes(ciphertext);
    unsigned char plaintext[RSA_size(rsa)];
    int plaintext_len = RSA_private_decrypt(ct.size(),
                                           ct.data(),
                                           plaintext,
                                           rsa,
                                           RSA_PKCS1_OAEP_PADDING);
    RSA_free(rsa);

    if (plaintext_len == -1) {
        throw std::runtime_error("RSA decryption failed");
    }

    return std::string((char*)plaintext, plaintext_len);
}

std::string Encryption::encryptBlowfish(const std::string& plaintext, const std::string& key) {
    // Using EVP for Blowfish
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    unsigned char iv[EVP_MAX_IV_LENGTH];
    unsigned char ciphertext[plaintext.length() + EVP_MAX_BLOCK_LENGTH];
    int len = 0;
    int ciphertext_len = 0;

    if (!RAND_bytes(iv, sizeof(iv))) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Failed to generate IV");
    }

    if (!EVP_EncryptInit_ex(ctx, EVP_bf_cbc(), nullptr, 
                           (unsigned char*)key.c_str(), iv)) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Blowfish encryption initialization failed");
    }

    if (!EVP_EncryptUpdate(ctx, ciphertext, &len, 
                          (unsigned char*)plaintext.c_str(), plaintext.length())) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Blowfish encryption failed");
    }
    ciphertext_len = len;

    if (!EVP_EncryptFinal_ex(ctx, ciphertext + len, &len)) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Blowfish encryption finalization failed");
    }
    ciphertext_len += len;
    EVP_CIPHER_CTX_free(ctx);

    return bytesToHex(iv, sizeof(iv)) + bytesToHex(ciphertext, ciphertext_len);
}

std::string Encryption::decryptBlowfish(const std::string& ciphertext, const std::string& key) {
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    unsigned char plaintext[ciphertext.length()];
    int len = 0;
    int plaintext_len = 0;

    std::string ivHex = ciphertext.substr(0, EVP_MAX_IV_LENGTH * 2);
    std::string ctHex = ciphertext.substr(EVP_MAX_IV_LENGTH * 2);
    
    auto iv = hexToBytes(ivHex);
    auto ct = hexToBytes(ctHex);

    if (!EVP_DecryptInit_ex(ctx, EVP_bf_cbc(), nullptr, 
                           (unsigned char*)key.c_str(), iv.data())) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Blowfish decryption initialization failed");
    }

    if (!EVP_DecryptUpdate(ctx, plaintext, &len, ct.data(), ct.size())) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Blowfish decryption failed");
    }
    plaintext_len = len;

    if (!EVP_DecryptFinal_ex(ctx, plaintext + len, &len)) {
        EVP_CIPHER_CTX_free(ctx);
        throw std::runtime_error("Blowfish decryption finalization failed");
    }
    plaintext_len += len;
    EVP_CIPHER_CTX_free(ctx);

    return std::string((char*)plaintext, plaintext_len);
}

void Encryption::generateRSAKeyPair(const std::string& publicKeyPath,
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

std::string Encryption::generateRandomKey(int keySize) {
    unsigned char key[keySize];
    if (!RAND_bytes(key, keySize)) {
        throw std::runtime_error("Failed to generate random key");
    }
    return bytesToHex(key, keySize);
}

} // namespace crypto
