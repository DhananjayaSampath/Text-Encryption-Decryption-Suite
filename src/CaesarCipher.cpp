#include "CaesarCipher.h"
#include <QtGlobal>

int CaesarCipher::parseShift(const QString& key, QString& error) const {
    bool ok=false; int s = key.trimmed().toInt(&ok);
    if(!ok){ error="Caesar key must be an integer."; return 0; }
    s%=26; if(s<0) s+=26; return s;
}

QChar CaesarCipher::shiftChar(QChar ch, int shift) const {
    if(ch.isUpper()) return QChar('A' + (ch.unicode()-'A'+shift+26)%26);
    if(ch.isLower()) return QChar('a' + (ch.unicode()-'a'+shift+26)%26);
    return ch;
}

QString CaesarCipher::encrypt(const QString& plain, const QString& key, QString& error){
    int s=parseShift(key,error); if(!error.isEmpty()) return QString();
    QString out; out.reserve(plain.size());
    for(QChar c: plain) out.append(shiftChar(c,s));
    return out;
}
QString CaesarCipher::decrypt(const QString& text, const QString& key, QString& error){
    int s=parseShift(key,error); if(!error.isEmpty()) return QString();
    QString out; out.reserve(text.size());
    for(QChar c: text) out.append(shiftChar(c,-s));
    return out;
}
