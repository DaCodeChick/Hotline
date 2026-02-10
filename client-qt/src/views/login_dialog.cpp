#include "views/login_dialog.h"
#include "core/application.h"
#include "core/matrix_client.h"
#include "core/settings.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QLineEdit>
#include <QCheckBox>

namespace HotlineConnect {

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Hotline Connect - Login");
    resize(400, 300);
    
    setupUi();
    
    // Load saved settings
    auto *settings = Application::instance()->settings();
    m_homeserverEdit->setText(settings->lastHomeserver());
    m_usernameEdit->setText(settings->lastUsername());
    m_savePasswordCheck->setChecked(settings->savePassword());
    
    // Connect signals
    connect(m_loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(m_demoButton, &QPushButton::clicked, this, &LoginDialog::onDemoModeClicked);
    
    auto *client = Application::instance()->matrixClient();
    connect(client, &MatrixClient::connected, this, &LoginDialog::onLoginSuccess);
    connect(client, &MatrixClient::loginError, this, &LoginDialog::onLoginFailed);
}

void LoginDialog::setupUi()
{
    auto *layout = new QVBoxLayout(this);
    
    // Title
    auto *titleLabel = new QLabel("<h2>Welcome to Hotline Connect 2.0</h2>");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);
    
    // Explanation
    auto *explainLabel = new QLabel(
        "<p>Hotline Connect uses the <b>Matrix</b> protocol for secure, "
        "decentralized messaging with end-to-end encryption.</p>"
    );
    explainLabel->setWordWrap(true);
    layout->addWidget(explainLabel);
    
    layout->addSpacing(20);
    
    // Form
    auto *formLayout = new QFormLayout();
    
    m_homeserverEdit = new QLineEdit();
    m_homeserverEdit->setPlaceholderText("https://matrix.org");
    formLayout->addRow("Homeserver:", m_homeserverEdit);
    
    m_usernameEdit = new QLineEdit();
    m_usernameEdit->setPlaceholderText("username");
    formLayout->addRow("Username:", m_usernameEdit);
    
    m_passwordEdit = new QLineEdit();
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("password");
    formLayout->addRow("Password:", m_passwordEdit);
    
    m_savePasswordCheck = new QCheckBox("Remember me");
    formLayout->addRow("", m_savePasswordCheck);
    
    layout->addLayout(formLayout);
    layout->addStretch();
    
    // Buttons
    auto *buttonLayout = new QHBoxLayout();
    
    m_demoButton = new QPushButton("Try Demo Mode");
    m_demoButton->setStyleSheet("background-color: #9333ea; color: white; padding: 8px;");
    buttonLayout->addWidget(m_demoButton);
    
    buttonLayout->addStretch();
    
    m_loginButton = new QPushButton("Login");
    m_loginButton->setStyleSheet("background-color: #3b82f6; color: white; padding: 8px;");
    m_loginButton->setDefault(true);
    buttonLayout->addWidget(m_loginButton);
    
    layout->addLayout(buttonLayout);
}

void LoginDialog::onLoginClicked()
{
    QString homeserver = m_homeserverEdit->text().trimmed();
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();
    
    if (homeserver.isEmpty() || username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please fill in all fields");
        return;
    }
    
    m_loginButton->setEnabled(false);
    m_loginButton->setText("Logging in...");
    
    // Save settings
    auto *settings = Application::instance()->settings();
    settings->saveLastHomeserver(homeserver);
    settings->saveLastUsername(username);
    settings->setSavePassword(m_savePasswordCheck->isChecked());
    
    // Attempt login
    auto *client = Application::instance()->matrixClient();
    client->login(homeserver, username, password);
}

void LoginDialog::onDemoModeClicked()
{
    QMessageBox::information(
        this,
        "Demo Mode",
        "Demo mode is not yet implemented in the Qt client.\n\n"
        "Please log in with a real Matrix account."
    );
}

void LoginDialog::onLoginSuccess()
{
    accept();
}

void LoginDialog::onLoginFailed(const QString &error)
{
    m_loginButton->setEnabled(true);
    m_loginButton->setText("Login");
    
    QMessageBox::critical(
        this,
        "Login Failed",
        QString("Failed to log in:\n\n%1").arg(error)
    );
}

} // namespace HotlineConnect
