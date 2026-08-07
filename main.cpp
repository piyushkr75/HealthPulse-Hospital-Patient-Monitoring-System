#include "AppController.h"
#include "mainwindow.h"
#include "ThemeManager.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName(QStringLiteral("MediWatch"));
    app.setApplicationVersion(QStringLiteral("1.0.0"));
    app.setOrganizationName(QStringLiteral("MediWatch Systems"));

    ThemeManager::applyTheme(&app, QStringLiteral("light"));

    AppController controller;
    controller.initialize();

    MainWindow window(&controller);
    window.show();

    const int exitCode = app.exec();
    controller.shutdown();
    return exitCode;
}
