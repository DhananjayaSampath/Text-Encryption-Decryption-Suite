#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>
#include <vector>
#include "Cipher.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onCipherChanged(int index);
    void onEncryptClicked();
    void onDecryptClicked();
    void onLoadClicked();
    void onSaveClicked();

private:
    Ui::MainWindow *ui;
    std::vector<std::unique_ptr<Cipher>> ciphers;
    Cipher* currentCipher() const;
    void showError(const QString& msg);
    void setupCiphers();
    void updateKeyField();
};

#endif // MAINWINDOW_H
