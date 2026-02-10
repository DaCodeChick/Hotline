#include "views/create_room_dialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDialogButtonBox>
#include <QGroupBox>

namespace HotlineConnect {

CreateRoomDialog::CreateRoomDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Create Room");
    setMinimumWidth(400);
    setupUi();
}

void CreateRoomDialog::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    
    // Room name
    auto *nameLabel = new QLabel("Room Name:");
    layout->addWidget(nameLabel);
    
    m_roomNameEdit = new QLineEdit();
    m_roomNameEdit->setPlaceholderText("Enter room name...");
    layout->addWidget(m_roomNameEdit);
    
    // Room topic
    auto *topicLabel = new QLabel("Room Topic (optional):");
    layout->addWidget(topicLabel);
    
    m_roomTopicEdit = new QTextEdit();
    m_roomTopicEdit->setPlaceholderText("Describe what this room is about...");
    m_roomTopicEdit->setMaximumHeight(80);
    layout->addWidget(m_roomTopicEdit);
    
    // Visibility
    auto *visibilityGroup = new QGroupBox("Visibility");
    auto *visibilityLayout = new QVBoxLayout();
    
    m_publicRadio = new QRadioButton("Public - Anyone can find and join");
    m_privateRadio = new QRadioButton("Private - Invite only");
    m_privateRadio->setChecked(true);
    
    visibilityLayout->addWidget(m_privateRadio);
    visibilityLayout->addWidget(m_publicRadio);
    visibilityGroup->setLayout(visibilityLayout);
    layout->addWidget(visibilityGroup);
    
    layout->addStretch();
    
    // Dialog buttons
    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttonBox);
}

QString CreateRoomDialog::roomName() const
{
    return m_roomNameEdit->text().trimmed();
}

QString CreateRoomDialog::roomTopic() const
{
    return m_roomTopicEdit->toPlainText().trimmed();
}

bool CreateRoomDialog::isPublic() const
{
    return m_publicRadio->isChecked();
}

} // namespace HotlineConnect
