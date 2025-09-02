#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <QString>

namespace FileHandler {
    QString loadText(const QString& path, QString& error);
    bool saveText(const QString& path, const QString& text, QString& error);
}

#endif // FILEHANDLER_H
