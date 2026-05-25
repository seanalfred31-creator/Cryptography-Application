// Example: Using Secure Storage

#include <iostream>
#include <string>
#include <fstream>
#include "../include/crypto/secure_storage.h"

int main() {
    try {
        // Example 1: Create a test file
        std::cout << "=== Secure Storage Example ===" << std::endl;
        std::cout << "\n1. Creating test file..." << std::endl;
        
        std::string test_content = "This is sensitive data that needs to be protected.\n"
                                  "It contains confidential information.\n"
                                  "Only authorized users should access it.";
        
        std::ofstream test_file("sensitive.txt");
        test_file << test_content;
        test_file.close();
        
        std::cout << "✓ Test file created: sensitive.txt" << std::endl;
        std::cout << "Content: " << test_content << std::endl;
        
        // Example 2: Encrypt and Save File
        std::cout << "\n2. Encrypting and saving file..." << std::endl;
        
        std::string password = "MyStrongPassword123!";
        bool encrypt_success = crypto::SecureStorage::encryptAndSaveFile(
            "sensitive.txt",
            "sensitive.txt.enc",
            password
        );
        
        if (encrypt_success) {
            std::cout << "✓ File encrypted successfully" << std::endl;
            std::cout << "Encrypted file: sensitive.txt.enc" << std::endl;
        } else {
            std::cerr << "✗ Encryption failed" << std::endl;
            return 1;
        }
        
        // Example 3: Load and Decrypt File
        std::cout << "\n3. Loading and decrypting file..." << std::endl;
        
        bool decrypt_success = crypto::SecureStorage::loadAndDecryptFile(
            "sensitive.txt.enc",
            "sensitive_decrypted.txt",
            password
        );
        
        if (decrypt_success) {
            std::cout << "✓ File decrypted successfully" << std::endl;
            std::cout << "Decrypted file: sensitive_decrypted.txt" << std::endl;
            
            // Verify content
            std::ifstream decrypted_file("sensitive_decrypted.txt");
            std::string decrypted_content((std::istreambuf_iterator<char>(decrypted_file)),
                                         std::istreambuf_iterator<char>());
            decrypted_file.close();
            
            if (decrypted_content == test_content) {
                std::cout << "✓ Content matches original" << std::endl;
            } else {
                std::cout << "✗ Content mismatch" << std::endl;
            }
        } else {
            std::cerr << "✗ Decryption failed" << std::endl;
            return 1;
        }
        
        // Example 4: Wrong Password
        std::cout << "\n4. Testing with wrong password..." << std::endl;
        
        bool wrong_password_result = crypto::SecureStorage::loadAndDecryptFile(
            "sensitive.txt.enc",
            "sensitive_wrong.txt",
            "WrongPassword"
        );
        
        std::cout << "Result with wrong password: " << (wrong_password_result ? "Success" : "Failed") << std::endl;
        
        // Example 5: Key Derivation
        std::cout << "\n5. Key derivation from password..." << std::endl;
        
        std::string salt = "RandomSalt123";
        std::string derived_key = crypto::SecureStorage::deriveKeyFromPassword(
            password,
            salt,
            100000  // iterations
        );
        
        std::cout << "✓ Key derived from password" << std::endl;
        std::cout << "Derived key: " << derived_key.substr(0, 32) << "..." << std::endl;
        
        // Example 6: Multiple Files
        std::cout << "\n6. Encrypting multiple files..." << std::endl;
        
        // Create multiple test files
        std::vector<std::string> files = {"file1.txt", "file2.txt", "file3.txt"};
        
        for (int i = 0; i < files.size(); ++i) {
            std::ofstream f(files[i]);
            f << "Sensitive content " << (i + 1);
            f.close();
        }
        
        // Encrypt all files
        for (const auto& file : files) {
            std::string encrypted_file = file + ".enc";
            bool success = crypto::SecureStorage::encryptAndSaveFile(
                file,
                encrypted_file,
                password
            );
            
            if (success) {
                std::cout << "✓ Encrypted: " << file << " -> " << encrypted_file << std::endl;
            }
        }
        
        // Example 7: Practical Use Case
        std::cout << "\n7. Practical Use Case: Database Backup" << std::endl;
        
        std::string backup_content = "DATABASE_BACKUP\n"
                                    "user1:hash1\n"
                                    "user2:hash2\n"
                                    "user3:hash3\n";
        
        std::ofstream backup_file("database_backup.sql");
        backup_file << backup_content;
        backup_file.close();
        
        std::string backup_password = "SecureBackupPassword2024!";
        
        bool backup_encrypted = crypto::SecureStorage::encryptAndSaveFile(
            "database_backup.sql",
            "database_backup.sql.enc",
            backup_password
        );
        
        if (backup_encrypted) {
            std::cout << "✓ Database backup encrypted" << std::endl;
            std::cout << "Encrypted backup: database_backup.sql.enc" << std::endl;
        }
        
        // Restore backup
        bool backup_restored = crypto::SecureStorage::loadAndDecryptFile(
            "database_backup.sql.enc",
            "database_backup_restored.sql",
            backup_password
        );
        
        if (backup_restored) {
            std::cout << "✓ Database backup restored" << std::endl;
        }
        
        std::cout << "\n✓ All secure storage examples completed successfully!" << std::endl;
        
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
