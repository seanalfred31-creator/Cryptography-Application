#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <memory>

class EncryptionWidget;
class DecryptionWidget;
class SignatureWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupUI();
    void createMenuBar();
    void connectSignals();

    QTabWidget *tabWidget;
    std::unique_ptr<EncryptionWidget> encryptionWidget;
    std::unique_ptr<DecryptionWidget> decryptionWidget;
    std::unique_ptr<SignatureWidget> signatureWidget;

private slots:
    void onAbout();
    void onExit();
};

#endif // MAIN_WINDOW_H
