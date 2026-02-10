#include "core/application.h"
#include "core/matrix_client.h"
#include "core/settings.h"
#include "core/demo_data.h"

namespace HotlineConnect {

Application* Application::s_instance = nullptr;

Application::Application(QObject *parent)
    : QObject(parent)
    , m_matrixClient(std::make_unique<MatrixClient>(this))
    , m_settings(std::make_unique<Settings>(this))
    , m_demoData(std::make_unique<DemoData>(this))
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
