#ifndef ENCRYPTION_WIDGET_H
#define ENCRYPTION_WIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>

class EncryptionWidget : public QWidget {
    Q_OBJECT

public:
    EncryptionWidget(QWidget *parent = nullptr);

private:
    void setupUI();
    void connectSignals();

    QComboBox *algorithmCombo;
    QLineEdit *keyInput;
    QTextEdit *plaintextEdit;
    QTextEdit *ciphertextEdit;
    QPushButton *encryptButton;
    QPushButton *generateKeyButton;
    QPushButton *copyButton;
    QPushButton *clearButton;

private slots:
    void onEncrypt();
    void onGenerateKey();
    void onCopy();
    void onClear();
    void onAlgorithmChanged(int index);
};

#endif // ENCRYPTION_WIDGET_H
