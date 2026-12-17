#include "GameInputFilter.h"
#include "GameBridge.h"
#include <QWindow>
#include <QKeyEvent>

using namespace std;

GameInputFilter::GameInputFilter(GameBridge &bridge) : game(bridge)
{
}
bool GameInputFilter::eventFilter(QObject *watched, QEvent *event)
{
    if (!qobject_cast<QWindow *>(watched))
        return false;
    if (event->type() != QEvent::KeyPress && event->type() != QEvent::KeyRelease)
        return false;
    auto *k = static_cast<QKeyEvent *>(event);
    int key = k->key();
#ifdef Q_OS_WIN
    const auto vk = k->nativeVirtualKey();
    if (vk >= 0x41 && vk <= 0x5A)
        key = int(vk);
#endif
    if (!game.HandlesGameplayKeys())
        return false;
    switch (key)
    {
    case Qt::Key_A:
    case Qt::Key_D:
    case Qt::Key_J:
    case Qt::Key_Q:
    case Qt::Key_E:
    case Qt::Key_F:
    case Qt::Key_H:
    case Qt::Key_I:
    case Qt::Key_L:
    case Qt::Key_R:
    case Qt::Key_T:
    case Qt::Key_Y:
    case Qt::Key_U:
    case Qt::Key_G:
    case Qt::Key_Space:
    case Qt::Key_Shift:
        game.Key(key, event->type() == QEvent::KeyPress, k->isAutoRepeat());
        return true;
    default:
        return false;
    }
}
