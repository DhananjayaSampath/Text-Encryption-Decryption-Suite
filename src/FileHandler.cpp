#include "FileHandler.h"
#include <QFile>
#include <QTextStream>

QString FileHandler::loadText(const QString& path, QString& error){
    QFile f(path);
    if(!f.open(QIODevice::ReadOnly | QIODevice::Text)){
        error = "Failed to open file for reading.";
        return QString();
    }
    QTextStream in(&f);
    QString data = in.readAll();
    f.close();
    return data;
}

bool FileHandler::saveText(const QString& path, const QString& text, QString& error){
    QFile f(path);
    if(!f.open(QIODevice::WriteOnly | QIODevice::Text)){
        error = "Failed to open file for writing.";
        return false;
    }
    QTextStream out(&f);
    out << text;
    f.close();
    return true;
}
