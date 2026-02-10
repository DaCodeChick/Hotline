#pragma once

#include <QObject>
#include <QString>
#include <QList>
#include <QDateTime>

namespace HotlineConnect {

/**
 * Mock data structure for demo mode
 */
struct DemoMessage {
    QString sender;
    QString displayName;
    QString content;
    QDateTime timestamp;
};

struct DemoRoom {
    QString id;
    QString name;
    QString topic;
    QList<QString> members;
    QList<DemoMessage> messages;
};

/**
 * Demo mode data provider
 * Provides mock Matrix rooms and messages for testing without a real server
 */
class DemoData : public QObject
{
    Q_OBJECT

public:
    explicit DemoData(QObject *parent = nullptr);
    ~DemoData() override = default;

    // Get demo rooms
    QList<DemoRoom> rooms() const { return m_rooms; }
    
    // Find room by ID
    const DemoRoom* findRoom(const QString &roomId) const;

private:
    void initializeDemoData();
    
    QList<DemoRoom> m_rooms;
};

} // namespace HotlineConnect
