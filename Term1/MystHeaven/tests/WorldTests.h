#ifndef MYSTHEAVEN_WORLDTESTS_H
#define MYSTHEAVEN_WORLDTESTS_H

#include "../Bounds.h"
#include <QJSEngine>

using namespace std;

class WorldTests : public QObject
{
    Q_OBJECT

  public:
    Q_INVOKABLE void BreakCue() { ++cues; }

  private slots:
    void initTestCase();
    void init();
    void localization();
    void groundPlacement();
    void sceneryAttacks();
    void geometryUpdates();
    void parallax();
    void atmosphere();
    void backgroundTiles();
    void fallingParticles();

  private:
    Bounds bounds;
    QJSEngine engine;
    QJSValue globals = engine.globalObject();
    QJSValue state;
    QString qml;
    int cues = 0;

    QJSValue call(const QString &name, const QJSValueList &args = {});
    void attack(double position, int sequence, bool right = true, double progress = 0.5);
    bool broken() const;
};

#endif
