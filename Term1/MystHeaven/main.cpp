#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>
#include <QKeyEvent>
#include <QWindow>
#include "GameBridge.h"

// Normalize physical Latin letter keys on Windows without depending on layout.
class GameInputFilter final : public QObject {
    GameBridge& game;
public:
    explicit GameInputFilter(GameBridge& bridge): game(bridge) {}
    bool eventFilter(QObject* watched, QEvent* event) override {
        if (!qobject_cast<QWindow*>(watched)) return false;
        if (event->type()!=QEvent::KeyPress && event->type()!=QEvent::KeyRelease) return false;
        auto* k=static_cast<QKeyEvent*>(event);
        int key=k->key();
#ifdef Q_OS_WIN
        const auto vk=k->nativeVirtualKey();
        if(vk>=0x41 && vk<=0x5A) key=int(vk);
#endif
        const auto state=game.State();
        if(state.value("page").toInt()>=0 || state.value("scene").toInt()!=0 || state.value("traveling").toBool() || state.value("inventory").toBool()) return false;
        switch(key) {
        case Qt::Key_A: case Qt::Key_D: case Qt::Key_J: case Qt::Key_Q:
        case Qt::Key_E: case Qt::Key_F: case Qt::Key_H: case Qt::Key_I:
        case Qt::Key_R: case Qt::Key_T: case Qt::Key_Y: case Qt::Key_U: case Qt::Key_G:
        case Qt::Key_Space: case Qt::Key_Shift:
            game.Key(key,event->type()==QEvent::KeyPress,k->isAutoRepeat());
            return true;
        default: return false; // QML keeps Escape, F11 and menu navigation.
        }
    }
};
int main(int argc,char** argv) {
    QGuiApplication app(argc,argv);
    QDir::setCurrent(QCoreApplication::applicationDirPath());
    GameBridge game;
    GameInputFilter input(game);
    app.installEventFilter(&input);
    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("game",&game);
    engine.loadFromModule("MystHeaven","Main");
    if(engine.rootObjects().isEmpty())return 1;
    return app.exec();
}
