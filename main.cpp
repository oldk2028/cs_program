#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include<QQmlContext>
#include"Data.h"
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQuickStyle::setStyle("Material");
    app.setOrganizationName("teamName");
    app.setApplicationName("gameName");
    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.loadFromModule("test", "Main");
    engine.rootContext()->setContextProperty("gameData", gameData::instance());
    return QCoreApplication::exec();
}
