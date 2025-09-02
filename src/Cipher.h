#ifndef CIPHER_H
#define CIPHER_H

#include <QString>

class Cipher {
public:
    virtual ~Cipher() = default;
    virtual QString name() const = 0;
    virtual bool needsKey() const { return true; }
    virtual QString keyHint() const { return "Enter key"; }
    virtual QString encrypt(const QString& plain, const QString& key, QString& error) = 0;
    virtual QString decrypt(const QString& cipher, const QString& key, QString& error) = 0;
};

#endif // CIPHER_H
