#pragma once

#include <QObject>
#include <QSettings>
#include <QString>

namespace HotlineConnect {

/**
 * Application settings manager
 */
class Settings : public QObject
{
    Q_OBJECT

public:
    explicit Settings(QObject *parent = nullptr);
    ~Settings() override = default;

    // Window geometry
    void saveWindowGeometry(const QByteArray &geometry);
    QByteArray windowGeometry() const;

    // Last login info
    void saveLastHomeserver(const QString &homeserver);
    QString lastHomeserver() const;

    void saveLastUsername(const QString &username);
    QString lastUsername() const;

    // Preferences
    void setSavePassword(bool save);
    bool savePassword() const;

    void setDarkMode(bool dark);
    bool darkMode() const;

private:
    QSettings m_settings;
};

} // namespace HotlineConnect
