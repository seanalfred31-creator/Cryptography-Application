#ifndef DECRYPTION_WIDGET_H
#define DECRYPTION_WIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>

class DecryptionWidget : public QWidget {
    Q_OBJECT

public:
    DecryptionWidget(QWidget *parent = nullptr);

private:
    void setupUI();
    void connectSignals();

    QComboBox *algorithmCombo;
    QLineEdit *keyInput;
    QTextEdit *ciphertextEdit;
    QTextEdit *plaintextEdit;
    QPushButton *decryptButton;
    QPushButton *copyButton;
    QPushButton *clearButton;
    QPushButton *loadFileButton;
    QPushButton *saveFileButton;

private slots:
    void onDecrypt();
    void onCopy();
    void onClear();
    void onLoadFile();
    void onSaveFile();
    void onAlgorithmChanged(int index);
};

#endif // DECRYPTION_WIDGET_H
