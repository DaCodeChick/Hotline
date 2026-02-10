#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QRadioButton>

namespace HotlineConnect {

/**
 * Dialog for creating a new Matrix room
 */
class CreateRoomDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CreateRoomDialog(QWidget *parent = nullptr);
    ~CreateRoomDialog() override = default;

    QString roomName() const;
    QString roomTopic() const;
    bool isPublic() const;

private:
    void setupUi();

    QLineEdit *m_roomNameEdit = nullptr;
    QTextEdit *m_roomTopicEdit = nullptr;
    QRadioButton *m_publicRadio = nullptr;
    QRadioButton *m_privateRadio = nullptr;
};

} // namespace HotlineConnect
