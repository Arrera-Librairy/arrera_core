#ifndef CTIGERDEMON_H
#define CTIGERDEMON_H

#include <QEventLoop>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QObject>
#include <QString>
#include <QTimer>
#include <QUrl>

class CTigerDemon : public QObject
{
    Q_OBJECT
public:
    explicit CTigerDemon(const QString &name, const QString &version, QObject *parent = nullptr);
    void checkUpdate();
    QString get_version() const;

private:
    QJsonObject contenuJSON;
    QString offline_version;
    QString online_version;
    QString name_soft;
    QString url = QStringLiteral("https://raw.githubusercontent.com/Arrera-Software/distribution/refs/heads/main/index.json");

private:
    bool sate_connection();
    int set_online_version();

signals:
    void updateResult(bool hasUpdate, const QString &newVersion);
    void updateError(int errorCode);
};

#endif // CTIGERDEMON_H
