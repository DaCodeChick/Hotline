#pragma once

#include <QObject>
#include <QString>
#include <QUrl>
#include <memory>

// Forward declarations for libQuotient
namespace Quotient {
    class Connection;
    class Room;
    class User;
}

namespace HotlineConnect {

/**
 * Matrix protocol client wrapper using libQuotient
 */
class MatrixClient : public QObject
{
    Q_OBJECT

public:
    explicit MatrixClient(QObject *parent = nullptr);
    ~MatrixClient() override;

    // Connection state
    bool isConnected() const;
    QString userId() const;
    QString homeserver() const;

    // Authentication
    void login(const QString &homeserver, const QString &username, const QString &password);
    void logout();

    // Sync
    void startSync();
    void stopSync();

    // Room management
    QList<Quotient::Room*> rooms() const;
    void createRoom(const QString &name, const QString &topic, bool isPublic);
    void joinRoom(const QString &roomIdOrAlias);
    void leaveRoom(const QString &roomId);

    // Messaging
    void sendTextMessage(const QString &roomId, const QString &message);

signals:
    void connected();
    void disconnected();
    void loginError(const QString &error);
    void syncComplete();
    void newRoom(Quotient::Room *room);
    void roomRemoved(const QString &roomId);

private slots:
    void onLoginCompleted();
    void onLoginFailed(const QString &error);
    void onSyncDone();

private:
    std::unique_ptr<Quotient::Connection> m_connection;
    bool m_isConnected = false;
};

} // namespace HotlineConnect
