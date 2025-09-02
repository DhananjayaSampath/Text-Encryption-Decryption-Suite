#ifndef XORCIPHER_H
#define XORCIPHER_H

#include "Cipher.h"

class XORCipher : public Cipher {
public:
    QString name() const override { return "Simple XOR Cipher"; }
    QString keyHint() const override { return "Single char or number"; }
    QString encrypt(const QString& plain, const QString& key, QString& error) override;
    QString decrypt(const QString& cipher, const QString& key, QString& error) override;
private:
    int parseKey(const QString& key, QString& error) const;
};

#endif // XORCIPHER_H
