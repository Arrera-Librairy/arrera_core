#include "csocketclient.h"

CArreraClient::CArreraClient(const QString &pnameSoft, QObject *parent)
    : QObject(parent)
    , m_nameSoft(pnameSoft)
{
    connect(&m_socketClient, &QWebSocket::connected, this, &CArreraClient::onConnected);
    connect(&m_socketClient, &QWebSocket::disconnected, this, &CArreraClient::onDisconnected);
    connect(&m_socketClient, &QWebSocket::textMessageReceived, this, &CArreraClient::onMessageReceived);
    connect(&m_socketClient, &QWebSocket::errorOccurred, this, &CArreraClient::onError);
}

CArreraClient::~CArreraClient()
{
    if (isServerConnected()) {
        m_socketClient.close();
    }
}

void CArreraClient::connectToServeur(const QString &url)
{
    m_socketClient.open(QUrl(url));
}

void CArreraClient::disconnectFromServer()
{
    m_socketClient.close();
}

bool CArreraClient::sendMessage(const QString &message)
{
    if (!isServerConnected()) {
        return false;
    }
    m_socketClient.sendTextMessage(message);
    return true;
}

void CArreraClient::onConnected()
{
    m_socketClient.sendTextMessage(QStringLiteral("namesoft %1\n").arg(m_nameSoft));
    emit connectionEstablished();
}

void CArreraClient::onDisconnected()
{
    emit connectionClosed();
}

void CArreraClient::onMessageReceived(const QString &message)
{
    emit messageReceived(message);

    if (message != QLatin1String("Message Received") && !message.isEmpty()) {
        m_socketClient.sendTextMessage(QStringLiteral("Message Received"));
    }
}

void CArreraClient::onError(QAbstractSocket::SocketError error)
{
    Q_UNUSED(error);
    emit errorOccurred(m_socketClient.errorString());
}
