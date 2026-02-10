#include "core/matrix_client.h"
#include <Quotient/connection.h>
#include <Quotient/room.h>
#include <Quotient/user.h>
#include <Quotient/csapi/create_room.h>
#include <Quotient/csapi/joining.h>
#include <Quotient/events/roommessageevent.h>
#include <QDebug>

using namespace Quotient;

namespace HotlineConnect {

MatrixClient::MatrixClient(QObject *parent)
    : QObject(parent)
{
}

MatrixClient::~MatrixClient()
{
    if (m_connection) {
        m_connection->stopSync();
    }
}

bool MatrixClient::isConnected() const
{
    return m_isConnected;
}

QString MatrixClient::userId() const
{
    return m_connection ? m_connection->userId() : QString();
}

QString MatrixClient::homeserver() const
{
    return m_connection ? m_connection->homeserver().toString() : QString();
}

void MatrixClient::login(const QString &homeserver, const QString &username, const QString &password)
{
    qDebug() << "Attempting login to" << homeserver << "as" << username;
    
    m_connection = std::make_unique<Connection>(QUrl(homeserver));
    
    connect(m_connection.get(), &Connection::connected, this, &MatrixClient::onLoginCompleted);
    connect(m_connection.get(), &Connection::loginError, this, &MatrixClient::onLoginFailed);
    connect(m_connection.get(), &Connection::syncDone, this, &MatrixClient::onSyncDone);
    connect(m_connection.get(), &Connection::newRoom, this, &MatrixClient::newRoom);
    
    m_connection->loginWithPassword(username, password, QString(), QString());
}

void MatrixClient::logout()
{
    if (m_connection) {
        m_connection->logout();
        m_connection.reset();
        m_isConnected = false;
        emit disconnected();
    }
}

void MatrixClient::startSync()
{
    if (m_connection && m_isConnected) {
        qDebug() << "Starting Matrix sync...";
        m_connection->sync();
    }
}

void MatrixClient::stopSync()
{
    if (m_connection) {
        m_connection->stopSync();
    }
}

QList<Room*> MatrixClient::rooms() const
{
    if (!m_connection) {
        return {};
    }
    
    QList<Room*> roomList;
    for (auto *room : m_connection->allRooms()) {
        roomList.append(room);
    }
    return roomList;
}

void MatrixClient::createRoom(const QString &name, const QString &topic, bool isPublic)
{
    if (!m_connection || !m_isConnected) {
        qWarning() << "Cannot create room: not connected";
        return;
    }
    
    qDebug() << "Creating room:" << name;
    
    auto job = m_connection->createRoom(
        isPublic ? Connection::PublishRoom : Connection::UnpublishRoom,
        QString(), // alias
        name,
        topic,
        QStringList() // invite list
    );
    
    connect(job, &CreateRoomJob::success, this, [this, job, name]() {
        qDebug() << "Room created successfully:" << name << "ID:" << job->roomId();
    });
    
    connect(job, &CreateRoomJob::failure, this, [name]() {
        qWarning() << "Failed to create room:" << name;
    });
}

void MatrixClient::joinRoom(const QString &roomIdOrAlias)
{
    if (!m_connection || !m_isConnected) {
        qWarning() << "Cannot join room: not connected";
        return;
    }
    
    qDebug() << "Joining room:" << roomIdOrAlias;
    
    auto job = m_connection->joinRoom(roomIdOrAlias);
    
    connect(job, &JoinRoomJob::success, this, [this, job, roomIdOrAlias]() {
        qDebug() << "Joined room successfully:" << roomIdOrAlias << "ID:" << job->roomId();
    });
    
    connect(job, &JoinRoomJob::failure, this, [roomIdOrAlias]() {
        qWarning() << "Failed to join room:" << roomIdOrAlias;
    });
}

void MatrixClient::leaveRoom(const QString &roomId)
{
    if (!m_connection || !m_isConnected) {
        return;
    }
    
    auto *room = m_connection->room(roomId);
    if (room) {
        room->leaveRoom();
    }
}

void MatrixClient::sendTextMessage(const QString &roomId, const QString &message)
{
    if (!m_connection || !m_isConnected) {
        qWarning() << "Cannot send message: not connected";
        return;
    }
    
    auto *room = m_connection->room(roomId);
    if (!room) {
        qWarning() << "Room not found:" << roomId;
        return;
    }
    
    room->postText(message);
}

void MatrixClient::onLoginCompleted()
{
    qDebug() << "Login completed for" << m_connection->userId();
    m_isConnected = true;
    emit connected();
    startSync();
}

void MatrixClient::onLoginFailed(const QString &error)
{
    qWarning() << "Login failed:" << error;
    m_isConnected = false;
    emit loginError(error);
}

void MatrixClient::onSyncDone()
{
    qDebug() << "Sync completed";
    emit syncComplete();
}

} // namespace HotlineConnect
