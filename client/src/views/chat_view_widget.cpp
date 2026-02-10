#include "views/chat_view_widget.h"
#include "core/application.h"
#include "core/matrix_client.h"
#include "core/demo_data.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QScrollBar>
#include <QDateTime>
#include <QMessageBox>
#include <Quotient/room.h>
#include <Quotient/roommember.h>
#include <Quotient/events/event.h>
#include <Quotient/events/roommessageevent.h>

namespace HotlineConnect {

ChatViewWidget::ChatViewWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void ChatViewWidget::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    
    // Message display
    m_messageView = new QTextEdit();
    m_messageView->setReadOnly(true);
    m_messageView->setStyleSheet("border: none; padding: 10px;");
    layout->addWidget(m_messageView);
    
    // Message input area
    auto *inputLayout = new QHBoxLayout();
    inputLayout->setContentsMargins(10, 10, 10, 10);
    
    m_messageInput = new QLineEdit();
    m_messageInput->setPlaceholderText("Type a message...");
    m_messageInput->setStyleSheet("padding: 8px;");
    inputLayout->addWidget(m_messageInput);
    
    m_sendButton = new QPushButton("Send");
    m_sendButton->setStyleSheet("background-color: #3b82f6; color: white; padding: 8px; min-width: 80px;");
    inputLayout->addWidget(m_sendButton);
    
    layout->addLayout(inputLayout);
    
    // Connect signals
    connect(m_sendButton, &QPushButton::clicked, this, &ChatViewWidget::onSendClicked);
    connect(m_messageInput, &QLineEdit::returnPressed, this, &ChatViewWidget::onSendClicked);
}

void ChatViewWidget::setCurrentRoom(const QString &roomId)
{
    m_currentRoomId = roomId;
    refreshMessages();
}

void ChatViewWidget::refreshMessages()
{
    if (m_currentRoomId.isEmpty()) {
        m_messageView->setHtml("<p style='color: gray; text-align: center; margin-top: 50px;'>Select a room to start chatting</p>");
        return;
    }
    
    auto *app = Application::instance();
    
    // Demo mode: show mock messages
    if (app->isDemoMode()) {
        renderDemoMessages();
        return;
    }
    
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
        m_messageView->setHtml("<p style='color: red;'>Room not found</p>");
        return;
    }
    
    // Build HTML for message timeline
    QString html;
    html += QString("<style>"
                    "body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif; }"
                    ".message { margin: 10px 0; padding: 8px; background-color: #f3f4f6; border-radius: 8px; }"
                    ".message-header { font-weight: bold; color: #1f2937; margin-bottom: 4px; }"
                    ".message-time { color: #6b7280; font-size: 0.85em; margin-left: 8px; }"
                    ".message-body { color: #374151; word-wrap: break-word; }"
                    ".room-header { background-color: #e5e7eb; padding: 12px; border-radius: 8px; margin-bottom: 15px; }"
                    ".room-name { font-size: 1.2em; font-weight: bold; color: #111827; }"
                    ".room-topic { color: #6b7280; font-size: 0.9em; margin-top: 4px; }"
                    "</style>");
    
    // Room header
    html += "<div class='room-header'>";
    html += QString("<div class='room-name'>%1</div>").arg(currentRoom->displayName().toHtmlEscaped());
    if (!currentRoom->topic().isEmpty()) {
        html += QString("<div class='room-topic'>%1</div>").arg(currentRoom->topic().toHtmlEscaped());
    }
    html += "</div>";
    
    // Iterate through message events in the timeline
    const auto &messageEvents = currentRoom->messageEvents();
    
    if (messageEvents.empty()) {
        html += "<p style='color: #9ca3af; text-align: center; font-style: italic; margin-top: 30px;'>"
                "No messages yet. Start the conversation!</p>";
    } else {
        // Show last 100 messages (reverse chronological, so we need to reverse it)
        int startIdx = (messageEvents.size() > 100) ? (messageEvents.size() - 100) : 0;
        
        for (int i = startIdx; i < static_cast<int>(messageEvents.size()); ++i) {
            const auto &timelineItem = messageEvents[i];
            const auto *event = timelineItem.event();
            
            // Only process actual room message events
            if (event && !event->isStateEvent() && event->is<Quotient::RoomMessageEvent>()) {
                const auto *msgEvent = Quotient::eventCast<const Quotient::RoomMessageEvent>(event);
                if (!msgEvent) continue;
                
                // Get sender display name
                auto member = currentRoom->member(event->senderId());
                QString senderName = member.displayName();
                if (senderName.isEmpty()) {
                    senderName = event->senderId();
                }
                
                QDateTime timestamp = event->originTimestamp();
                QString timeStr = timestamp.toLocalTime().toString("hh:mm AP");
                
                html += "<div class='message'>";
                html += QString("<div class='message-header'>%1<span class='message-time'>%2</span></div>")
                        .arg(senderName.toHtmlEscaped())
                        .arg(timeStr);
                
                // Get message body based on type
                QString messageBody;
                auto msgType = msgEvent->msgtype();
                
                if (msgType == Quotient::RoomMessageEvent::MsgType::Text || 
                    msgType == Quotient::RoomMessageEvent::MsgType::Notice ||
                    msgType == Quotient::RoomMessageEvent::MsgType::Emote) {
                    messageBody = msgEvent->plainBody();
                } else if (msgType == Quotient::RoomMessageEvent::MsgType::File ||
                           msgType == Quotient::RoomMessageEvent::MsgType::Image ||
                           msgType == Quotient::RoomMessageEvent::MsgType::Video ||
                           msgType == Quotient::RoomMessageEvent::MsgType::Audio) {
                    messageBody = QString("[%1: %2]")
                        .arg(msgType == Quotient::RoomMessageEvent::MsgType::Image ? "Image" :
                             msgType == Quotient::RoomMessageEvent::MsgType::Video ? "Video" :
                             msgType == Quotient::RoomMessageEvent::MsgType::Audio ? "Audio" : "File")
                        .arg(msgEvent->plainBody());
                } else {
                    messageBody = "[Unsupported message type]";
                }
                
                html += QString("<div class='message-body'>%1</div>").arg(messageBody.toHtmlEscaped());
                html += "</div>";
            }
        }
    }
    
    m_messageView->setHtml(html);
    
    // Scroll to bottom to show latest messages
    auto *scrollBar = m_messageView->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}

void ChatViewWidget::renderDemoMessages()
{
    auto *app = Application::instance();
    auto *demoData = app->demoData();
    const auto *room = demoData->findRoom(m_currentRoomId);
    
    if (!room) {
        m_messageView->setHtml("<p style='color: red;'>Room not found</p>");
        return;
    }
    
    // Build HTML for demo messages
    QString html;
    html += QString("<style>"
                    "body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', sans-serif; }"
                    ".message { margin: 10px 0; padding: 8px; background-color: #f3f4f6; border-radius: 8px; }"
                    ".message-header { font-weight: bold; color: #1f2937; margin-bottom: 4px; }"
                    ".message-time { color: #6b7280; font-size: 0.85em; margin-left: 8px; }"
                    ".message-body { color: #374151; word-wrap: break-word; }"
                    ".room-header { background-color: #e5e7eb; padding: 12px; border-radius: 8px; margin-bottom: 15px; }"
                    ".room-name { font-size: 1.2em; font-weight: bold; color: #111827; }"
                    ".room-topic { color: #6b7280; font-size: 0.9em; margin-top: 4px; }"
                    ".demo-banner { background-color: #fef3c7; color: #92400e; padding: 10px; border-radius: 8px; margin-bottom: 15px; text-align: center; font-weight: bold; }"
                    "</style>");
    
    // Demo mode banner
    html += "<div class='demo-banner'>📍 DEMO MODE - Messages are not real</div>";
    
    // Room header
    html += "<div class='room-header'>";
    html += QString("<div class='room-name'>%1</div>").arg(room->name.toHtmlEscaped());
    if (!room->topic.isEmpty()) {
        html += QString("<div class='room-topic'>%1</div>").arg(room->topic.toHtmlEscaped());
    }
    html += "</div>";
    
    // Messages
    if (room->messages.isEmpty()) {
        html += "<p style='color: #9ca3af; text-align: center; font-style: italic; margin-top: 30px;'>"
                "No messages yet.</p>";
    } else {
        for (const auto &msg : room->messages) {
            QString timeStr = msg.timestamp.toLocalTime().toString("hh:mm AP");
            
            html += "<div class='message'>";
            html += QString("<div class='message-header'>%1<span class='message-time'>%2</span></div>")
                    .arg(msg.displayName.toHtmlEscaped())
                    .arg(timeStr);
            html += QString("<div class='message-body'>%1</div>").arg(msg.content.toHtmlEscaped());
            html += "</div>";
        }
    }
    
    m_messageView->setHtml(html);
    
    // Scroll to bottom
    auto *scrollBar = m_messageView->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}

void ChatViewWidget::onSendClicked()
{
    QString message = m_messageInput->text().trimmed();
    
    if (message.isEmpty() || m_currentRoomId.isEmpty()) {
        return;
    }
    
    auto *app = Application::instance();
    
    // In demo mode, just show a message box
    if (app->isDemoMode()) {
        QMessageBox::information(this, "Demo Mode", 
            "Messages cannot be sent in demo mode.\n\n"
            "Please log in with a real Matrix account to send messages.");
        m_messageInput->clear();
        return;
    }
    
    auto *client = app->matrixClient();
    client->sendTextMessage(m_currentRoomId, message);
    
    m_messageInput->clear();
}

} // namespace HotlineConnect
