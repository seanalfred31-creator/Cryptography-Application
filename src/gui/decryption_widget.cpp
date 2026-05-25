#include "gui/decryption_widget.h"
#include "crypto/encryption.h"
#include "crypto/secure_storage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QClipboard>
#include <QApplication>
#include <QFileDialog>
#include <fstream>

DecryptionWidget::DecryptionWidget(QWidget *parent)
    : QWidget(parent),
      algorithmCombo(new QComboBox(this)),
      keyInput(new QLineEdit(this)),
      ciphertextEdit(new QTextEdit(this)),
      plaintextEdit(new QTextEdit(this)),
      decryptButton(new QPushButton("Decrypt", this)),
      copyButton(new QPushButton("Copy Plaintext", this)),
      clearButton(new QPushButton("Clear", this)),
      loadFileButton(new QPushButton("Load Encrypted File", this)),
      saveFileButton(new QPushButton("Save Decrypted File", this)) {
    
    setupUI();
    connectSignals();
}

void DecryptionWidget::setupUI() {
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
    keyInput->setPlaceholderText("Enter decryption key");
    keyLayout->addWidget(keyInput);
    mainLayout->addLayout(keyLayout);
    
    // File operations
    QHBoxLayout *fileLayout = new QHBoxLayout();
    fileLayout->addWidget(loadFileButton);
    fileLayout->addWidget(saveFileButton);
    fileLayout->addStretch();
    mainLayout->addLayout(fileLayout);
    
    // Ciphertext
    mainLayout->addWidget(new QLabel("Ciphertext:"));
    ciphertextEdit->setPlaceholderText("Enter ciphertext to decrypt");
    mainLayout->addWidget(ciphertextEdit);
    
    // Decrypt button
    mainLayout->addWidget(decryptButton);
    
    // Plaintext
    mainLayout->addWidget(new QLabel("Plaintext:"));
    plaintextEdit->setReadOnly(true);
    plaintextEdit->setPlaceholderText("Decrypted text will appear here");
    mainLayout->addWidget(plaintextEdit);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(copyButton);
    buttonLayout->addWidget(clearButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    setLayout(mainLayout);
}

void DecryptionWidget::connectSignals() {
    connect(decryptButton, &QPushButton::clicked, this, &DecryptionWidget::onDecrypt);
    connect(copyButton, &QPushButton::clicked, this, &DecryptionWidget::onCopy);
    connect(clearButton, &QPushButton::clicked, this, &DecryptionWidget::onClear);
    connect(loadFileButton, &QPushButton::clicked, this, &DecryptionWidget::onLoadFile);
    connect(saveFileButton, &QPushButton::clicked, this, &DecryptionWidget::onSaveFile);
    connect(algorithmCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DecryptionWidget::onAlgorithmChanged);
}

void DecryptionWidget::onDecrypt() {
    try {
        QString algorithm = algorithmCombo->currentText();
        QString key = keyInput->text();
        QString ciphertext = ciphertextEdit->toPlainText();
        
        if (key.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter the decryption key");
            return;
        }
        
        if (ciphertext.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter ciphertext to decrypt");
            return;
        }
        
        std::string plaintext;
        
        if (algorithm == "AES-256") {
            plaintext = crypto::Encryption::decryptAES(ciphertext.toStdString(), key.toStdString());
        } else if (algorithm == "Blowfish") {
            plaintext = crypto::Encryption::decryptBlowfish(ciphertext.toStdString(), key.toStdString());
        } else if (algorithm == "RSA") {
            QMessageBox::information(this, "Info", "RSA decryption requires a private key file path");
            return;
        }
        
        plaintextEdit->setText(QString::fromStdString(plaintext));
        QMessageBox::information(this, "Success", "Decryption completed successfully");
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString("Decryption failed: %1").arg(e.what()));
    }
}

void DecryptionWidget::onCopy() {
    QString plaintext = plaintextEdit->toPlainText();
    if (!plaintext.isEmpty()) {
        QApplication::clipboard()->setText(plaintext);
        QMessageBox::information(this, "Success", "Plaintext copied to clipboard");
    } else {
        QMessageBox::warning(this, "Error", "No plaintext to copy");
    }
}

void DecryptionWidget::onClear() {
    ciphertextEdit->clear();
    plaintextEdit->clear();
    keyInput->clear();
}

void DecryptionWidget::onLoadFile() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open Encrypted File", "",
                                                    "Encrypted Files (*.enc);;All Files (*)");
    if (!fileName.isEmpty()) {
        try {
            std::ifstream file(fileName.toStdString(), std::ios::binary);
            if (!file) {
                QMessageBox::warning(this, "Error", "Cannot open file");
                return;
            }
            
            std::stringstream buffer;
            buffer << file.rdbuf();
            ciphertextEdit->setText(QString::fromStdString(buffer.str()));
            file.close();
            
            QMessageBox::information(this, "Success", "File loaded successfully");
        } catch (const std::exception &e) {
            QMessageBox::critical(this, "Error", QString("Failed to load file: %1").arg(e.what()));
        }
    }
}

void DecryptionWidget::onSaveFile() {
    QString plaintext = plaintextEdit->toPlainText();
    if (plaintext.isEmpty()) {
        QMessageBox::warning(this, "Error", "No plaintext to save");
        return;
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, "Save Decrypted File", "",
                                                    "Text Files (*.txt);;All Files (*)");
    if (!fileName.isEmpty()) {
        try {
            std::ofstream file(fileName.toStdString(), std::ios::binary);
            if (!file) {
                QMessageBox::warning(this, "Error", "Cannot create file");
                return;
            }
            
            file << plaintext.toStdString();
            file.close();
            
            QMessageBox::information(this, "Success", "File saved successfully");
        } catch (const std::exception &e) {
            QMessageBox::critical(this, "Error", QString("Failed to save file: %1").arg(e.what()));
        }
    }
}

void DecryptionWidget::onAlgorithmChanged(int index) {
    Q_UNUSED(index);
    // Update UI based on selected algorithm if needed
}
