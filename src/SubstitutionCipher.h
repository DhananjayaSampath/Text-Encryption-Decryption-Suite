#ifndef SUBSTITUTIONCIPHER_H
#define SUBSTITUTIONCIPHER_H

#include "Cipher.h"
#include <array>

class SubstitutionCipher : public Cipher {
public:
    QString name() const override { return "Simple Substitution Cipher"; }
    QString keyHint() const override { return "26-letter mapping (A..Z)"; }
    QString encrypt(const QString& plain, const QString& key, QString& error) override;
    QString decrypt(const QString& cipher, const QString& key, QString& error) override;
private:
    bool buildMaps(const QString& key, std::array<QChar,26>& enc, std::array<QChar,26>& dec, QString& error) const;
};

#endif // SUBSTITUTIONCIPHER_H
