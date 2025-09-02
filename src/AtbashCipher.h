#ifndef ATBASHCIPHER_H
#define ATBASHCIPHER_H

#include "Cipher.h"

class AtbashCipher : public Cipher {
public:
    QString name() const override { return "Atbash Cipher"; }
    bool needsKey() const override { return false; }
    QString keyHint() const override { return "No key needed"; }
    QString encrypt(const QString& plain, const QString& key, QString& error) override;
    QString decrypt(const QString& cipher, const QString& key, QString& error) override;
private:
    QChar map(QChar ch) const;
};

#endif // ATBASHCIPHER_H
