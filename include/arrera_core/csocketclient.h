#ifndef CSOCKETCLIENT_H
#define CSOCKETCLIENT_H

#include <QAbstractSocket>
#include <QObject>
#include <QUrl>
#include <QWebSocket>

class CArreraClient : public QObject
{
    Q_OBJECT
private:
    QWebSocket m_socketClient;
    QString m_nameSoft;

public:
    explicit CArreraClient(const QString &pnameSoft = QString(), QObject *parent = nullptr);
    ~CArreraClient() override;

    void connectToServeur(const QString &url);
    bool sendMessage(const QString &message);
    void disconnectFromServer();

    bool isServerConnected() const
    {
        return m_socketClient.state() == QAbstractSocket::ConnectedState;
    }

signals:
    void messageReceived(const QString &message);
    void connectionEstablished();
    void connectionClosed();
    void errorOccurred(const QString &errorString);

private slots:
    void onConnected();
    void onDisconnected();
    void onMessageReceived(const QString &message);
    void onError(QAbstractSocket::SocketError error);
};

#endif // CSOCKETCLIENT_H
