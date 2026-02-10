#include "views/join_room_dialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QDialogButtonBox>

namespace HotlineConnect {

JoinRoomDialog::JoinRoomDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Join Room");
    setMinimumWidth(400);
    setupUi();
}

void JoinRoomDialog::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    
    auto *infoLabel = new QLabel("Enter the room ID or alias you want to join:");
    layout->addWidget(infoLabel);
    
    m_roomIdEdit = new QLineEdit();
    m_roomIdEdit->setPlaceholderText("#room:matrix.org or !roomid:matrix.org");
    layout->addWidget(m_roomIdEdit);
    
    auto *exampleLabel = new QLabel("<small><i>Examples: #general:matrix.org or !abcdef:server.com</i></small>");
    exampleLabel->setWordWrap(true);
    layout->addWidget(exampleLabel);
    
    layout->addStretch();
    
    // Dialog buttons
    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttonBox);
}

QString JoinRoomDialog::roomId() const
{
    return m_roomIdEdit->text().trimmed();
}

} // namespace HotlineConnect
