#include "gui/signature_widget.h"
#include "crypto/digital_signature.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QClipboard>
#include <QApplication>
#include <QFileDialog>
#include <QGroupBox>

SignatureWidget::SignatureWidget(QWidget *parent)
    : QWidget(parent),
      privateKeyInput(new QLineEdit(this)),
      publicKeyInput(new QLineEdit(this)),
      dataEdit(new QTextEdit(this)),
      signatureEdit(new QTextEdit(this)),
      generateKeysButton(new QPushButton("Generate Key Pair", this)),
      signButton(new QPushButton("Sign Data", this)),
      verifyButton(new QPushButton("Verify Signature", this)),
      copySignatureButton(new QPushButton("Copy Signature", this)),
      clearButton(new QPushButton("Clear", this)),
      browsePrivateKeyButton(new QPushButton("Browse", this)),
      browsePublicKeyButton(new QPushButton("Browse", this)),
      verificationResultLabel(new QLabel("", this)) {
    
    setupUI();
    connectSignals();
}

void SignatureWidget::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // Key generation group
    QGroupBox *keyGroup = new QGroupBox("Key Management", this);
    QVBoxLayout *keyLayout = new QVBoxLayout(keyGroup);
    
    QHBoxLayout *privateKeyLayout = new QHBoxLayout();
    privateKeyLayout->addWidget(new QLabel("Private Key:"));
    privateKeyInput->setPlaceholderText("Path to private key file");
    privateKeyLayout->addWidget(privateKeyInput);
    privateKeyLayout->addWidget(browsePrivateKeyButton);
    keyLayout->addLayout(privateKeyLayout);
    
    QHBoxLayout *publicKeyLayout = new QHBoxLayout();
    publicKeyLayout->addWidget(new QLabel("Public Key:"));
    publicKeyInput->setPlaceholderText("Path to public key file");
    publicKeyLayout->addWidget(publicKeyInput);
    publicKeyLayout->addWidget(browsePublicKeyButton);
    keyLayout->addLayout(publicKeyLayout);
    
    keyLayout->addWidget(generateKeysButton);
    mainLayout->addWidget(keyGroup);
    
    // Data input
    mainLayout->addWidget(new QLabel("Data to Sign:"));
    dataEdit->setPlaceholderText("Enter data to sign or verify");
    mainLayout->addWidget(dataEdit);
    
    // Sign button
    mainLayout->addWidget(signButton);
    
    // Signature display
    mainLayout->addWidget(new QLabel("Signature:"));
    signatureEdit->setReadOnly(true);
    signatureEdit->setPlaceholderText("Signature will appear here");
    mainLayout->addWidget(signatureEdit);
    
    // Verify button
    mainLayout->addWidget(verifyButton);
    
    // Verification result
    verificationResultLabel->setStyleSheet("color: blue; font-weight: bold;");
    mainLayout->addWidget(verificationResultLabel);
    
    // Action buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(copySignatureButton);
    buttonLayout->addWidget(clearButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    mainLayout->addStretch();
    setLayout(mainLayout);
}

void SignatureWidget::connectSignals() {
    connect(generateKeysButton, &QPushButton::clicked, this, &SignatureWidget::onGenerateKeys);
    connect(signButton, &QPushButton::clicked, this, &SignatureWidget::onSign);
    connect(verifyButton, &QPushButton::clicked, this, &SignatureWidget::onVerify);
    connect(copySignatureButton, &QPushButton::clicked, this, &SignatureWidget::onCopySignature);
    connect(clearButton, &QPushButton::clicked, this, &SignatureWidget::onClear);
    connect(browsePrivateKeyButton, &QPushButton::clicked, this, &SignatureWidget::onBrowsePrivateKey);
    connect(browsePublicKeyButton, &QPushButton::clicked, this, &SignatureWidget::onBrowsePublicKey);
}

void SignatureWidget::onGenerateKeys() {
    QString privateKeyPath = QFileDialog::getSaveFileName(this, "Save Private Key", "",
                                                          "Private Key Files (*.pem);;All Files (*)");
    if (privateKeyPath.isEmpty()) {
        return;
    }
    
    QString publicKeyPath = QFileDialog::getSaveFileName(this, "Save Public Key", "",
                                                         "Public Key Files (*.pem);;All Files (*)");
    if (publicKeyPath.isEmpty()) {
        return;
    }
    
    try {
        crypto::DigitalSignature::generateSignatureKeyPair(publicKeyPath.toStdString(),
                                                          privateKeyPath.toStdString(),
                                                          2048);
        privateKeyInput->setText(privateKeyPath);
        publicKeyInput->setText(publicKeyPath);
        QMessageBox::information(this, "Success", "Key pair generated successfully");
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString("Key generation failed: %1").arg(e.what()));
    }
}

void SignatureWidget::onSign() {
    try {
        QString privateKeyPath = privateKeyInput->text();
        QString data = dataEdit->toPlainText();
        
        if (privateKeyPath.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please specify a private key file");
            return;
        }
        
        if (data.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter data to sign");
            return;
        }
        
        std::string signature = crypto::DigitalSignature::signData(data.toStdString(),
                                                                   privateKeyPath.toStdString());
        signatureEdit->setText(QString::fromStdString(signature));
        verificationResultLabel->setText("");
        QMessageBox::information(this, "Success", "Data signed successfully");
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString("Signing failed: %1").arg(e.what()));
    }
}

void SignatureWidget::onVerify() {
    try {
        QString publicKeyPath = publicKeyInput->text();
        QString data = dataEdit->toPlainText();
        QString signature = signatureEdit->toPlainText();
        
        if (publicKeyPath.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please specify a public key file");
            return;
        }
        
        if (data.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter data to verify");
            return;
        }
        
        if (signature.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please enter a signature to verify");
            return;
        }
        
        bool isValid = crypto::DigitalSignature::verifySignature(data.toStdString(),
                                                                signature.toStdString(),
                                                                publicKeyPath.toStdString());
        
        if (isValid) {
            verificationResultLabel->setText("✓ Signature is VALID");
            verificationResultLabel->setStyleSheet("color: green; font-weight: bold;");
            QMessageBox::information(this, "Success", "Signature is valid");
        } else {
            verificationResultLabel->setText("✗ Signature is INVALID");
            verificationResultLabel->setStyleSheet("color: red; font-weight: bold;");
            QMessageBox::warning(this, "Warning", "Signature is invalid");
        }
    } catch (const std::exception &e) {
        QMessageBox::critical(this, "Error", QString("Verification failed: %1").arg(e.what()));
    }
}

void SignatureWidget::onCopySignature() {
    QString signature = signatureEdit->toPlainText();
    if (!signature.isEmpty()) {
        QApplication::clipboard()->setText(signature);
        QMessageBox::information(this, "Success", "Signature copied to clipboard");
    } else {
        QMessageBox::warning(this, "Error", "No signature to copy");
    }
}

void SignatureWidget::onClear() {
    dataEdit->clear();
    signatureEdit->clear();
    verificationResultLabel->setText("");
}

void SignatureWidget::onBrowsePrivateKey() {
    QString fileName = QFileDialog::getOpenFileName(this, "Select Private Key", "",
                                                    "PEM Files (*.pem);;All Files (*)");
    if (!fileName.isEmpty()) {
        privateKeyInput->setText(fileName);
    }
}

void SignatureWidget::onBrowsePublicKey() {
    QString fileName = QFileDialog::getOpenFileName(this, "Select Public Key", "",
                                                    "PEM Files (*.pem);;All Files (*)");
    if (!fileName.isEmpty()) {
        publicKeyInput->setText(fileName);
    }
}
