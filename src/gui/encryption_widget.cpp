#include "gui/encryption_widget.h"
#include "crypto/encryption.h"
#include "crypto/hashing.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QClipboard>
#include <QApplication>

EncryptionWidget::EncryptionWidget(QWidget *parent)
    : QWidget(parent),
      algorithmCombo(new QComboBox(this)),
      keyInput(new QLineEdit(this)),
      plaintextEdit(new QTextEdit(this)),
      ciphertextEdit(new QTextEdit(this)),
      encryptButton(new QPushButton("Encrypt", this)),
      generateKeyButton(new QPushButton("Generate Key", this)),
      copyButton(new QPushButton("Copy Ciphertext", this)),
      clearButton(new QPushButton("Clear", this)) {
    
    setupUI();
    connectSignals();
}

void EncryptionWidget::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Algorithm selection
    QHBoxLayout *algoLayout = new QHBoxLayout();
    algoLayout->addWidget(new QLabel("Algorithm:"));
    algorithmCombo->addItem("AES-256");
    algorithmCombo->addItem("Blowfish");
    algorithmCombo->addItem("RSA");
    algoLayout->addWidget(algorithmCombo);
    algoLayout->addStretch();
    mainLayout->addLayout(algoLayout);
    
    // Key input
    QHBoxLayout *keyLayout = new QHBoxLayout();
    keyLayout->addWidget(new QLabel("Key:"));
    keyInput->setPlaceholderText("Enter encryption key or generate one");
    keyLayout->addWidget(keyInput);
    keyLayout->addWidget(generateKeyButton);
    mainLayout->addLayout(keyLayout);
    
    // Plaintext
    mainLayout->addWidget(new QLabel("Plaintext:"));
    plaintextEdit->setPlaceholderText("Enter text to encrypt");
    mainLayout->addWidget(plaintextEdit);
    
    // Encrypt button
    mainLayout->addWidget(encryptButton);
    
    // Ciphertext
    mainLayout->addWidget(new QLabel("Ciphertext:"));
    ciphertextEdit->setReadOnly(true);
    ciphertextEdit->setPlaceholderText("Encrypted text will appear here");
    mainLayout->addWidget(ciphertextEdit);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(copyButton);
    buttonLayout->addWidget(clearButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    setLayout(mainLayout);
}

void EncryptionWidget::connectSignals() {
    connect(encryptButton, &QPushButton::clicked, this, &EncryptionWidget::onEncrypt);
    connect(generateKeyButton, &QPushButton::clicked, this, &EncryptionWidget::onGenerateKey);
    connect(copyButton, &QPushButton::clicked, this, &EncryptionWidget::onCopy);
    connect(clearButton, &QPushButton::clicked, this, &EncryptionWidget::onClear);
    connect(algorithmCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EncryptionWidget::onAlgorithmChanged);
}

void EncryptionWidget::onEncrypt() {
    try {
        QString algorithm = algorithmCombo->currentText();
        QString key = keyInput->text();
        QString plaintext = plaintextEdit->toPlainText();
        
        if (key.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter or generate a key");
            return;
        }
        
        if (plaintext.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter text to encrypt");
            return;
        }
        
        std::string ciphertext;
        
        if (algorithm == "AES-256") {
            ciphertext = crypto::Encryption::encryptAES(plaintext.toStdString(), key.toStdString());
        } else if (algorithm == "Blowfish") {
            ciphertext = crypto::Encryption::encryptBlowfish(plaintext.toStdString(), key.toStdString());
        } else if (algorithm == "RSA") {
            QMessageBox::information(this, "Info", "RSA encryption requires a public key file path");
            return;
        }
        
        ciphertextEdit->setText(QString::fromStdString(ciphertext));
        QMessageBox::information(this, "Success", "Encryption completed successfully");
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString("Encryption failed: %1").arg(e.what()));
    }
}

void EncryptionWidget::onGenerateKey() {
    try {
        int keySize = 32; // 256 bits for AES
        std::string key = crypto::Encryption::generateRandomKey(keySize);
        keyInput->setText(QString::fromStdString(key));
        QMessageBox::information(this, "Success", "Key generated successfully");
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString("Key generation failed: %1").arg(e.what()));
    }
}

void EncryptionWidget::onCopy() {
    QString ciphertext = ciphertextEdit->toPlainText();
    if (!ciphertext.isEmpty()) {
        QApplication::clipboard()->setText(ciphertext);
        QMessageBox::information(this, "Success", "Ciphertext copied to clipboard");
    } else {
        QMessageBox::warning(this, "Error", "No ciphertext to copy");
    }
}

void EncryptionWidget::onClear() {
    plaintextEdit->clear();
    ciphertextEdit->clear();
    keyInput->clear();
}

void EncryptionWidget::onAlgorithmChanged(int index) {
    Q_UNUSED(index);
    // Update UI based on selected algorithm if needed
}
