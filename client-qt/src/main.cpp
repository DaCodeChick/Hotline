#include <QApplication>
#include <QStyleFactory>
#include "core/application.h"
#include "views/main_window.h"
#include "views/login_dialog.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application metadata
    QApplication::setApplicationName("Hotline Connect");
    QApplication::setApplicationVersion("2.0.0");
    QApplication::setOrganizationName("Hotline");
    QApplication::setOrganizationDomain("hotline.local");
    
    // Use Fusion style for consistent look across platforms
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    
    // Create custom application instance
    HotlineConnect::Application hotlineApp;
    
    // Show login dialog first
    HotlineConnect::LoginDialog loginDialog;
    if (loginDialog.exec() == QDialog::Accepted) {
        // User logged in, show main window
        HotlineConnect::MainWindow mainWindow;
        mainWindow.show();
        return app.exec();
    }
    
    // User cancelled login
    return 0;
}
