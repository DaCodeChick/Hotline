#include "views/member_list_widget.h"
#include "core/application.h"
#include "core/matrix_client.h"
#include "core/demo_data.h"
#include <QVBoxLayout>
#include <QLabel>
#include <Quotient/room.h>
#include <Quotient/roommember.h>

namespace HotlineConnect {

MemberListWidget::MemberListWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void MemberListWidget::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    
    // Header
    auto *header = new QLabel("Members");
    header->setStyleSheet("font-weight: bold; padding: 10px; background-color: #e5e7eb;");
    layout->addWidget(header);
    
    // Member list
    m_memberList = new QListWidget();
    m_memberList->setStyleSheet("border: none;");
    layout->addWidget(m_memberList);
}

void MemberListWidget::setCurrentRoom(const QString &roomId)
{
    m_currentRoomId = roomId;
    refreshMembers();
}

void MemberListWidget::refreshMembers()
{
    m_memberList->clear();
    
    if (m_currentRoomId.isEmpty()) {
        return;
    }
    
    auto *app = Application::instance();
    
    // Demo mode: show mock members
    if (app->isDemoMode()) {
        auto *demoData = app->demoData();
        const auto *room = demoData->findRoom(m_currentRoomId);
        
        if (!room) {
            return;
        }
        
        // Add demo members
        QList<QString> sortedMembers = room->members;
        std::sort(sortedMembers.begin(), sortedMembers.end());
        
        for (const auto &memberId : sortedMembers) {
            // Extract display name from member ID
            QString displayName = memberId;
            if (memberId.startsWith("@")) {
                int colonIdx = memberId.indexOf(':');
                if (colonIdx > 0) {
                    displayName = memberId.mid(1, colonIdx - 1);
                    displayName[0] = displayName[0].toUpper(); // Capitalize first letter
                }
            }
            
            auto *item = new QListWidgetItem(displayName);
            item->setToolTip(memberId);
            m_memberList->addItem(item);
        }
        
        return;
    }
    
    // Real Matrix mode
    auto *client = app->matrixClient();
    auto rooms = client->rooms();
    
    Quotient::Room *currentRoom = nullptr;
    for (auto *room : rooms) {
        if (room->id() == m_currentRoomId) {
            currentRoom = room;
            break;
        }
    }
    
    if (!currentRoom) {
        return;
    }
    
    // Get joined members
    auto members = currentRoom->joinedMembers();
    
    // Sort by display name
    std::sort(members.begin(), members.end(), 
        [](const Quotient::RoomMember &a, const Quotient::RoomMember &b) {
            return a.displayName().toLower() < b.displayName().toLower();
        });
    
    // Add to list
    for (const auto &member : members) {
        QString displayName = member.displayName();
        if (displayName.isEmpty()) {
            displayName = member.id();
        }
        
        auto *item = new QListWidgetItem(displayName);
        item->setToolTip(member.id());
        m_memberList->addItem(item);
    }
}

} // namespace HotlineConnect
