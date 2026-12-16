#include "GameInputFilter.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>
#include <QWindow>
#include <QQuickWindow>
#include "GameBridge.h"
#include <QtQml/QQmlExtensionPlugin>

Q_IMPORT_QML_PLUGIN(MystHeaven_GameMathPlugin)

using namespace std;

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    QDir::setCurrent(QCoreApplication::applicationDirPath());
    GameBridge game;
    QObject::connect(&app, &QGuiApplication::applicationStateChanged, &game,
                     [&game](Qt::ApplicationState state)
                     { game.SetApplicationActive(state == Qt::ApplicationActive); });
    QObject::connect(&app, &QCoreApplication::aboutToQuit, &game, &GameBridge::Shutdown);
    GameInputFilter input(game);
    app.installEventFilter(&input);
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("game", &game);
    engine.loadFromModule("MystHeaven", "Main");
    if (engine.rootObjects().isEmpty())
        return 1;
    if (auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst()))
        QObject::connect(
            window, &QQuickWindow::frameSwapped, &game, [&game] { game.CountFrame(); },
            Qt::DirectConnection);
    const int code = app.exec();
    app.removeEventFilter(&input);
    game.Shutdown();
    return code;
}
