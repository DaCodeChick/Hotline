#include "core/application.h"
#include "core/matrix_client.h"
#include "core/settings.h"

namespace HotlineConnect {

Application* Application::s_instance = nullptr;

Application::Application(QObject *parent)
    : QObject(parent)
    , m_matrixClient(std::make_unique<MatrixClient>(this))
    , m_settings(std::make_unique<Settings>(this))
{
    s_instance = this;
}

Application::~Application()
{
    s_instance = nullptr;
}

Application* Application::instance()
{
    return s_instance;
}

} // namespace HotlineConnect
