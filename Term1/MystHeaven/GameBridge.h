#ifndef MYSTHEAVEN_GAMEBRIDGE_H_INCLUDED
#define MYSTHEAVEN_GAMEBRIDGE_H_INCLUDED
#include <QObject>
#include <atomic>
#include <QVariantMap>
#include <QQmlPropertyMap>
#include <QHash>
#include <QVariantList>
#include <QElapsedTimer>
#include <QTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QUrl>
#include "Battle.h"
#include "CatalogEditor.h"
#include "GameSettings.h"
#include "GameCamera.h"
#include "Story.h"
#include "AudioDirector.h"

using namespace std;

class NativeAudio;
class GameBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QObject *catalog READ Catalog CONSTANT)
    Q_PROPERTY(QString currentLanguage READ CurrentLanguage NOTIFY currentLanguageChanged)
    Q_PROPERTY(QQmlPropertyMap *state READ State CONSTANT)
    Q_PROPERTY(QUrl assets READ Assets CONSTANT)
    Q_PROPERTY(int initialQuality READ InitialQuality CONSTANT)
    Q_PROPERTY(bool initialFastWorld READ InitialFastWorld CONSTANT)
  public:
    QObject *Catalog()
    {
        return &catalogEditor;
    }
    explicit GameBridge(QObject *parent = nullptr);
    ~GameBridge() override;
    void SetApplicationActive(bool active);
    void Shutdown();
    void CountFrame();
    Q_INVOKABLE void ReportPerformance(int fps, double averageMs, double maxMs);
    QQmlPropertyMap *State()
    {
        return &stateView;
    }

    bool HandlesGameplayKeys() const
    {
        return page < 0 && !scene && !travelTarget && !inventory;
    }
    QUrl Assets() const;
    int InitialQuality() const;
    bool InitialFastWorld() const;
    QString CurrentLanguage() const
    {
        return currentLanguage;
    }
    Q_INVOKABLE void SetLanguage(const QString &code);
    Q_INVOKABLE void NewGame();
    Q_INVOKABLE void Continue();
    Q_INVOKABLE void Menu(int page);
    Q_INVOKABLE void Cycle(int row, int direction);
    Q_INVOKABLE void Key(int key, bool down, bool repeat = false);
    Q_INVOKABLE void Attack();
    Q_INVOKABLE void Scroll(int direction);
    Q_INVOKABLE void SelectItem(int index);
    Q_INVOKABLE void Save();
    Q_INVOKABLE void Upgrade(int branch);
    Q_INVOKABLE void ResetSkills();
    Q_INVOKABLE void Dismiss();
    Q_INVOKABLE void SceneCue(int sceneId, int beat);
    Q_INVOKABLE void ClearKeys();
    Q_INVOKABLE void BreakCue();
  signals:
    void changed();
    void currentLanguageChanged();
    void performanceSample(int fps, double averageMs, double maxMs);

  private:
    static QString SelectSound(const QString &root, const QString &name);
    static int CueFallback(int cue);
    static int UpdateMap(QQmlPropertyMap &view, const QVariantMap &values, const QStringList &keys);
    static void PrepareMap(QQmlPropertyMap &view, const QStringList &keys);
    static float FollowVertical(float current, float feet, bool grounded, float dt);
    static bool AtResident(int region, const PlayerMovement &movement);
    static int ResidentX(int region);
    QString currentLanguage = "en";
    float jumpBuffer = 0, dodgeBuffer = 0;
    int lastDirection = 0;
    bool TryDodge();
    QQmlPropertyMap stateView;
    QHash<int, QQmlPropertyMap *> enemyViews;
    QVariantMap snapshot;
    bool publishing = false, pendingPublish = false;
    int publishSamples = 0, changedFields = 0, actorFields = 0;
    double publishTotal = 0, publishPeak = 0;
    QVariantMap BuildState() const;
    void InitPresentation();
    void PublishState();
    CatalogEditor catalogEditor;
    Battle battle;
    GameSettings settings;
    PlayerMovement movement{100, 500, 40, 60};
    GameCamera camera{6000, 1000};
    QTimer timer;
    QElapsedTimer clock;
    QAudioOutput *output = nullptr;
    QMediaPlayer *music = nullptr;
    enum
    {
        SoundCount = AudioDirector::Count
    };
    AudioDirector audioDirector;
    QSoundEffect *combatLayers[AudioDirector::LayerCount]{};
    int playingLayer = -1;
    float layerVolume = -1;
    void UpdateCombatMusic(double elapsed);
    void PlayCue(int cue);
    int FootSurface() const;
    int CombatThreat() const;
    void PlaySwing();
    QSoundEffect *sounds[SoundCount]{};
    QSoundEffect *ambience[4]{};
    int ambientRegion = -1, lastEffectsVolume = -1;
    NativeAudio *nativeAudio = nullptr;
    bool safeAudio = false, audioReady = false, shuttingDown = false, applicationActive = true;
    bool profileEnabled = false;
    std::atomic<unsigned> presentedFrames{0};
    std::atomic<qint64> lastFrameNs{0}, peakFrameNs{0};
    QElapsedTimer frameClock;
    void SampleFrames();
    void StartAudio();
    bool WriteBackup();
    bool StoreProgress();
    int lastCueScene = 0, lastCueBeat = -1;
    float musicGain = 0.0f, nativeMusicGain = -1.0f;
    double audioElapsed = 0, presentationElapsed = 0;
    double tickPeakMs = 0, tickTotalMs = 0;
    int tickSamples = 0;
    mutable int geometryLevel = 0;
    mutable QVariantList cachedGaps, cachedPlatforms, cachedFloorSpans;
    void RefreshGeometry(int level) const;
    QString pendingTrack;
    float stepDistance = 0;
    bool isMoving = false;
    float hurtAnim = 0, landAnim = 0, healAnim = 0, restAnim = 0, turnAnim = 0;
    float shakeTime = 0, shakeDuration = 0, shakePower = 0;
    void Shake(float power, float duration);
    void AdvancePresentation(float dt);
    void InitAudio();
    void UpdateAudio();
    QString track, notice;
    int page = 0, scene = 0, selection = 0;
    bool session = false, inventory = false, left = false, right = false, jump = false,
         facing = true, ending = false;
    int travelTarget = 0;
    double travelTime = 0;
    bool travelSwitched = false;
    float cameraY = 0;
    double accumulator = 0, hitStop = 0;
    int residentLine = 0;
    double residentElapsed = 0;
    void Tick();
    void Reset(float x = 100);
    void Music(double elapsed = 0.008);
    void Play(const char *name);
};

#endif
