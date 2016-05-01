#ifndef COMMON_H
#define COMMON_H

#include <QFile>
#include <QTextStream>
#include <QString>
#include <QStringList>

#define LOG_DIR "./logs/"
#define LOG_FILE LOG_DIR"log"

#define LOG_SIZE_MAX (1024*1024)

class Common
{
    static bool m_isPrinting;

    QString m_logName;
    QFile m_log;

    bool openLogFile();
    void print(const QString& str);
    void compressLog();
public:
    Common();
    ~Common();
    static void printInfo(const QString& infoString);
    static void printInfo(const char* infoString){ printInfo(QString::fromLatin1(infoString)); }

    static void printWarning(const QString& warningString);
    static void printWarning(const char* infoString){ printWarning(QString::fromLatin1(infoString)); }

    static void printError(const QString& errorString);
    static void printError(const char* errorString){ printError(QString::fromLatin1(errorString)); }
    static QString getPinCrypted();
    static int setPin(QString pin, bool isMustBeCrypted);

    static bool randProb(float prob);

};

#endif // COMMON_H
