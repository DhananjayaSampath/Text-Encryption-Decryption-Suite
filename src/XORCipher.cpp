#include "XORCipher.h"
#include <QByteArray>

int XORCipher::parseKey(const QString& key, QString& error) const {
    if(key.isEmpty()){ error="XOR key required."; return 0; }
    bool ok=false; int val = key.toInt(&ok);
    if(ok) return val & 0xFF;
    // use first character
    return key[0].toLatin1() & 0xFF;
}

QString XORCipher::encrypt(const QString& plain, const QString& k, QString& error){
    int kbyte = parseKey(k,error); if(!error.isEmpty()) return QString();
    QByteArray data = plain.toUtf8();
    for(int i=0;i<data.size();++i) data[i] = data[i] ^ (char)kbyte;
    return QString::fromLatin1(data.toBase64());
}
QString XORCipher::decrypt(const QString& cipher, const QString& k, QString& error){
    int kbyte = parseKey(k,error); if(!error.isEmpty()) return QString();
    QByteArray raw = QByteArray::fromBase64(cipher.toLatin1());
    for(int i=0;i<raw.size();++i) raw[i] = raw[i] ^ (char)kbyte;
    return QString::fromUtf8(raw);
}
