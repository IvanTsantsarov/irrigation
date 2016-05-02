#ifndef COMMON_H
#define COMMON_H

#include <QFile>
#include <QTextStream>
#include <QString>
#include <QStringList>

#define APP_NAME "Cirrig 0.1a"

#define BORDER 0
#define MESSAGE_TEXT_SIZE 22
#define MESSAGE_BLINK_INTERVAL 500

#define MESSAGE_COLOR_INFO QColor(0, 255, 0)
#define MESSAGE_COLOR_WARNING QColor(255, 250, 250)
#define MESSAGE_COLOR_ERROR QColor(255, 0, 0)

#define COLOR_SELECT QColor(255, 255, 255)
#define COLOR_BACK QColor(0, 0, 0)
#define COLOR_DISABLED QColor(80, 80, 80)

#define Z_BACK 10
#define Z_FRONT 100

#define DATA_KEY_PARCEL 1


#define LOG_DIR "./logs/"
#define LOG_FILE LOG_DIR"log"

#define LOG_SIZE_MAX (1024*1024)

#define qv2ptr(PtrType, qV) ((PtrType*) qV.value<void *>())
#define ptr2qv(ptr) qVariantFromValue((void *) (ptr))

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
