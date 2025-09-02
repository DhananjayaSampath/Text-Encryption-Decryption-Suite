#include "ColumnarTranspositionCipher.h"
#include <algorithm>

QVector<int> ColumnarTranspositionCipher::order(const QString& k, QString& error) const {
    QString key;
    for(QChar c: k){ if(!c.isSpace()) key.append(c); }
    if(key.isEmpty()){ error="Key required."; return {}; }
    int n = key.size();
    QVector<std::pair<QChar,int>> pairs; pairs.reserve(n);
    for(int i=0;i<n;i++) pairs.push_back({key[i].toUpper(), i});
    std::sort(pairs.begin(), pairs.end(), [](auto&a, auto&b){
        if(a.first==b.first) return a.second<b.second;
        return a.first<b.first;
    });
    QVector<int> pos(n);
    for(int rank=0; rank<n; ++rank){
        pos[pairs[rank].second] = rank;
    }
    return pos;
}

QString ColumnarTranspositionCipher::encrypt(const QString& plain, const QString& k, QString& error){
    QVector<int> ord = order(k,error); if(!error.isEmpty()) return QString();
    int cols = ord.size();
    QString text = plain;
    int rows = (text.size()+cols-1)/cols;
    text = text.leftJustified(rows*cols, QLatin1Char(' '));
    QString out;
    for(int c=0;c<cols;c++){
        int colIndex = std::distance(ord.begin(), std::find(ord.begin(), ord.end(), c));
        for(int r=0;r<rows;r++){
            out.append(text[r*cols + colIndex]);
        }
    }
    return out;
}

QString ColumnarTranspositionCipher::decrypt(const QString& cipher, const QString& k, QString& error){
    QVector<int> ord = order(k,error); if(!error.isEmpty()) return QString();
    int cols = ord.size();
    int rows = (cipher.size()+cols-1)/cols;
    QString grid(rows*cols, QLatin1Char(' '));
    int pos=0;
    for(int c=0;c<cols;c++){
        int colIndex = std::distance(ord.begin(), std::find(ord.begin(), ord.end(), c));
        for(int r=0;r<rows;r++){
            if(pos < cipher.size())
                grid[r*cols + colIndex] = cipher[pos++];
        }
    }
    return grid.trimmed();
}
