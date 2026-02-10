#pragma once

#include <QMainWindow>
#include <QSplitter>

namespace HotlineConnect {

class RoomListWidget;
class ChatViewWidget;
class MemberListWidget;

/**
 * Main application window
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onRoomSelected(const QString &roomId);
    void onCreateRoomRequested();
    void onJoinRoomRequested();
    void onLogoutRequested();

private:
    void setupUi();
    void setupMenuBar();
    void loadSettings();
    void saveSettings();

    // UI Components
    QSplitter *m_splitter = nullptr;
    RoomListWidget *m_roomList = nullptr;
    ChatViewWidget *m_chatView = nullptr;
    MemberListWidget *m_memberList = nullptr;
};

} // namespace HotlineConnect
