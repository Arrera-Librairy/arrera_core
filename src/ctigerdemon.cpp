#include "ctigerdemon.h"

CTigerDemon::CTigerDemon(const QString &name, const QString &version, QObject *parent)
    : QObject(parent)
    , offline_version(version)
    , name_soft(name)
{
}

QString CTigerDemon::get_version() const
{
    return offline_version;
}

void CTigerDemon::checkUpdate()
{
    const int status = set_online_version();

    if (status != 1) {
        emit updateError(status);
        return;
    }

    if (offline_version == QLatin1String("dev")) {
        emit updateResult(false, online_version);
    } else if (online_version != offline_version && !online_version.isEmpty()) {
        emit updateResult(true, online_version);
    } else {
        emit updateResult(false, online_version);
    }
}

bool CTigerDemon::sate_connection()
{
    QNetworkAccessManager manager;
    QNetworkRequest request{QUrl(url)};
    QNetworkReply *reply = manager.head(request);
    QEventLoop loop;
    bool timedOut = false;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QTimer timer;
    timer.setSingleShot(true);
    QObject::connect(&timer, &QTimer::timeout, &loop, [&]() {
        timedOut = true;
        reply->abort();
        loop.quit();
    });
    timer.start(2000);
    loop.exec();
    const bool isConnected = !timedOut && (reply->error() == QNetworkReply::NoError);
    reply->deleteLater();
    return isConnected;
}

int CTigerDemon::set_online_version()
{
    /*
     *  1 : OK (Connecté, JSON lu, logiciel trouvé et version récupérée)
     * -1 : Pas internet
     * -2 : Autre (Erreur réseau, JSON invalide, ou logiciel introuvable)
     */

    if (!sate_connection()) {
        return -1;
    }

    QNetworkAccessManager mgr(this);
    QNetworkRequest req(url);
    QNetworkReply *reply = mgr.get(req);

    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError) {
        reply->deleteLater();
        return -2;
    }

    const QByteArray data = reply->readAll();
    reply->deleteLater();

    const QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return -2;
    }

    const QJsonObject root = doc.object();
    bool softwareFound = false;

    const QStringList categories = {QStringLiteral("application"), QStringLiteral("assistants")};

    for (const QString &category : categories) {
        if (root.contains(category) && root[category].isArray()) {
            const QJsonArray array = root[category].toArray();

            for (int i = 0; i < array.size(); ++i) {
                const QJsonObject item = array[i].toObject();

                if (item[QStringLiteral("name")].toString() == name_soft) {
                    online_version = item[QStringLiteral("version")].toString();
                    softwareFound = true;
                    break;
                }
            }
        }

        if (softwareFound) {
            break;
        }
    }

    return softwareFound ? 1 : -2;
}
