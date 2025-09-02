#ifndef COLUMNARTRANSPOSITIONCIPHER_H
#define COLUMNARTRANSPOSITIONCIPHER_H

#include "Cipher.h"
#include <QVector>

class ColumnarTranspositionCipher : public Cipher {
public:
    QString name() const override { return "Columnar Transposition Cipher"; }
    QString keyHint() const override { return "Keyword or numbers"; }
    QString encrypt(const QString& plain, const QString& key, QString& error) override;
    QString decrypt(const QString& cipher, const QString& key, QString& error) override;
private:
    QVector<int> order(const QString& key, QString& error) const;
};

#endif // COLUMNARTRANSPOSITIONCIPHER_H
