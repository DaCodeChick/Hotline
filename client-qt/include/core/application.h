#pragma once

#include <QObject>
#include <QString>
#include <QSettings>
#include <memory>

namespace HotlineConnect {

class MatrixClient;
class Settings;

/**
 * Main application class for Hotline Connect
 * Manages global state and services
 */
class Application : public QObject
{
    Q_OBJECT

public:
    explicit Application(QObject *parent = nullptr);
    ~Application() override;

    // Get singleton instance
    static Application* instance();

    // Matrix client access
    MatrixClient* matrixClient() const { return m_matrixClient.get(); }
    
    // Settings access
    Settings* settings() const { return m_settings.get(); }

signals:
    void loginStateChanged(bool loggedIn);
    void errorOccurred(const QString &error);

private:
    static Application* s_instance;
    
    std::unique_ptr<MatrixClient> m_matrixClient;
    std::unique_ptr<Settings> m_settings;
};

} // namespace HotlineConnect
