#include "SubstitutionCipher.h"
#include <QSet>

bool SubstitutionCipher::buildMaps(const QString& k, std::array<QChar,26>& enc, std::array<QChar,26>& dec, QString& error) const {
    QString key;
    for(QChar c: k) if(c.isLetter()) key.append(c.toUpper());
    if(key.size()!=26){ error="Key must be 26 letters (A-Z) with no repeats."; return false; }
    QSet<QChar> seen;
    for(int i=0;i<26;i++){
        QChar m = key[i];
        if(seen.contains(m)){ error="Key must not contain duplicate letters."; return false; }
        seen.insert(m);
        enc[i] = m;
        dec[m.unicode()-'A'] = QChar('A'+i);
    }
    return true;
}

QString SubstitutionCipher::encrypt(const QString& plain, const QString& k, QString& error){
    std::array<QChar,26> enc, dec;
    if(!buildMaps(k, enc, dec, error)) return QString();
    QString out; out.reserve(plain.size());
    for(QChar c: plain){
        if(c.isUpper()) out.append(enc[c.unicode()-'A']);
        else if(c.isLower()) out.append(enc[c.unicode()-'a'].toLower());
        else out.append(c);
    }
    return out;
}

QString SubstitutionCipher::decrypt(const QString& text, const QString& k, QString& error){
    std::array<QChar,26> enc, dec;
    if(!buildMaps(k, enc, dec, error)) return QString();
    QString out; out.reserve(text.size());
    for(QChar c: text){
        if(c.isUpper()) out.append(dec[c.unicode()-'A']);
        else if(c.isLower()) out.append(dec[c.unicode()-'a'].toLower());
        else out.append(c);
    }
    return out;
}
