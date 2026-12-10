#pragma once
#include <QObject>
#include <QVariantMap>
#include <QVariantList>
#include <QElapsedTimer>
#include <QTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QUrl>
#include "Battle.h"
#include "GameSettings.h"
#include "GameCamera.h"
#include "Story.h"
class GameBridge : public QObject {
 Q_OBJECT
 Q_PROPERTY(QVariantMap state READ State NOTIFY changed)
 Q_PROPERTY(QUrl assets READ Assets CONSTANT)
public:
 explicit GameBridge(QObject* parent=nullptr);
 ~GameBridge() override;
 QVariantMap State() const;
 QUrl Assets() const;
 Q_INVOKABLE void NewGame();
 Q_INVOKABLE void Continue();
 Q_INVOKABLE void Menu(int page);
 Q_INVOKABLE void Cycle(int row,int direction);
 Q_INVOKABLE void Key(int key,bool down,bool repeat=false);
 Q_INVOKABLE void Attack();
 Q_INVOKABLE void Scroll(int direction);
 Q_INVOKABLE void Save();
 Q_INVOKABLE void Dismiss();
 Q_INVOKABLE void ClearKeys();
signals: void changed();
private:
 Battle battle; GameSettings settings; PlayerMovement movement{100,500,40,60}; GameCamera camera{6000,1000}; QTimer timer; QElapsedTimer clock; QMediaPlayer music, effect; QAudioOutput output, effectOutput; QString track,notice; int page=0,scene=0,selection=0; bool session=false,inventory=false,left=false,right=false,jump=false,facing=true,ending=false; int travelTarget=0; double travelTime=0; bool travelSwitched=false; float cameraY=0; double accumulator=0,hitStop=0; void Tick(); void Reset(float x=100); void Music(); void Play(const char* name);
};
