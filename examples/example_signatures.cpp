// Example: Using Digital Signatures

#include <iostream>
#include <string>
#include "../include/crypto/digital_signature.h"

int main() {
    try {
        // Example 1: Generate Key Pair
        std::cout << "=== Digital Signature Example ===" << std::endl;
        std::cout << "\n1. Generating RSA key pair..." << std::endl;
        
        crypto::DigitalSignature::generateSignatureKeyPair(
            "example_public.pem",
            "example_private.pem",
            2048
        );
        
        std::cout << "✓ Key pair generated:" << std::endl;
        std::cout << "  - Public key: example_public.pem" << std::endl;
        std::cout << "  - Private key: example_private.pem" << std::endl;
        
        // Example 2: Sign Data
        std::cout << "\n2. Signing data..." << std::endl;
        
        std::string data = "This is an important document that needs to be signed.";
        std::cout << "Data: " << data << std::endl;
        
        std::string signature = crypto::DigitalSignature::signData(
            data,
            "example_private.pem"
        );
        
        std::cout << "✓ Signature generated:" << std::endl;
        std::cout << "Signature: " << signature.substr(0, 64) << "..." << std::endl;
        
        // Example 3: Verify Signature (Valid)
        std::cout << "\n3. Verifying signature (with original data)..." << std::endl;
        
        bool is_valid = crypto::DigitalSignature::verifySignature(
            data,
            signature,
            "example_public.pem"
        );
        
        std::cout << "Result: " << (is_valid ? "✓ VALID" : "✗ INVALID") << std::endl;
        
        // Example 4: Verify Signature (Invalid - Modified Data)
        std::cout << "\n4. Verifying signature (with modified data)..." << std::endl;
        
        std::string modified_data = "This is a MODIFIED document.";
        std::cout << "Modified Data: " << modified_data << std::endl;
        
        bool is_invalid = crypto::DigitalSignature::verifySignature(
            modified_data,
            signature,
            "example_public.pem"
        );
        
        std::cout << "Result: " << (is_invalid ? "✓ VALID" : "✗ INVALID") << std::endl;
        
        // Example 5: Multiple Signatures
        std::cout << "\n5. Signing multiple documents..." << std::endl;
        
        std::string doc1 = "Document 1";
        std::string doc2 = "Document 2";
        std::string doc3 = "Document 3";
        
        std::string sig1 = crypto::DigitalSignature::signData(doc1, "example_private.pem");
        std::string sig2 = crypto::DigitalSignature::signData(doc2, "example_private.pem");
        std::string sig3 = crypto::DigitalSignature::signData(doc3, "example_private.pem");
        
        std::cout << "✓ Signed 3 documents" << std::endl;
        
        // Verify all
        bool all_valid = 
            crypto::DigitalSignature::verifySignature(doc1, sig1, "example_public.pem") &&
            crypto::DigitalSignature::verifySignature(doc2, sig2, "example_public.pem") &&
            crypto::DigitalSignature::verifySignature(doc3, sig3, "example_public.pem");
        
        std::cout << "✓ All signatures verified: " << (all_valid ? "YES" : "NO") << std::endl;
        
        // Example 6: Practical Use Case
        std::cout << "\n6. Practical Use Case: Email Authentication" << std::endl;
        
        std::string email_content = "From: alice@example.com\nTo: bob@example.com\nSubject: Important\n\nThis is an important email.";
        std::string email_signature = crypto::DigitalSignature::signData(
            email_content,
            "example_private.pem"
        );
        
        std::cout << "Email signed by Alice" << std::endl;
        
        // Bob verifies
        bool email_valid = crypto::DigitalSignature::verifySignature(
            email_content,
            email_signature,
            "example_public.pem"
        );
        
        std::cout << "Bob verifies: " << (email_valid ? "✓ Email is authentic" : "✗ Email is forged") << std::endl;
        
        std::cout << "\n✓ All digital signature examples completed successfully!" << std::endl;
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
