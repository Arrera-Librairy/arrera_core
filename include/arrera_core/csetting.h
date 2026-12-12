#ifndef CSETTING_H
#define CSETTING_H

#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>
#include <QString>
#include <QStringList>

class CSetting
{
private:
    bool fileOpen;
    bool fileCreated;
    QString emplacementFile;
    QSettings *settings;

public:
    CSetting();
    explicit CSetting(const QString &namesoft);
    ~CSetting();

    bool getFileCreated() const;
    bool setValeur(const QString &section, const QString &key, const QString &value);
    QString getValeur(const QString &section, const QString &key) const;
    bool supprValeur(const QString &section, const QString &key);
    QStringList getSectionKeys(const QString &section) const;
    int checkOS() const;
};

#endif // CSETTING_H
