#include "csetting.h"

CSetting::CSetting()
    : fileOpen(false)
    , fileCreated(false)
    , settings(nullptr)
{
}

CSetting::CSetting(const QString &namesoft)
    : fileOpen(false)
    , fileCreated(false)
    , settings(nullptr)
{
    const int os = checkOS();
    QString file;

    if (os == 3 || os == 2) {
        const QString standardFolder = QStandardPaths::writableLocation(QStandardPaths::HomeLocation);
        const QString configFolder = standardFolder + "/.config/" + namesoft;
        QDir().mkpath(configFolder);
        file = configFolder + "/config.ini";
    } else if (os == 1) {
        const QString standardFolder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(standardFolder);
        file = standardFolder + "\\config.ini";
    } else {
        file = namesoft + ".ini";
    }

    QFileInfo checkFile(file);
    if (!checkFile.exists()) {
        QFile newFile(file);
        if (newFile.open(QIODevice::WriteOnly)) {
            newFile.close();
        }
        fileCreated = true;
    }

    emplacementFile = file;
    settings = new QSettings(file, QSettings::IniFormat);
    fileOpen = true;
}

CSetting::~CSetting()
{
    delete settings;
    settings = nullptr;
}

int CSetting::checkOS() const
{
#if defined(Q_OS_WIN)
    return 1;
#elif defined(Q_OS_LINUX)
    return 2;
#elif defined(Q_OS_MACOS)
    return 3;
#else
    return 0;
#endif
}

bool CSetting::getFileCreated() const
{
    return fileCreated;
}

bool CSetting::setValeur(const QString &section, const QString &key, const QString &value)
{
    if (!fileOpen || !settings) return false;
    if (section.isEmpty() || key.isEmpty() || value.isEmpty()) return false;
    settings->setValue(section + "/" + key, value);
    settings->sync();
    return true;
}

QString CSetting::getValeur(const QString &section, const QString &key) const
{
    if (!fileOpen || !settings) return QStringLiteral("error");
    if (section.isEmpty() || key.isEmpty()) return QStringLiteral("error");
    return settings->value(section + "/" + key, QStringLiteral("error")).toString();
}

QStringList CSetting::getSectionKeys(const QString &section) const
{
    if (!fileOpen || !settings) return QStringList();
    settings->beginGroup(section);
    const QStringList keys = settings->childKeys();
    settings->endGroup();
    return keys;
}

bool CSetting::supprValeur(const QString &section, const QString &key)
{
    if (!fileOpen || !settings) return false;
    if (section.isEmpty() || key.isEmpty()) return false;
    settings->remove(section + "/" + key);
    settings->sync();
    return true;
}
