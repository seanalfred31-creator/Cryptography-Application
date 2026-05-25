#include "gui/main_window.h"
#include "gui/encryption_widget.h"
#include "gui/decryption_widget.h"
#include "gui/signature_widget.h"
#include <QVBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      tabWidget(new QTabWidget(this)),
      encryptionWidget(std::make_unique<EncryptionWidget>()),
      decryptionWidget(std::make_unique<DecryptionWidget>()),
      signatureWidget(std::make_unique<SignatureWidget>()) {
    
    setupUI();
    createMenuBar();
    connectSignals();
    
    setWindowTitle("Cryptography Application");
    setGeometry(100, 100, 1000, 700);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUI() {
    tabWidget->addTab(encryptionWidget.get(), "Encryption");
    tabWidget->addTab(decryptionWidget.get(), "Decryption");
    tabWidget->addTab(signatureWidget.get(), "Digital Signatures");
    
    setCentralWidget(tabWidget);
}

void MainWindow::createMenuBar() {
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);
    
    // File menu
    QMenu *fileMenu = menuBar->addMenu("&File");
    QAction *exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &MainWindow::onExit);
    
    // Help menu
    QMenu *helpMenu = menuBar->addMenu("&Help");
    QAction *aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onAbout);
}

void MainWindow::connectSignals() {
    // Additional signal connections can be added here
}

void MainWindow::onAbout() {
    QMessageBox::about(this, "About Cryptography Application",
        "Cryptography Application v1.0\n\n"
        "A comprehensive tool for encryption, decryption, and digital signatures.\n\n"
        "Supported Algorithms:\n"
        "- Encryption: AES, RSA, Blowfish\n"
        "- Hashing: MD5, SHA-256, SHA-512\n"
        "- Digital Signatures: RSA-based\n\n"
        "Built with OpenSSL and Qt5");
}

void MainWindow::onExit() {
    QApplication::quit();
}
