#ifndef VIGENERECIPHER_H
#define VIGENERECIPHER_H

#include "Cipher.h"

class VigenereCipher : public Cipher {
public:
    QString name() const override { return "Vigenere Cipher"; }
    QString keyHint() const override { return "Keyword (letters only)"; }
    QString encrypt(const QString& plain, const QString& key, QString& error) override;
    QString decrypt(const QString& cipher, const QString& key, QString& error) override;
private:
    QString cleanKey(const QString& key, QString& error) const;
};

#endif // VIGENERECIPHER_H
