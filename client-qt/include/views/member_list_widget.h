#pragma once

#include <QWidget>
#include <QListWidget>
#include <QString>

namespace HotlineConnect {

/**
 * Widget showing members of the current room
 */
class MemberListWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MemberListWidget(QWidget *parent = nullptr);
    ~MemberListWidget() override = default;

    void setCurrentRoom(const QString &roomId);
    void refreshMembers();

private:
    void setupUi();

    QString m_currentRoomId;
    QListWidget *m_memberList = nullptr;
};

} // namespace HotlineConnect
