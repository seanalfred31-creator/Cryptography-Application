#ifndef DIGITAL_SIGNATURE_H
#define DIGITAL_SIGNATURE_H

#include <string>

namespace crypto {

class DigitalSignature {
public:
    // Sign data with private key
    static std::string signData(const std::string& data, const std::string& privateKeyPath);
    
    // Verify signature with public key
    static bool verifySignature(const std::string& data, 
                               const std::string& signature,
                               const std::string& publicKeyPath);
    
    // Generate signature key pair
    static void generateSignatureKeyPair(const std::string& publicKeyPath,
                                        const std::string& privateKeyPath,
                                        int keySize = 2048);
};

} // namespace crypto

#endif // DIGITAL_SIGNATURE_H
