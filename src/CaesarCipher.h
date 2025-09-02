#ifndef CAESARCIPHER_H
#define CAESARCIPHER_H

#include "Cipher.h"

class CaesarCipher : public Cipher {
public:
    QString name() const override { return "Caesar Cipher"; }
    QString keyHint() const override { return "Numeric shift (e.g., 3)"; }
    QString encrypt(const QString& plain, const QString& key, QString& error) override;
    QString decrypt(const QString& cipher, const QString& key, QString& error) override;
private:
    int parseShift(const QString& key, QString& error) const;
    QChar shiftChar(QChar ch, int shift) const;
};

#endif // CAESARCIPHER_H
