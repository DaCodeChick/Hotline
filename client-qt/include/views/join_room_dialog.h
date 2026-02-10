#pragma once

#include <QDialog>
#include <QLineEdit>

namespace HotlineConnect {

/**
 * Dialog for joining an existing Matrix room
 */
class JoinRoomDialog : public QDialog
{
    Q_OBJECT

public:
    explicit JoinRoomDialog(QWidget *parent = nullptr);
    ~JoinRoomDialog() override = default;

    QString roomId() const;

private:
    void setupUi();

    QLineEdit *m_roomIdEdit = nullptr;
};

} // namespace HotlineConnect
