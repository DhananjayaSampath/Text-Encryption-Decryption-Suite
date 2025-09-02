#include "VigenereCipher.h"

QString VigenereCipher::cleanKey(const QString& k, QString& error) const {
    QString key;
    for(QChar c: k){
        if(c.isLetter()) key.append(c.toUpper());
    }
    if(key.isEmpty()){ error="Vigenere key must contain letters."; }
    return key;
}

QString VigenereCipher::encrypt(const QString& plain, const QString& k, QString& error){
    QString key = cleanKey(k,error); if(!error.isEmpty()) return QString();
    QString out; out.reserve(plain.size());
    int j=0;
    for(QChar c: plain){
        if(c.isLetter()){
            int shift = key[j%key.size()].unicode()-'A';
            if(c.isUpper()) out.append(QChar('A'+(c.unicode()-'A'+shift)%26));
            else out.append(QChar('a'+(c.unicode()-'a'+shift)%26));
            j++;
        } else out.append(c);
    }
    return out;
}

QString VigenereCipher::decrypt(const QString& text, const QString& k, QString& error){
    QString key = cleanKey(k,error); if(!error.isEmpty()) return QString();
    QString out; out.reserve(text.size());
    int j=0;
    for(QChar c: text){
        if(c.isLetter()){
            int shift = key[j%key.size()].unicode()-'A';
            if(c.isUpper()) out.append(QChar('A'+(c.unicode()-'A'-shift+26*1000)%26));
            else out.append(QChar('a'+(c.unicode()-'a'-shift+26*1000)%26));
            j++;
        } else out.append(c);
    }
    return out;
}
