#include "views/main_window.h"
#include "views/room_list_widget.h"
#include "views/chat_view_widget.h"
#include "views/member_list_widget.h"
#include "views/create_room_dialog.h"
#include "views/join_room_dialog.h"
#include "core/application.h"
#include "core/settings.h"
#include "core/matrix_client.h"
#include <QMenuBar>
#include <QAction>
#include <QSplitter>
#include <QVBoxLayout>
#include <QMessageBox>

namespace HotlineConnect {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Hotline Connect 2.0");
    resize(1200, 700);
    
    setupUi();
    setupMenuBar();
    loadSettings();
}

void MainWindow::setupUi()
{
    // Create central widget with splitter
    m_splitter = new QSplitter(Qt::Horizontal);
    
    // Room list (left sidebar)
    m_roomList = new RoomListWidget();
    m_roomList->setMinimumWidth(250);
    m_roomList->setMaximumWidth(400);
    m_splitter->addWidget(m_roomList);
    
    // Chat view (main area)
    m_chatView = new ChatViewWidget();
    m_splitter->addWidget(m_chatView);
    
    // Member list (right sidebar)
    m_memberList = new MemberListWidget();
    m_memberList->setMinimumWidth(180);
    m_memberList->setMaximumWidth(300);
    m_splitter->addWidget(m_memberList);
    
    // Set splitter sizes - room list and member list don't stretch, chat view does
    m_splitter->setStretchFactor(0, 0);
    m_splitter->setStretchFactor(1, 1);
    m_splitter->setStretchFactor(2, 0);
    
    setCentralWidget(m_splitter);
    
    // Connect signals
    connect(m_roomList, &RoomListWidget::roomSelected, this, &MainWindow::onRoomSelected);
    connect(m_roomList, &RoomListWidget::createRoomRequested, this, &MainWindow::onCreateRoomRequested);
    connect(m_roomList, &RoomListWidget::joinRoomRequested, this, &MainWindow::onJoinRoomRequested);
    
    // Auto-refresh chat view and member list on sync
    auto *client = Application::instance()->matrixClient();
    connect(client, &MatrixClient::syncComplete, m_chatView, &ChatViewWidget::refreshMessages);
    connect(client, &MatrixClient::syncComplete, m_memberList, &MemberListWidget::refreshMembers);
}

void MainWindow::setupMenuBar()
{
    auto *fileMenu = menuBar()->addMenu("&File");
    
    auto *logoutAction = fileMenu->addAction("&Logout");
    connect(logoutAction, &QAction::triggered, this, &MainWindow::onLogoutRequested);
    
    fileMenu->addSeparator();
    
    auto *quitAction = fileMenu->addAction("&Quit");
    quitAction->setShortcut(QKeySequence::Quit);
    connect(quitAction, &QAction::triggered, this, &QWidget::close);
}

void MainWindow::loadSettings()
{
    auto *settings = Application::instance()->settings();
    restoreGeometry(settings->windowGeometry());
}

void MainWindow::saveSettings()
{
    auto *settings = Application::instance()->settings();
    settings->saveWindowGeometry(saveGeometry());
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveSettings();
    QMainWindow::closeEvent(event);
}

void MainWindow::onRoomSelected(const QString &roomId)
{
    m_chatView->setCurrentRoom(roomId);
    m_memberList->setCurrentRoom(roomId);
}

void MainWindow::onCreateRoomRequested()
{
    CreateRoomDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString name = dialog.roomName();
        if (name.isEmpty()) {
            QMessageBox::warning(this, "Invalid Input", "Room name cannot be empty");
            return;
        }
        
        QString topic = dialog.roomTopic();
        bool isPublic = dialog.isPublic();
        
        auto *client = Application::instance()->matrixClient();
        client->createRoom(name, topic, isPublic);
        
        QMessageBox::information(this, "Room Created", 
            QString("Creating room '%1'...").arg(name));
    }
}

void MainWindow::onJoinRoomRequested()
{
    JoinRoomDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        QString roomId = dialog.roomId();
        if (roomId.isEmpty()) {
            QMessageBox::warning(this, "Invalid Input", "Room ID cannot be empty");
            return;
        }
        
        auto *client = Application::instance()->matrixClient();
        client->joinRoom(roomId);
        
        QMessageBox::information(this, "Joining Room", 
            QString("Attempting to join room '%1'...").arg(roomId));
    }
}

void MainWindow::onLogoutRequested()
{
    auto reply = QMessageBox::question(
        this,
        "Logout",
        "Are you sure you want to logout?",
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        Application::instance()->matrixClient()->logout();
        close();
    }
}

} // namespace HotlineConnect
