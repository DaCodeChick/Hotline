#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>

namespace HotlineConnect {

/**
 * Login dialog for Matrix authentication
 */
class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog() override = default;

private slots:
    void onLoginClicked();
    void onDemoModeClicked();
    void onLoginSuccess();
    void onLoginFailed(const QString &error);

private:
    void setupUi();

    // UI Components
    QLineEdit *m_homeserverEdit = nullptr;
    QLineEdit *m_usernameEdit = nullptr;
    QLineEdit *m_passwordEdit = nullptr;
    QCheckBox *m_savePasswordCheck = nullptr;
    QPushButton *m_loginButton = nullptr;
    QPushButton *m_demoButton = nullptr;
};

} // namespace HotlineConnect
