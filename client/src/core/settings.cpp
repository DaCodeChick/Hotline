#include "core/settings.h"

namespace HotlineConnect {

Settings::Settings(QObject *parent)
    : QObject(parent)
    , m_settings("Hotline", "HotlineConnect")
{
}

void Settings::saveWindowGeometry(const QByteArray &geometry)
{
    m_settings.setValue("window/geometry", geometry);
}

QByteArray Settings::windowGeometry() const
{
    return m_settings.value("window/geometry").toByteArray();
}

void Settings::saveLastHomeserver(const QString &homeserver)
{
    m_settings.setValue("login/homeserver", homeserver);
}

QString Settings::lastHomeserver() const
{
    return m_settings.value("login/homeserver", "https://matrix.org").toString();
}

void Settings::saveLastUsername(const QString &username)
{
    m_settings.setValue("login/username", username);
}

QString Settings::lastUsername() const
{
    return m_settings.value("login/username").toString();
}

void Settings::setSavePassword(bool save)
{
    m_settings.setValue("login/save_password", save);
}

bool Settings::savePassword() const
{
    return m_settings.value("login/save_password", false).toBool();
}

void Settings::setDarkMode(bool dark)
{
    m_settings.setValue("ui/dark_mode", dark);
}

bool Settings::darkMode() const
{
    return m_settings.value("ui/dark_mode", true).toBool();
}

} // namespace HotlineConnect
