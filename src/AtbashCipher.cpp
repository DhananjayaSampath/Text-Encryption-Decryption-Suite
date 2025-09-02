#include "AtbashCipher.h"

QChar AtbashCipher::map(QChar ch) const {
    if (ch.isUpper()) return QChar('Z' - (ch.unicode() - 'A'));
    if (ch.isLower()) return QChar('z' - (ch.unicode() - 'a'));
    return ch;
}
QString AtbashCipher::encrypt(const QString& plain, const QString&, QString&){
    QString out; out.reserve(plain.size());
    for(QChar c: plain) out.append(map(c));
    return out;
}
QString AtbashCipher::decrypt(const QString& text, const QString&, QString&){
    // Atbash is involutive
    return encrypt(text, QString(), *(new QString()));
}
