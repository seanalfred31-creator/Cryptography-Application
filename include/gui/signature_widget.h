#ifndef SIGNATURE_WIDGET_H
#define SIGNATURE_WIDGET_H

#include <QWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>

class SignatureWidget : public QWidget {
    Q_OBJECT

public:
    SignatureWidget(QWidget *parent = nullptr);

private:
    void setupUI();
    void connectSignals();

    QLineEdit *privateKeyInput;
    QLineEdit *publicKeyInput;
    QTextEdit *dataEdit;
    QTextEdit *signatureEdit;
    QPushButton *generateKeysButton;
    QPushButton *signButton;
    QPushButton *verifyButton;
    QPushButton *copySignatureButton;
    QPushButton *clearButton;
    QPushButton *browsePrivateKeyButton;
    QPushButton *browsePublicKeyButton;
    QLabel *verificationResultLabel;

private slots:
    void onGenerateKeys();
    void onSign();
    void onVerify();
    void onCopySignature();
    void onClear();
    void onBrowsePrivateKey();
    void onBrowsePublicKey();
};

#endif // SIGNATURE_WIDGET_H
