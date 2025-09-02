#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QMessageBox>
#include <QFileDialog>

#include "CaesarCipher.h"
#include "AtbashCipher.h"
#include "VigenereCipher.h"
#include "SubstitutionCipher.h"
#include "ColumnarTranspositionCipher.h"
#include "XORCipher.h"
#include "FileHandler.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow) {
    ui->setupUi(this);
    setupCiphers();

    connect(ui->comboCipher, &QComboBox::currentIndexChanged,
            this, &MainWindow::onCipherChanged);
    connect(ui->btnEncrypt, &QPushButton::clicked,
            this, &MainWindow::onEncryptClicked);
    connect(ui->btnDecrypt, &QPushButton::clicked,
            this, &MainWindow::onDecryptClicked);
    connect(ui->btnLoad, &QPushButton::clicked,
            this, &MainWindow::onLoadClicked);
    connect(ui->btnSave, &QPushButton::clicked,
            this, &MainWindow::onSaveClicked);

    ui->comboCipher->setCurrentIndex(0);
    updateKeyField();
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::setupCiphers(){
    ciphers.emplace_back(std::make_unique<CaesarCipher>());
    ciphers.emplace_back(std::make_unique<AtbashCipher>());
    ciphers.emplace_back(std::make_unique<VigenereCipher>());
    ciphers.emplace_back(std::make_unique<SubstitutionCipher>());
    ciphers.emplace_back(std::make_unique<ColumnarTranspositionCipher>());
    ciphers.emplace_back(std::make_unique<XORCipher>());

    ui->comboCipher->clear();
    for(auto& c: ciphers) ui->comboCipher->addItem(c->name());
}

Cipher* MainWindow::currentCipher() const {
    int idx = ui->comboCipher->currentIndex();
    if(idx<0 || idx >= (int)ciphers.size()) return nullptr;
    return ciphers[idx].get();
}

void MainWindow::onCipherChanged(int){
    updateKeyField();
}

void MainWindow::updateKeyField(){
    Cipher* c = currentCipher();
    if(!c) return;
    ui->inputKey->setPlaceholderText(c->keyHint());
    ui->inputKey->setEnabled(c->needsKey());
    if(!c->needsKey()) ui->inputKey->clear();
}

void MainWindow::showError(const QString& msg){
    QMessageBox::warning(this, "Error", msg);
    statusBar()->showMessage(msg, 3000);
}

void MainWindow::onEncryptClicked(){
    Cipher* c = currentCipher();
    if(!c) return;
    QString err;
    QString text = ui->inputMessage->toPlainText();
    QString key = ui->inputKey->text();
    if(c->needsKey() && key.isEmpty()){
        showError("Please enter a key.");
        return;
    }
    QString out = c->encrypt(text, key, err);
    if(!err.isEmpty()) { showError(err); return; }
    ui->outputResult->setPlainText(out);
}

void MainWindow::onDecryptClicked(){
    Cipher* c = currentCipher();
    if(!c) return;
    QString err;
    QString text = ui->outputResult->toPlainText();
    QString key = ui->inputKey->text();
    if(c->needsKey() && key.isEmpty()){
        showError("Please enter a key.");
        return;
    }
    QString out = c->decrypt(text, key, err);
    if(!err.isEmpty()) { showError(err); return; }
    ui->outputResult->setPlainText(out);
}

void MainWindow::onLoadClicked(){
    QString path = QFileDialog::getOpenFileName(this, "Open Text", QString(), "Text Files (*.txt);;All Files (*)");
    if(path.isEmpty()) return;
    QString err; QString data = FileHandler::loadText(path, err);
    if(!err.isEmpty()){ showError(err); return; }
    ui->inputMessage->setPlainText(data);
}

void MainWindow::onSaveClicked(){
    QString path = QFileDialog::getSaveFileName(this, "Save Result", QString(), "Text Files (*.txt);;All Files (*)");
    if(path.isEmpty()) return;
    QString err; bool ok = FileHandler::saveText(path, ui->outputResult->toPlainText(), err);
    if(!ok){ showError(err); return; }
    statusBar()->showMessage("Saved.", 2000);
}
