#pragma once

#include <QWidget>
#include <QListWidget>
#include <QPushButton>

namespace HotlineConnect {

/**
 * Room list sidebar widget
 */
class RoomListWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RoomListWidget(QWidget *parent = nullptr);
    ~RoomListWidget() override = default;

    void refreshRooms();

signals:
    void roomSelected(const QString &roomId);
    void createRoomRequested();
    void joinRoomRequested();

private slots:
    void onRoomClicked(QListWidgetItem *item);
    void onCreateRoomClicked();
    void onJoinRoomClicked();

private:
    void setupUi();

    QListWidget *m_roomListView = nullptr;
    QPushButton *m_createRoomButton = nullptr;
    QPushButton *m_joinRoomButton = nullptr;
};

} // namespace HotlineConnect
