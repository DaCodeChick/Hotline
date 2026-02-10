#include "views/room_list_widget.h"
#include "core/application.h"
#include "core/matrix_client.h"
#include "core/demo_data.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QListWidget>
#include <Quotient/room.h>

namespace HotlineConnect {

RoomListWidget::RoomListWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    refreshRooms();
    
    // Auto-refresh when new rooms are added
    auto *client = Application::instance()->matrixClient();
    connect(client, &MatrixClient::newRoom, this, [this]() {
        refreshRooms();
    });
    connect(client, &MatrixClient::syncComplete, this, [this]() {
        refreshRooms();
    });
}

void RoomListWidget::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    
    // Header
    auto *headerLabel = new QLabel("<h3>Rooms</h3>");
    headerLabel->setStyleSheet("padding: 10px; background-color: #1e293b;");
    layout->addWidget(headerLabel);
    
    // Room list
    m_roomListView = new QListWidget();
    m_roomListView->setStyleSheet("border: none;");
    layout->addWidget(m_roomListView);
    
    // Buttons
    m_createRoomButton = new QPushButton("Create Room");
    m_createRoomButton->setStyleSheet("background-color: #3b82f6; color: white; padding: 8px; border: none;");
    layout->addWidget(m_createRoomButton);
    
    m_joinRoomButton = new QPushButton("Join Room");
    m_joinRoomButton->setStyleSheet("background-color: #475569; color: white; padding: 8px; border: none;");
    layout->addWidget(m_joinRoomButton);
    
    // Connect signals
    connect(m_roomListView, &QListWidget::itemClicked, this, &RoomListWidget::onRoomClicked);
    connect(m_createRoomButton, &QPushButton::clicked, this, &RoomListWidget::onCreateRoomClicked);
    connect(m_joinRoomButton, &QPushButton::clicked, this, &RoomListWidget::onJoinRoomClicked);
}

void RoomListWidget::refreshRooms()
{
    m_roomListView->clear();
    
    auto *app = Application::instance();
    
    // Demo mode: show mock rooms
    if (app->isDemoMode()) {
        auto *demoData = app->demoData();
        auto demoRooms = demoData->rooms();
        
        for (const auto &room : demoRooms) {
            auto *item = new QListWidgetItem(room.name);
            item->setData(Qt::UserRole, room.id);
            m_roomListView->addItem(item);
        }
        return;
    }
    
    // Real Matrix mode
    auto *client = app->matrixClient();
    auto rooms = client->rooms();
    
    for (auto *room : rooms) {
        auto *item = new QListWidgetItem(room->displayName());
        item->setData(Qt::UserRole, room->id());
        m_roomListView->addItem(item);
    }
}

void RoomListWidget::onRoomClicked(QListWidgetItem *item)
{
    QString roomId = item->data(Qt::UserRole).toString();
    emit roomSelected(roomId);
}

void RoomListWidget::onCreateRoomClicked()
{
    emit createRoomRequested();
}

void RoomListWidget::onJoinRoomClicked()
{
    emit joinRoomRequested();
}

} // namespace HotlineConnect
