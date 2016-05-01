#include <QDebug>
#include <QTime>
#include <QDate>
#include <QCryptographicHash>
#include <QDir>
#include <QProcess>
#include <math.h>

#include "common.h"

#define PIN_FILE "pin"

#ifdef __linux__
    #define NEW_LINE "\n"
#else
    #define NEW_LINE "\r\n"
#endif

Common g_common;

bool Common::openLogFile()
{
    m_logName = QString("%1_%2_%3").arg(LOG_FILE).arg(QDate::currentDate().toString("dd.MM.yyyy")).arg(QTime::currentTime().toString("hh.mm.ss"));
    m_log.setFileName(m_logName);

    if( !m_log.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text))
    {
        Common::printError(QString("Common::init(): Error opening LOG file %1").arg(LOG_FILE));
        return false;
    }

    return true;
}

Common::Common()
{
    QDir d("./");
    d.mkdir(LOG_DIR);


    openLogFile();
}

Common::~Common()
{
    compressLog();
}

void Common::compressLog()
{
    m_log.close();

    QProcess processZip;
    processZip.start(QString("gzip %1").arg(m_logName));
    if( !processZip.waitForStarted())
    {
        Common::printError("Cannot start compressing log file!");
    }else
    if( !processZip.waitForFinished())
    {
        Common::printError("Cannot finish compressing log file!");
    }

    m_log.remove();
}

bool Common::m_isPrinting = false;

void Common::print(const QString& str)
{
    if( Common::m_isPrinting )
        return;

    Common::m_isPrinting = true;

    qDebug() << str;
    QString timeStamp = QTime::currentTime().toString("[HH:mm:ss:zzz]");
    QString dateStamp = QDate::currentDate().toString("[dd.MM.yyyy]");
    QString all = QString("%1%2%3\n").arg(dateStamp).arg(timeStamp).arg(str);
    m_log.write(all.toUtf8());
    // m_log.flush(); WARNING! flush somethimes crash!! Do not use it

    if( m_log.pos() > LOG_SIZE_MAX )
    {
        compressLog();
        openLogFile();
    }

    Common::m_isPrinting = false;
}

void Common::printInfo(const QString& infoString)
{
    QString str( QString("Info:%1").arg(infoString));
    g_common.print(str);
}

void Common::printWarning(const QString& warningString)
{
    QString str( QString("Warning:%1").arg(warningString));
    g_common.print(str);
}

void Common::printError(const QString &errorString)
{
    QString str( QString("Error:%1").arg(errorString));
    g_common.print(str);
}

QString Common::getPinCrypted()
{
    QFile f(PIN_FILE);
    if( !f.open(QIODevice::ReadOnly))
    {
        printError("Common::getPinCrypted(): PIN file cannot be opened!");
        return QString();
    }
    QByteArray ba = f.readAll().toHex();
    return QString::fromUtf8(ba.data(), ba.size());
}

int Common::setPin(QString pin, bool isMustBeCrypted)
{
    QFile f(PIN_FILE);
    if( !f.open(QIODevice::WriteOnly))
    {
        printError("Common::setPinCrypted(): PIN file cannot be opened for write!");
        return 0;
    }

    if( isMustBeCrypted )
        pin = QCryptographicHash::hash( pin.toLatin1(), QCryptographicHash::Sha256).toHex();

    return f.write(pin.toUtf8());
}

bool Common::randProb(float prob)
{
    return prob > ((float)rand() / (float)RAND_MAX);
}
