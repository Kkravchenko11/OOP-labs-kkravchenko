#ifndef MH_GAMEINPUTFILTER_H
#define MH_GAMEINPUTFILTER_H
#include <QObject>
class GameBridge;
class GameInputFilter final : public QObject
{
    GameBridge &game;

  public:
    explicit GameInputFilter(GameBridge &bridge);
    bool eventFilter(QObject *watched, QEvent *event) override;
};
#endif
