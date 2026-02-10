#pragma once

#include <QWidget>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QString>

namespace HotlineConnect {

/**
 * Chat message view and input widget
 */
class ChatViewWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChatViewWidget(QWidget *parent = nullptr);
    ~ChatViewWidget() override = default;

    void setCurrentRoom(const QString &roomId);
    void refreshMessages();

signals:
    void sendMessageRequested(const QString &roomId, const QString &message);

private slots:
    void onSendClicked();

private:
    void setupUi();
    void renderDemoMessages();

    QString m_currentRoomId;
    QTextEdit *m_messageView = nullptr;
    QLineEdit *m_messageInput = nullptr;
    QPushButton *m_sendButton = nullptr;
};

} // namespace HotlineConnect
