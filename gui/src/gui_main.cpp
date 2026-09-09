#include <QApplication>
#include "MainWindow.h"
#include "ConfigManager.h"
#include "Logger.h"

int main(int argc, char** argv) {
    ConfigManager::instance().loadFromFile("config.json");
    Logger::instance().setMinLevel(LogLevel::INFO);

    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
