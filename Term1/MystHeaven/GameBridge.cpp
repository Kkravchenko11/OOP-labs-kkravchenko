#include "NativeAudio.h"
#include <QDir>
#include <QSettings>
#include <QFile>
#include <QSaveFile>
#include <QDebug>
#include <QCryptographicHash>
#include <QThread>
#include <QByteArray>
#include <QMetaObject>
#include <Qt>
#include <cmath>
#include <cstring>
#include <QStringList>
#include <chrono>

#include <QtEndian>
#include "GameBridge.h"
#include "WorldMap.h"

using namespace std;

namespace
{
const char *const backgrounds[] = {"outskirts", "cathedral", "forest", "citadel"};
const char *const sprites[] = {
    "wanderer",       "soldier",         "hound",         "priest",       "faceless_monk",
    "drowned_knight", "weeping_maiden",  "altar_fanatic", "blood_hunter", "root_eater",
    "scarlet_spider", "forest_apostate", "fallen_king"};
} // namespace

GameBridge::GameBridge(QObject *parent) : QObject(parent), stateView(static_cast<QObject *>(this))
{
    settings.Load("data/settings.txt");
    QSettings locale(QSettings::IniFormat, QSettings::UserScope, "MystHeaven", "MystHeaven");
    currentLanguage = locale.value("language", "en").toString() == "uk" ? "uk" : "en";
    float x = 100;
    session = battle.LoadProgress("data/savegame.txt", x);
    if (!session && QFile::exists("data/savegame.bak"))
    {
        session = battle.LoadProgress("data/savegame.bak", x);
        if (session)
            notice = "Recovered backup save";
    }
    if (session)
    {
        Reset(x);
        ending = battle.IsFinished();
    }
    safeAudio = qEnvironmentVariableIntValue("MYSTHEAVEN_SAFE_AUDIO") != 0;
    profileEnabled = qEnvironmentVariableIntValue("MYSTHEAVEN_PROFILE") != 0;
    timer.setTimerType(Qt::PreciseTimer);
    connect(&timer, &QTimer::timeout, this, &GameBridge::Tick);
    InitPresentation();
    clock.start();
    frameClock.start();
    timer.start(8);
    QTimer::singleShot(0, this, &GameBridge::StartAudio);
}
void GameBridge::StartAudio()
{
    if (shuttingDown || safeAudio || audioReady)
        return;
    Q_ASSERT(QThread::currentThread() == thread());
#ifdef Q_OS_WIN
    if (qEnvironmentVariableIntValue("MYSTHEAVEN_QT_AUDIO") == 0)
    {
        nativeAudio = new NativeAudio;
        if (!nativeAudio->Start())
        {
            delete nativeAudio;
            nativeAudio = nullptr;
            safeAudio = true;
            qWarning() << "MystHeaven: XAudio2 unavailable; audio disabled. Use "
                          "Launch_QtAudio_155.cmd to test the original backend.";
            PublishState();
            return;
        }
        InitAudio();
        audioReady = true;
        UpdateAudio();
        Music();
        qInfo() << "MystHeaven: native Windows XAudio2 audio";
        return;
    }
#endif
    output = new QAudioOutput(this);
    music = new QMediaPlayer(this);
    music->setAudioOutput(output);
    music->setLoops(QMediaPlayer::Infinite);
    InitAudio();
    audioReady = true;
    UpdateAudio();
    Music();
}
void GameBridge::Shutdown()
{
    if (shuttingDown)
        return;
    shuttingDown = true;
    timer.stop();
    ClearKeys();
    if (session && battle.GetPlayer() && battle.GetPlayer()->IsAlive())
        StoreProgress();
    audioReady = false;
#ifdef Q_OS_WIN
    delete nativeAudio;
    nativeAudio = nullptr;
#endif
    for (auto *&a : combatLayers)
    {
        if (a)
        {
            a->stop();
            delete a;
            a = nullptr;
        }
    }
    for (auto *&a : ambience)
    {
        if (a)
        {
            a->stop();
            delete a;
            a = nullptr;
        }
    }
    for (auto *&a : sounds)
    {
        if (a)
        {
            a->stop();
            delete a;
            a = nullptr;
        }
    }
    if (music)
    {
        music->stop();
        music->setAudioOutput(nullptr);
        delete music;
        music = nullptr;
    }
    if (output)
    {
        delete output;
        output = nullptr;
    }
}
GameBridge::~GameBridge()
{
    Shutdown();
}
void GameBridge::SetApplicationActive(bool active)
{
    if (shuttingDown || applicationActive == active)
        return;
    applicationActive = active;
    ClearKeys();
    accumulator = 0;
    presentationElapsed = 0;
    clock.restart();
    timer.setInterval(active ? 8 : 80);
    PublishState();
}
void GameBridge::CountFrame()
{
    const qint64 now = std::chrono::duration_cast<std::chrono::nanoseconds>(
                           std::chrono::steady_clock::now().time_since_epoch())
                           .count();
    const qint64 previous = lastFrameNs.exchange(now, std::memory_order_relaxed);
    if (previous > 0 && now > previous)
    {
        const qint64 elapsed = now - previous;
        auto peak = peakFrameNs.load(std::memory_order_relaxed);
        while (elapsed > peak &&
               !peakFrameNs.compare_exchange_weak(peak, elapsed, std::memory_order_relaxed))
        {
        }
    }
    presentedFrames.fetch_add(1, std::memory_order_relaxed);
}
void GameBridge::SampleFrames()
{
    if (!applicationActive || !session || page >= 0 || scene || inventory || travelTarget)
    {
        presentedFrames.exchange(0, std::memory_order_relaxed);
        peakFrameNs.exchange(0, std::memory_order_relaxed);
        lastFrameNs.store(0, std::memory_order_relaxed);
        frameClock.restart();
        return;
    }
    const double elapsed = frameClock.nsecsElapsed() / 1000000.0;
    if (elapsed < 1000.0)
        return;
    const unsigned count = presentedFrames.exchange(0, std::memory_order_relaxed);
    const double peak = peakFrameNs.exchange(0, std::memory_order_relaxed) / 1000000.0;
    frameClock.restart();
    const int fps = int(std::lround(count * 1000.0 / elapsed));
    const double average = count ? elapsed / count : elapsed;
    ReportPerformance(fps, average, peak);
    emit performanceSample(fps, average, peak);
}
void GameBridge::ReportPerformance(int fps, double averageMs, double maxMs)
{
    if (QThread::currentThread() != thread())
    {
        QMetaObject::invokeMethod(
            this, [this, fps, averageMs, maxMs] { ReportPerformance(fps, averageMs, maxMs); },
            Qt::QueuedConnection);
        return;
    }
    if (!profileEnabled)
        return;
    qInfo().noquote() << "MH159 fps=" << fps << "frame_avg_ms=" << averageMs
                      << "frame_max_ms=" << maxMs
                      << "tick_avg_ms=" << (tickSamples ? tickTotalMs / tickSamples : 0)
                      << "tick_max_ms=" << tickPeakMs
                      << "publish_avg_ms=" << (publishSamples ? publishTotal / publishSamples : 0)
                      << "publish_max_ms=" << publishPeak << "publish_calls=" << publishSamples
                      << "state_changes=" << changedFields << "actor_changes=" << actorFields
                      << "region=" << battle.GetLevelNumber();
    publishSamples = changedFields = actorFields = 0;
    publishTotal = publishPeak = 0;
    tickSamples = 0;
    tickTotalMs = tickPeakMs = 0;
}
int GameBridge::InitialQuality() const
{
    return 0;
}
bool GameBridge::InitialFastWorld() const
{
    return qEnvironmentVariableIntValue("MYSTHEAVEN_FAST_WORLD") != 0;
}
QUrl GameBridge::Assets() const
{
    return QUrl::fromLocalFile(QDir::currentPath() + "/assets/");
}
void GameBridge::SetLanguage(const QString &code)
{
    if ((code != "uk" && code != "en") || code == currentLanguage)
        return;
    currentLanguage = code;
    QSettings locale(QSettings::IniFormat, QSettings::UserScope, "MystHeaven", "MystHeaven");
    locale.setValue("language", code);
    locale.sync();
    emit currentLanguageChanged();
}
bool GameBridge::TryDodge()
{
    const bool success = movement.IsGrounded()
                             ? battle.StartDodge(facing)
                             : (!battle.IsAttacking() && !battle.IsDodging() &&
                                !battle.IsParrying() && movement.StartAirDash(facing));
    if (success)
    {
        Play("dodge");
        dodgeBuffer = 0;
    }
    return success;
}
void GameBridge::ClearKeys()
{
    if (QThread::currentThread() != thread())
    {
        QMetaObject::invokeMethod(this, [this] { ClearKeys(); }, Qt::QueuedConnection);
        return;
    }
    left = right = jump = false;
    jumpBuffer = dodgeBuffer = 0;
    lastDirection = 0;
    isMoving = false;
    battle.ClearAttackBuffer();
}
void GameBridge::Shake(float power, float duration)
{
    shakePower = power;
    shakeTime = shakeDuration = duration;
}
void GameBridge::AdvancePresentation(float dt)
{
    auto decay = [dt](float &time) { time = time > dt ? time - dt : 0; };
    decay(hurtAnim);
    decay(landAnim);
    decay(healAnim);
    decay(restAnim);
    decay(turnAnim);
    decay(shakeTime);
}
void GameBridge::Reset(float x)
{
    movement = PlayerMovement(x, 500, 40, 60);
    movement.SetLevel(battle.GetLevelNumber());
    camera = GameCamera(WorldMap::Width(battle.GetLevelNumber()), 1000);
    camera.Follow(x, 40);
    cameraY = 0;
    ClearKeys();
    facing = true;
    inventory = false;
    selection = 0;
    accumulator = hitStop = 0;
    residentLine = 0;
    stepDistance = 0;
    hurtAnim = landAnim = healAnim = restAnim = turnAnim = shakeTime = shakeDuration = shakePower =
        0;
}
bool GameBridge::WriteBackup()
{
    QFile in("data/savegame.txt");
    if (!in.open(QIODevice::ReadOnly))
        return false;
    const QByteArray bytes = in.readAll();
    if (bytes.isEmpty() || in.error() != QFileDevice::NoError)
        return false;
    QSaveFile backup("data/savegame.bak");
    if (!backup.open(QIODevice::WriteOnly) || backup.write(bytes) != bytes.size())
        return false;
    return backup.commit();
}
bool GameBridge::StoreProgress()
{
    if (!battle.SaveProgress("data/savegame.txt", movement.GetX()))
        return false;
    if (!WriteBackup())
        qWarning() << "MystHeaven: backup save failed";
    return true;
}
void GameBridge::Save()
{
    if (session && battle.GetPlayer() && battle.GetPlayer()->IsAlive())
        notice = StoreProgress() ? "Progress saved" : "Save failed";
    PublishState();
}
void GameBridge::NewGame()
{
    travelTarget = 0;
    travelTime = 0;
    travelSwitched = false;
    lastCueScene = 0;
    lastCueBeat = -1;
    battle.SetDifficulty(settings.GetDifficulty());
    session = battle.Load("data/mystheaven.txt");
    if (session)
    {
        Reset();
        ending = false;
        page = -1;
        scene = 1;
        Save();
    }
    else
        notice = "Cannot load game data";
    PublishState();
}
void GameBridge::Continue()
{
    if (!session)
        return;
    page = -1;
    if (battle.IsFinished())
        scene = 5;
    ClearKeys();
    PublishState();
}
void GameBridge::Menu(int p)
{
    if (p == 6 && (!session || !battle.IsFinished()))
        return;
    if (p == 0 && page != 7)
        Save();
    page = p;
    residentLine = 0;
    inventory = false;
    ClearKeys();
    PublishState();
}
void GameBridge::Cycle(int row, int direction)
{
    settings.Cycle(row, direction);
    settings.Save("data/settings.txt");
    UpdateAudio();
    PublishState();
}
void GameBridge::Dismiss()
{
    if (QThread::currentThread() != thread())
    {
        QMetaObject::invokeMethod(this, [this] { Dismiss(); }, Qt::QueuedConnection);
        return;
    }
    if (audioReady && !shuttingDown)
        for (int i = 24; i < AudioDirector::OriginalCount; ++i)
        {
#ifdef Q_OS_WIN
            if (nativeAudio)
                nativeAudio->StopEffect(i);
            else
#endif
                if ((*(sounds + i)))
                (*(sounds + i))->stop();
        }
    lastCueScene = 0;
    lastCueBeat = -1;
    if (travelTarget)
    {
        travelTime = travelSwitched ? 3.60 : 3.00;
        ClearKeys();
        PublishState();
        return;
    }
    if (scene >= 6 && scene <= 9)
    {
        battle.MarkStoryRead();
        if (!StoreProgress())
            notice = "Save failed";
    }
    if (scene == 5)
    {
        page = 6;
        ending = true;
    }
    scene = 0;
    ClearKeys();
    PublishState();
}
void GameBridge::Scroll(int d)
{
    int n = battle.GetInventory().GetCount();
    if (inventory && n > 0)
        selection = (selection + d + n) % n;
    PublishState();
}
void GameBridge::SelectItem(int index)
{
    if (inventory && index >= 0 && index < battle.GetInventory().GetCount())
    {
        selection = index;
        PublishState();
    }
}
void GameBridge::Attack()
{
    if (applicationActive && !shuttingDown && !travelTarget && page < 0 && !scene && !inventory &&
        !residentLine && session && battle.GetPlayer() && battle.GetPlayer()->IsAlive() &&
        !battle.IsFinished())
    {
        if (movement.IsAirDashing())
            return;
        const auto sequence = battle.GetAttackSequence();
        battle.Attack(movement, facing);
        if (sequence != battle.GetAttackSequence())
            PlaySwing();
        PublishState();
    }
}
void GameBridge::Key(int key, bool down, bool repeat)
{
    switch (key)
    {
    case 0x0424:
    case 0x0444:
        key = Qt::Key_A;
        break;
    case 0x0412:
    case 0x0432:
        key = Qt::Key_D;
        break;
    case 0x041A:
    case 0x043A:
        key = Qt::Key_R;
        break;
    case 0x041E:
    case 0x043E:
        key = Qt::Key_J;
        break;
    case 0x0419:
    case 0x0439:
        key = Qt::Key_Q;
        break;
    case 0x0423:
    case 0x0443:
        key = Qt::Key_E;
        break;
    case 0x0420:
    case 0x0440:
        key = Qt::Key_H;
        break;
    case 0x0428:
    case 0x0448:
        key = Qt::Key_I;
        break;
    case 0x0410:
    case 0x0430:
        key = Qt::Key_F;
        break;
    case 0x0415:
    case 0x0435:
        key = Qt::Key_T;
        break;
    case 0x041D:
    case 0x043D:
        key = Qt::Key_Y;
        break;
    case 0x0413:
    case 0x0433:
        key = Qt::Key_U;
        break;
    case 0x041F:
    case 0x043F:
        key = Qt::Key_G;
        break;
    case 0x0414:
    case 0x0434:
        key = Qt::Key_L;
        break;
    }
    if (!down)
    {
        if (repeat)
            return;
        const bool changedKey = (key == Qt::Key_A && left) || (key == Qt::Key_D && right) ||
                                (key == Qt::Key_Space && jump);
        if (key == Qt::Key_A)
        {
            left = false;
            if (right)
            {
                lastDirection = 1;
                if (!movement.IsAirDashing())
                    facing = true;
            }
        }
        if (key == Qt::Key_D)
        {
            right = false;
            if (left)
            {
                lastDirection = -1;
                if (!movement.IsAirDashing())
                    facing = false;
            }
        }
        if (key == Qt::Key_Space)
            jump = false;
        if (changedKey)
            PublishState();
        return;
    }
    if (!applicationActive || shuttingDown)
        return;
    if (travelTarget)
    {
        ClearKeys();
        if (!repeat && key == Qt::Key_Escape)
            Dismiss();
        return;
    }
    if (scene)
    {
        ClearKeys();
        if (!repeat && key == Qt::Key_Escape)
            Dismiss();
        return;
    }
    if (page >= 0)
    {
        if (!repeat && key == Qt::Key_Escape && (page == 5 || page == 6))
            Menu(0);
        else if (!repeat && ((key == Qt::Key_Escape && page == 2) ||
                             (page == 4 && (key == Qt::Key_Escape || key == Qt::Key_L))))
            Menu(-1);
        return;
    }
    if (!session || !battle.GetPlayer())
        return;
    if (residentLine)
    {
        if (!repeat && (key == Qt::Key_F || key == Qt::Key_Escape))
        {
            residentLine = 0;
            PublishState();
        }
        return;
    }
    if (battle.IsFinished())
    {
        ClearKeys();
        return;
    }
    if (key == Qt::Key_Escape && !repeat)
    {
        if (inventory)
            inventory = false;
        else
            Menu(2);
        ClearKeys();
        PublishState();
        return;
    }
    if (!battle.GetPlayer()->IsAlive())
    {
        ClearKeys();
        if (key == Qt::Key_R && !repeat)
        {
            if (battle.Respawn())
            {
                Reset(battle.GetCheckpointX() - 20);
                Play("respawn");
                Save();
            }
            else
                NewGame();
            PublishState();
        }
        return;
    }
    if (key == Qt::Key_L && !repeat && !inventory)
    {
        Menu(4);
        return;
    }
    if (key == Qt::Key_I && !repeat)
    {
        inventory = !inventory;
        selection = 0;
        ClearKeys();
        PublishState();
        return;
    }
    if (inventory)
    {
        if (key == Qt::Key_Up)
            Scroll(-1);
        if (key == Qt::Key_Down)
            Scroll(1);
        if ((key == Qt::Key_Return || key == Qt::Key_Enter) && !repeat &&
            battle.GetInventory().GetCount() > 0)
        {
            if (battle.UseItem(selection))
            {
                Play("pickup");
                Save();
            }
            int n = battle.GetInventory().GetCount();
            if (selection >= n)
                selection = n > 0 ? n - 1 : 0;
        }
        PublishState();
        return;
    }
    if (key == Qt::Key_A)
    {
        if (left)
            return;
        left = true;
        lastDirection = -1;
        restAnim = healAnim = 0;
        if (!movement.IsAirDashing())
        {
            if (facing)
                turnAnim = .11f;
            facing = false;
        }
        PublishState();
        return;
    }
    if (key == Qt::Key_D)
    {
        if (right)
            return;
        right = true;
        lastDirection = 1;
        restAnim = healAnim = 0;
        if (!movement.IsAirDashing())
        {
            if (!facing)
                turnAnim = .11f;
            facing = true;
        }
        PublishState();
        return;
    }
    if (key == Qt::Key_Space)
    {
        restAnim = healAnim = 0;
        if (!repeat && !jump)
        {
            jumpBuffer = .12f;
            if (!movement.IsGrounded() && !battle.IsDodging() && movement.AirJump())
            {
                Play("jump");
                jumpBuffer = 0;
                PublishState();
            }
        }
        jump = true;
        return;
    }
    if (repeat)
        return;
    switch (key)
    {
    case Qt::Key_T:
    case Qt::Key_Y:
    {
        const int kind = key == Qt::Key_T ? 1 : 2;
        if (!movement.IsAirDashing() && battle.Skill(movement, facing, kind))
        {
            Play(kind == 1 ? "crescent" : "pierce");
            notice = kind == 1 ? "Crescent Slash" : "Phantom Pierce";
        }
        else
            notice = "Skill unavailable: stamina or cooldown";
        break;
    }
    case Qt::Key_U:
        if (!movement.IsAirDashing() && battle.Launch(movement, facing))
            Play("launcher");
        break;
    case Qt::Key_G:
        if (!movement.IsAirDashing() && battle.Parry())
            Play("guard");
        break;
    case Qt::Key_J:
        Attack();
        break;
    case Qt::Key_Q:
        if (!movement.IsAirDashing())
        {
            const bool was = battle.IsAttacking();
            battle.Spin(movement, facing);
            if (!was && battle.IsSpinning())
                Play("spin");
        }
        break;
    case Qt::Key_E:
    {
        if (movement.IsAirDashing())
            break;
        const int before = battle.GetPlayer()->GetExceed();
        battle.Charge();
        if (battle.GetPlayer()->GetExceed() > before)
            Play("charge");
        break;
    }
    case Qt::Key_Shift:
        if (!TryDodge() &&
            (battle.IsAttacking() || battle.GetCooldown() > 0 || battle.IsParrying()) &&
            battle.GetCooldown() <= .15f)
            dodgeBuffer = .16f;
        break;
    case Qt::Key_H:
        if (battle.UseElixir())
        {
            healAnim = .65f;
            restAnim = 0;
            Play("heal");
        }
        break;
    case Qt::Key_F:
    {
        if (AtResident(battle.GetLevelNumber(), movement))
        {
            if (!repeat)
            {
                ClearKeys();
                accumulator = 0;
                residentLine = 1;
                residentElapsed = 0;
            }
            break;
        }
        const int before = battle.GetSecretsFound();
        if (battle.Interact(movement.GetX() + 20, movement.GetY() + 60))
        {
            if (battle.WasRestInteraction())
            {
                restAnim = .85f;
                healAnim = 0;
            }
            Play("pickup");
            Save();
            if (battle.GetSecretsFound() > before)
            {
                notice = "Secret discovered: +2 elixirs";
                Play("heal");
            }
        }
        else if (std::abs(movement.GetX() + 20 - Story::NoteX(battle.GetLevelNumber())) < 75 &&
                 movement.GetY() + 60 > 410)
        {
            scene = battle.GetLevelNumber() + 5;
            ClearKeys();
        }
    }
    break;
    }
    PublishState();
}
void GameBridge::Music(double elapsed)
{
    if (!audioReady || shuttingDown)
        return;
    if (QThread::currentThread() != thread())
    {
        QMetaObject::invokeMethod(this, [this, elapsed] { Music(elapsed); }, Qt::QueuedConnection);
        return;
    }
    const QString next = scene == 5 || page == 6                           ? "ending"
                         : page == 0 || page == 5 || page == 7 || !session ? "menu"
                         : battle.GetLevelNumber() == 4
                             ? "boss"
                             : QString::fromLatin1(*(backgrounds + battle.GetLevelNumber() - 1));

    pendingTrack = next;
    UpdateCombatMusic(elapsed);
    const float duck = !applicationActive                    ? 0.0f
                       : scene == 5                          ? 0.82f
                       : scene                               ? 0.48f
                       : travelTarget                        ? 0.52f
                       : page == 2 || page == 4 || inventory ? 0.72f
                                                             : 1.0f;
    const float desired = track == pendingTrack ? settings.GetMusicVolume() / 100.0f * duck *
                                                      (1.0f - .28f * audioDirector.Gain())
                                                : 0.0f;
    const float delta = desired - musicGain;
    const float gainStep = 3.125f * float(elapsed > 0.10 ? 0.10 : elapsed);
    if (delta > gainStep)
        musicGain += gainStep;
    else if (delta < -gainStep)
        musicGain -= gainStep;
    else
        musicGain = desired;
#ifdef Q_OS_WIN
    if (nativeAudio)
    {
        if (std::abs(nativeMusicGain - musicGain) > 0.002f ||
            (musicGain == 0 && nativeMusicGain != 0))
        {
            nativeAudio->MusicVolume(musicGain);
            nativeMusicGain = musicGain;
        }
        if (track != pendingTrack && musicGain <= 0.001f)
        {
            track = pendingTrack;
            nativeMusicGain = musicGain;
            if (!nativeAudio->SetMusic(QDir::currentPath() + "/assets/audio155/" + track + ".wav",
                                       musicGain))
                qWarning() << "MystHeaven: cannot load native music" << track;
        }
        return;
    }
#endif
    if (std::abs(output->volume() - musicGain) > 0.005f ||
        (musicGain == 0.0f && output->volume() != 0.0f))
        output->setVolume(musicGain);
    if (track != pendingTrack && musicGain <= 0.001f)
    {
        track = pendingTrack;
        music->setSource(
            QUrl::fromLocalFile(QDir::currentPath() + "/assets/audio/" + track + ".mp3"));
        music->play();
    }
}
void GameBridge::SceneCue(int sceneId, int beat)
{
    if (QThread::currentThread() != thread())
    {
        QMetaObject::invokeMethod(
            this, [this, sceneId, beat] { SceneCue(sceneId, beat); }, Qt::QueuedConnection);
        return;
    }
    if (sceneId != scene || sceneId < 1 || sceneId > 9 || travelTarget || beat < 0 ||
        beat > (sceneId == 5 ? 4 : 2))
        return;
    if (lastCueScene == sceneId && lastCueBeat == beat)
        return;
    lastCueScene = sceneId;
    lastCueBeat = beat;
    if (sceneId == 5)
    {
        const char *const cues[] = {"reveal", "seal", "oath", "crown", "reveal"};
        Play((*(cues + beat)));
    }
    else if (sceneId == 1)
        Play(beat == 1 ? "seal" : beat == 0 ? "reveal" : "oath");
    else if (sceneId >= 6)
        Play(beat == 0 ? "page" : beat == 2 ? "reveal" : "oath");
    else
        Play(beat == 0 ? "reveal" : sceneId == 4 && beat == 1 ? "seal" : "oath");
}
void GameBridge::Tick()
{
    if (shuttingDown)
        return;
    struct TickSample
    {
        bool enabled;
        QElapsedTimer clock;
        double &total;
        double &peak;
        int &count;
        TickSample(bool value, double &sum, double &high, int &n)
            : enabled(value), total(sum), peak(high), count(n)
        {
            if (enabled)
                clock.start();
        }
        ~TickSample()
        {
            if (enabled)
            {
                const double ms = clock.nsecsElapsed() / 1000000.0;
                total += ms;
                if (ms > peak)
                    peak = ms;
                ++count;
            }
        }
    } sample(profileEnabled, tickTotalMs, tickPeakMs, tickSamples);
    double dt = clock.nsecsElapsed() / 1000000000.0;
    clock.restart();
    SampleFrames();
    const bool running =
        applicationActive &&
        (travelTarget || (page < 0 && !scene && !inventory && session && battle.GetPlayer() &&
                          battle.GetPlayer()->IsAlive() &&
                          (!battle.IsFinished() || (!ending && battle.GetEnemyDeathTime(0) > 0))));
    const int interval = !applicationActive ? 80 : running ? 8 : 32;
    if (timer.interval() != interval)
        timer.setInterval(interval);

    if (audioReady)
    {
        audioElapsed += dt;
        if (audioElapsed >= 0.032)
        {
            Music(audioElapsed);
            UpdateAudio();
            audioElapsed = 0;
        }
    }
    if (!applicationActive)
    {
        accumulator = 0;
        return;
    }
    if (travelTarget)
    {
        travelTime += dt > 0.05 ? 0.05 : dt;
        bool changedRegion = false;
        if (!travelSwitched && travelTime >= 3.00)
        {
            changedRegion = true;
            const int to = travelTarget;
            const bool first = !battle.HasVisited(to);
            if (battle.TravelTo(to))
            {
                Reset(100);
                scene = first ? to : 0;
                Save();
            }
            travelSwitched = true;
        }
        if (travelTime >= 3.60)
        {
            travelTarget = 0;
            travelTime = 0;
            travelSwitched = false;
            ClearKeys();
        }
        accumulator = 0;
        presentationElapsed += dt;
        if (changedRegion || !travelTarget || presentationElapsed >= 1.0 / 60)
        {
            presentationElapsed = 0;
            PublishState();
        }
        return;
    }
    if (page >= 0 || scene || inventory || !session || !battle.GetPlayer() ||
        !battle.GetPlayer()->IsAlive())
    {
        accumulator = 0;
        return;
    }
    // Advance only the conversation. Never replay missed combat ticks on resume.
    if (residentLine)
    {
        const bool raven = battle.GetLevelNumber() == 3;
        residentElapsed += dt;
        if (residentElapsed >= (raven ? 1.35 : 6.0))
        {
            residentLine = !raven && residentLine == 1 ? 2 : 0;
            residentElapsed = 0;
            PublishState();
        }
        return;
    }
    if (battle.IsFinished())
    {
        if (!ending)
        {
            ClearKeys();
            if (battle.GetEnemyDeathTime(0) > 0)
            {
                battle.UpdateVisualTimers(static_cast<float>(dt > 0.05 ? 0.05 : dt));
                presentationElapsed += dt;
                if (presentationElapsed >= 1.0 / 60 || battle.GetEnemyDeathTime(0) <= 0)
                {
                    presentationElapsed = 0;
                    PublishState();
                }
                return;
            }
            ending = true;
            scene = 5;
            Save();
            PublishState();
        }
        return;
    }
    if (hitStop > 0)
    {
        hitStop -= dt;
        if (hitStop < 0)
            hitStop = 0;
        AdvancePresentation(static_cast<float>(dt > 0.05 ? 0.05 : dt));
        presentationElapsed += dt;
        if (presentationElapsed >= 1.0 / 60 || hitStop <= 0)
        {
            presentationElapsed = 0;
            PublishState();
        }
        return;
    }
    accumulator += dt;
    if (accumulator > 0.1)
        accumulator = 0.1;
    bool updated = false;
    while (accumulator >= 1.0 / 60)
    {
        constexpr float step = 1.f / 60;
        accumulator -= 1.0 / 60;
        updated = true;
        AdvancePresentation(step);
        const bool wasGrounded = movement.IsGrounded();
        const float oldX = movement.GetX();
        if (jumpBuffer > 0)
        {
            if (wasGrounded && !battle.IsDodging())
            {
                movement.Jump();
                if (!movement.IsGrounded())
                {
                    Play("jump");
                    jumpBuffer = 0;
                }
            }
            if (jumpBuffer > 0)
                jumpBuffer = (jumpBuffer > step ? jumpBuffer - step : 0.f);
        }
        const bool moveLeft = left && (!right || lastDirection < 0),
                   moveRight = right && (!left || lastDirection > 0);
        if (moveLeft != moveRight && !movement.IsAirDashing())
            facing = moveRight;
        if (dodgeBuffer > 0 && !TryDodge())
            dodgeBuffer = (dodgeBuffer > step ? dodgeBuffer - step : 0.f);
        if (battle.IsDodging())
        {
            movement.Dash((battle.IsDodgeRight() ? 1 : -1) * 520 * step, camera.GetWorldWidth());
            movement.Update(step, false, false, camera.GetWorldWidth());
        }
        else
            movement.Update(step, moveLeft, moveRight, camera.GetWorldWidth());
        isMoving = std::abs(movement.GetX() - oldX) > 0.01f;
        if (movement.HasFallen())
        {
            battle.Fall();
            Play("death");
            ClearKeys();
            break;
        }
        if (!wasGrounded && movement.IsGrounded())
        {
            landAnim = .18f;
            Play("land");
            stepDistance = 0;
        }
        else if (wasGrounded && movement.IsGrounded() && !battle.IsDodging() &&
                 moveLeft != moveRight)
        {
            stepDistance += std::abs(movement.GetX() - oldX);
            if (stepDistance >= 76)
            {
                stepDistance -= 76;
                Play("step");
            }
        }
        else
            stepDistance = 0;
        camera.Follow(movement.GetX(), 40);
        cameraY = FollowVertical(cameraY, movement.GetY() + 60, movement.IsGrounded(), step);
        const int region = battle.GetLevelNumber();
        const bool eliteAlive = region < 4 && battle.GetEnemy(8) && battle.GetEnemy(8)->IsAlive();
        const bool miniAlive = region < 4 && battle.GetEnemy(9) && battle.GetEnemy(9)->IsAlive();
        const int oldHp = battle.GetPlayer()->GetHealth(), oldXP = battle.GetXP();
        const bool oldCounter = battle.CounterReady();
        const int oldPhase = battle.GetBossPhase();
        const bool oldCast = region == 4 && battle.GetEnemyWindup(0) > 0;
        const float oldBossEffect = battle.GetBossEffectTime();
        const int impactSkill = battle.GetSkill();
        const bool impactSpin = battle.IsSpinning();
        const int impactCombo = battle.GetCombo();
        const auto oldSequence = battle.GetAttackSequence();
        constexpr int audioEnemyLimit = 32;
        const bool cueEnabled = audioReady && settings.GetEffectsVolume() > 0;
        const int audioEnemies =
            cueEnabled ? (battle.GetEnemyCount() < audioEnemyLimit ? battle.GetEnemyCount()
                                                                   : audioEnemyLimit)
                       : 0;
        int oldEnemyHp[audioEnemyLimit]{};
        bool oldStrike[audioEnemyLimit]{};
        int oldShadowHp[2]{};
        for (int i = 0; i < audioEnemies; ++i)
        {
            (*(oldEnemyHp + i)) = battle.GetEnemy(i)->GetHealth();
            (*(oldStrike + i)) = battle.GetEnemyStrikeTime(i) > 0;
        }
        if (cueEnabled && region == 4)
            for (int i = 0; i < 2; ++i)
                (*(oldShadowHp + i)) = battle.GetShadowHealth(i);
        battle.Update(step, movement);
        int hitEnemy = -1, strikeEnemy = -1;
        bool ordinaryDeath = false, shadowHit = false;
        float hitDistance = 100000.f, strikeDistance = 100000.f;
        for (int i = 0; i < audioEnemies; ++i)
        {
            const Enemy *e = battle.GetEnemy(i);
            const float distance = std::abs(battle.GetEnemyX(i) + 20 - movement.GetX() - 20);
            if (e->GetHealth() < (*(oldEnemyHp + i)) && distance < hitDistance)
            {
                hitEnemy = i;
                hitDistance = distance;
            }
            if ((*(oldEnemyHp + i)) > 0 && !e->IsAlive() && region < 4 &&
                battle.GetEnemyRank(i) == 0)
                ordinaryDeath = true;
            if (region < 4 && !(*(oldStrike + i)) && battle.GetEnemyStrikeTime(i) > 0 &&
                distance < strikeDistance && distance < 560)
            {
                strikeEnemy = i;
                strikeDistance = distance;
            }
        }
        if (cueEnabled && region == 4)
            for (int i = 0; i < 2; ++i)
                if (battle.GetShadowHealth(i) < (*(oldShadowHp + i)))
                    shadowHit = true;
        if (strikeEnemy >= 0)
        {
            const Enemy *e = battle.GetEnemy(strikeEnemy);
            const auto kind = e->GetDamageType();
            const int sprite = (region - 1) * 4 + strikeEnemy % 4;
            PlayCue(battle.GetEnemyRank(strikeEnemy) > 0 ? AudioDirector::Heavy
                    : kind == DAMAGE_MAGIC || kind == DAMAGE_ENERGY || kind == DAMAGE_PSYCHIC
                        ? AudioDirector::Cast
                    : sprite == 2 || sprite == 10 || sprite == 9 ? AudioDirector::Beast
                                                                 : AudioDirector::EnemyBlade);
        }
        if (region == 4 && battle.IsFinished() && battle.GetXP() > oldXP)
            notice = StoreProgress() ? "Progress saved" : "Save failed";
        if (oldSequence != battle.GetAttackSequence())
            PlaySwing();
        const bool reflected = !oldCounter && battle.CounterReady();
        if (reflected)
            Play("parry");
        if (battle.GetPlayer()->GetHealth() < oldHp)
        {
            hurtAnim = .24f;
            restAnim = healAnim = 0;
            Shake(3.5f, .15f);
            Play(battle.GetPlayer()->IsAlive() ? "hurt" : "death");
        }
        if (battle.GetXP() > oldXP)
        {
            if (region == 4 || !battle.GetAliveCount() ||
                (eliteAlive && !battle.GetEnemy(8)->IsAlive()) ||
                (miniAlive && !battle.GetEnemy(9)->IsAlive()))
                Play("victory");
            else if (ordinaryDeath)
                PlayCue(AudioDirector::EnemyDeath);
            if (battle.GetXP() / 100 > oldXP / 100)
                Play("levelup");
        }
        if (region == 4)
        {
            if (oldPhase == 1 && battle.GetBossPhase() == 2)
                Play("phase");
            else if (!oldCast && battle.GetEnemyWindup(0) > 0)
                Play("warning");
            if (battle.GetBossEffectTime() > 0 && oldBossEffect <= 0)
            {
                const int kind = battle.GetBossAttack();
                if (kind == 6)
                    PlayCue(AudioDirector::RoyalBlades);
                else if (kind == 7)
                    PlayCue(AudioDirector::RoyalCombo);
                else
                    Play("boss");
            }
        }
        const bool eliteWon = eliteAlive && !battle.GetEnemy(8)->IsAlive();
        const bool miniWon = miniAlive && !battle.GetEnemy(9)->IsAlive();
        if (eliteWon || miniWon)
        {
            static const char *const rewards[] = {"Ashguard armor",   "Emberfang sword",
                                                  "Sanctuary amulet", "Abyssal knight armor",
                                                  "Bloodthorn sword", "Thornheart amulet"};
            QString earned =
                eliteWon ? QString::fromLatin1(*(rewards + (region - 1) * 2)) : QString();
            if (miniWon)
            {
                if (!earned.isEmpty())
                    earned += " + ";
                earned += QString::fromLatin1(*(rewards + (region - 1) * 2 + 1));
            }
            if (battle.GetPlayer()->IsAlive())
                Save();
            const bool failed = notice == "Save failed";
            notice = "Loot: " + earned + (failed ? " (save failed)" : "");
            Play("pickup");
        }
        if (battle.ConsumeImpact())
        {
            if (!reflected)
            {
                if (hitEnemy >= 0)
                {
                    const Enemy *e = battle.GetEnemy(hitEnemy);
                    const int sprite = (region - 1) * 4 + hitEnemy % 4;
                    const int material = region == 4 || battle.GetEnemyRank(hitEnemy) > 0 ||
                                                 sprite == 1 || sprite == 5
                                             ? 1
                                         : e->GetDamageType() == DAMAGE_MAGIC ||
                                                 e->GetDamageType() == DAMAGE_ENERGY ||
                                                 e->GetDamageType() == DAMAGE_PSYCHIC
                                             ? 2
                                             : 1;
                    PlayCue(audioDirector.Hit(material));
                }
                else if (shadowHit)
                    PlayCue(audioDirector.Hit(1));
                else
                    Play("hit");
            }
            hitStop = reflected                                            ? .065
                      : impactSkill == 4                                   ? .075
                      : impactSkill == 2                                   ? .065
                      : impactSkill == 1 || impactSkill == 3 || impactSpin ? .055
                      : impactCombo == 3                                   ? .045
                                                                           : .028;
            Shake(reflected                              ? 4.0f
                  : impactSkill == 4 || impactSkill == 2 ? 6.0f
                  : impactSkill || impactSpin            ? 4.5f
                                                         : 2.0f,
                  .14f);
            accumulator = 0;
            break;
        }
        if (!battle.GetPlayer()->IsAlive())
        {
            ClearKeys();
            break;
        }
        if (battle.IsFinished())
        {
            ClearKeys();
            break;
        }

        if (movement.IsGrounded() && hurtAnim <= 0 && restAnim <= 0 && healAnim <= 0 &&
            battle.ShouldReadStory(movement.GetX() + 20, movement.GetY() + 60))
        {
            scene = region + 5;
            ClearKeys();
            accumulator = 0;
            break;
        }

        if (movement.GetX() + movement.GetWidth() >= camera.GetWorldWidth() - 2 &&
            battle.GetAliveCount() == 0 && !battle.IsAttacking() && !battle.IsDodging())
        {
            const int from = battle.GetLevelNumber();

            const int to = from == 3 && !battle.IsRegionCleared(2) ? 2 : from + 1;
            if (from < 4 && battle.CanTravelTo(to))
            {
                Play("travel");
                travelTarget = to;
                travelTime = 0;
                travelSwitched = false;
                ClearKeys();
                accumulator = 0;
            }
            if (travelTarget)
                break;
        }
    }
    if (updated)
        PublishState();
}
void GameBridge::RefreshGeometry(int level) const
{
    if (geometryLevel == level)
        return;
    cachedGaps.clear();
    cachedPlatforms.clear();
    cachedFloorSpans.clear();
    geometryLevel = level;
    float start = 0;
    for (int i = 0; i < WorldMap::GapCount(level); ++i)
    {
        const float edge = WorldMap::GapX(level, i);
        cachedGaps.append(edge);
        if (edge > start)
            cachedFloorSpans.append(QVariantMap{{"start", start}, {"end", edge}});
        start = edge + WorldMap::GapWidth();
    }
    const float end = WorldMap::Width(level);
    if (end > start)
        cachedFloorSpans.append(QVariantMap{{"start", start}, {"end", end}});
    for (int i = 0; i < WorldMap::PlatformCount(level); ++i)
        cachedPlatforms.append(QVariantMap{{"x", WorldMap::PlatformX(level, i)},
                                           {"y", WorldMap::PlatformY(i)},
                                           {"width", WorldMap::PlatformWidth(level, i)},
                                           {"style", WorldMap::PlatformStyle(level, i)}});
}
namespace
{
const QStringList stateKeys = {QStringLiteral("airDash"),
                               QStringLiteral("airDashProgress"),
                               QStringLiteral("airDashReady"),
                               QStringLiteral("airJumpReady"),
                               QStringLiteral("alive"),
                               QStringLiteral("amuletId"),
                               QStringLiteral("amuletName"),
                               QStringLiteral("armorId"),
                               QStringLiteral("armorName"),
                               QStringLiteral("armorPower"),
                               QStringLiteral("attackAirborne"),
                               QStringLiteral("attackProgress"),
                               QStringLiteral("attackRight"),
                               QStringLiteral("attackSequence"),
                               QStringLiteral("attacking"),
                               QStringLiteral("background"),
                               QStringLiteral("bladeRank"),
                               QStringLiteral("body"),
                               QStringLiteral("bossAimX"),
                               QStringLiteral("bossAimY"),
                               QStringLiteral("bossAttack"),
                               QStringLiteral("bossCast"),
                               QStringLiteral("bossComboStage"),
                               QStringLiteral("bossEffect"),
                               QStringLiteral("bossFacingRight"),
                               QStringLiteral("bossLeft"),
                               QStringLiteral("bossPhase"),
                               QStringLiteral("bossRadius"),
                               QStringLiteral("bossRight"),
                               QStringLiteral("bossTransition"),
                               QStringLiteral("bossVisualPhase"),
                               QStringLiteral("bufferedAttack"),
                               QStringLiteral("camera"),
                               QStringLiteral("cameraY"),
                               QStringLiteral("combo"),
                               QStringLiteral("compareCurrent"),
                               QStringLiteral("compareKind"),
                               QStringLiteral("comparePower"),
                               QStringLiteral("cooldown"),
                               QStringLiteral("counterReady"),
                               QStringLiteral("defeated"),
                               QStringLiteral("difficulty"),
                               QStringLiteral("dodgeProgress"),
                               QStringLiteral("dodgeRight"),
                               QStringLiteral("dodging"),
                               QStringLiteral("effects"),
                               QStringLiteral("effectsVolume"),
                               QStringLiteral("enemies"),
                               QStringLiteral("energyRes"),
                               QStringLiteral("exceed"),
                               QStringLiteral("feet"),
                               QStringLiteral("finished"),
                               QStringLiteral("floorSpans"),
                               QStringLiteral("fpsCounter"),
                               QStringLiteral("gaps"),
                               QStringLiteral("gates"),
                               QStringLiteral("grounded"),
                               QStringLiteral("guardRank"),
                               QStringLiteral("healAnim"),
                               QStringLiteral("height"),
                               QStringLiteral("heroLevel"),
                               QStringLiteral("hitStopping"),
                               QStringLiteral("hp"),
                               QStringLiteral("hurtAnim"),
                               QStringLiteral("inventory"),
                               QStringLiteral("itemInfo"),
                               QStringLiteral("items"),
                               QStringLiteral("landAnim"),
                               QStringLiteral("level"),
                               QStringLiteral("magicRes"),
                               QStringLiteral("maxHp"),
                               QStringLiteral("maxStamina"),
                               QStringLiteral("mode"),
                               QStringLiteral("moving"),
                               QStringLiteral("music"),
                               QStringLiteral("notice"),
                               QStringLiteral("objects"),
                               QStringLiteral("page"),
                               QStringLiteral("parryCooldown"),
                               QStringLiteral("parryProgress"),
                               QStringLiteral("parrying"),
                               QStringLiteral("platforms"),
                               QStringLiteral("poison"),
                               QStringLiteral("poisonResist"),
                               QStringLiteral("psychicRes"),
                               QStringLiteral("px"),
                               QStringLiteral("regions"),
                               QStringLiteral("remaining"),
                               QStringLiteral("residentX"),
                               QStringLiteral("residentNearby"),
                               QStringLiteral("residentLine"),
                               QStringLiteral("restAnim"),
                               QStringLiteral("right"),
                               QStringLiteral("runDifficulty"),
                               QStringLiteral("safeAudio"),
                               QStringLiteral("scene"),
                               QStringLiteral("secretsFound"),
                               QStringLiteral("secretsTotal"),
                               QStringLiteral("selected"),
                               QStringLiteral("session"),
                               QStringLiteral("shakeX"),
                               QStringLiteral("shakeY"),
                               QStringLiteral("shots"),
                               QStringLiteral("skill"),
                               QStringLiteral("skillPoints"),
                               QStringLiteral("spin"),
                               QStringLiteral("spinRadius"),
                               QStringLiteral("stamina"),
                               QStringLiteral("title"),
                               QStringLiteral("totalSecrets"),
                               QStringLiteral("travelDestination"),
                               QStringLiteral("travelFade"),
                               QStringLiteral("travelSwitched"),
                               QStringLiteral("travelTime"),
                               QStringLiteral("traveling"),
                               QStringLiteral("turnAnim"),
                               QStringLiteral("verticalSpeed"),
                               QStringLiteral("vigorRank"),
                               QStringLiteral("weaponId"),
                               QStringLiteral("weaponName"),
                               QStringLiteral("weaponPower"),
                               QStringLiteral("width"),
                               QStringLiteral("worldWidth"),
                               QStringLiteral("xp")};
const QStringList actorKeys = {QStringLiteral("boss"),
                               QStringLiteral("damage"),
                               QStringLiteral("death"),
                               QStringLiteral("evading"),
                               QStringLiteral("facingRight"),
                               QStringLiteral("feet"),
                               QStringLiteral("hit"),
                               QStringLiteral("hp"),
                               QStringLiteral("hurtTime"),
                               QStringLiteral("lift"),
                               QStringLiteral("maxHp"),
                               QStringLiteral("miniAttack"),
                               QStringLiteral("miniLeft"),
                               QStringLiteral("miniRight"),
                               QStringLiteral("moving"),
                               QStringLiteral("name"),
                               QStringLiteral("rank"),
                               QStringLiteral("sprite"),
                               QStringLiteral("stagger"),
                               QStringLiteral("strike"),
                               QStringLiteral("strikeDuration"),
                               QStringLiteral("strikeTime"),
                               QStringLiteral("visualId"),
                               QStringLiteral("windup"),
                               QStringLiteral("windupDuration"),
                               QStringLiteral("windupTime"),
                               QStringLiteral("x")};

} // namespace
void GameBridge::InitPresentation()
{
    PrepareMap(stateView, stateKeys);
    PublishState();
}
void GameBridge::PublishState()
{
    Q_ASSERT(QThread::currentThread() == thread());
    if (publishing)
    {
        pendingPublish = true;
        return;
    }
    publishing = true;
    do
    {
        pendingPublish = false;
        QElapsedTimer measure;
        if (profileEnabled)
            measure.start();
        QVariantMap next = BuildState();
        if (next != snapshot)
        {
            QVariantMap view = next;
            const QVariantList rows = next.value(QStringLiteral("enemies")).toList();
            const QVariantList oldRows = snapshot.value(QStringLiteral("enemies")).toList();
            QVariantList actors;
            actors.reserve(rows.size());
            for (qsizetype i = 0; i < rows.size(); ++i)
            {
                const QVariantMap row = rows.at(i).toMap();
                const int id = row.value(QStringLiteral("visualId")).toInt();
                auto *actor = enemyViews.value(id, nullptr);
                const bool created = !actor;
                if (created)
                {
                    actor = new QQmlPropertyMap(static_cast<QObject *>(this));
                    PrepareMap(*actor, actorKeys);
                    enemyViews.insert(id, actor);
                }
                if (created || i >= oldRows.size() || rows.at(i) != oldRows.at(i))
                {
                    const int count = UpdateMap(*actor, row, actorKeys);
                    if (profileEnabled)
                        actorFields += count;
                }
                actors.append(QVariant::fromValue(static_cast<QObject *>(actor)));
            }
            view.insert(QStringLiteral("enemies"), actors);
            snapshot = next;
            const int count = UpdateMap(stateView, view, stateKeys);
            if (profileEnabled)
                changedFields += count;
            emit changed();
        }
        if (profileEnabled)
        {
            const double ms = measure.nsecsElapsed() / 1000000.0;
            publishTotal += ms;
            if (ms > publishPeak)
                publishPeak = ms;
            ++publishSamples;
        }
    } while (pendingPublish && !shuttingDown);
    publishing = false;
}
QVariantMap GameBridge::BuildState() const
{
    int l = session ? battle.GetLevelNumber() : 1;
    QVariantMap s{{"traveling", travelTarget != 0},
                  {"travelTime", travelTime},
                  {"travelDestination", travelTarget},
                  {"travelSwitched", travelSwitched},
                  {"travelFade", travelTarget
                                     ? (travelTime < 0.40   ? travelTime / 0.40
                                        : travelTime < 3.00 ? 1.0
                                                            : 1.0 - (travelTime - 3.00) / 0.60)
                                     : 0.0},
                  {"page", page},
                  {"scene", scene},
                  {"session", session},
                  {"inventory", inventory},
                  {"selected", selection},
                  {"level", l},
                  {"background", QString::fromLatin1(*(backgrounds + l - 1))},
                  {"camera", camera.GetX()},
                  {"cameraY", cameraY},
                  {"airDash", movement.IsAirDashing()},
                  {"airDashProgress", movement.GetAirDashProgress()},
                  {"airJumpReady", movement.CanAirJump()},
                  {"airDashReady", movement.CanAirDash()},
                  {"worldWidth", camera.GetWorldWidth()},
                  {"moving", isMoving},
                  {"grounded", movement.IsGrounded()},
                  {"effects", settings.ShowsEffects()},
                  {"px", movement.GetX() + 20},
                  {"residentX", ResidentX(l)},
                  {"residentNearby", AtResident(l, movement)},
                  {"residentLine", residentLine},
                  {"feet", movement.GetY() + 60},
                  {"right", facing},
                  {"attackRight", battle.IsAttackRight()},
                  {"dodgeRight", battle.IsDodgeRight()},
                  {"difficulty", settings.GetDifficulty()},
                  {"width", settings.GetWidth()},
                  {"height", settings.GetHeight()},
                  {"mode", settings.GetMode()},
                  {"fpsCounter", settings.ShowsFps()},
                  {"music", settings.GetMusicVolume()},
                  {"effectsVolume", settings.GetEffectsVolume()},
                  {"notice", notice},
                  {"title", QString::fromUtf8(Story::Title(scene))},
                  {"body", QString::fromUtf8(Story::Text(scene))}};
    QVariantList enemies, objects, items, shots, gates, regions;
    for (int n = 1; n <= 4; ++n)
        regions.append(QVariantMap{{"level", n},
                                   {"visited", session && battle.HasVisited(n)},
                                   {"cleared", session && battle.IsRegionCleared(n)}});
    const float shake =
        shakeDuration > 0 && session && battle.GetPlayer() && battle.GetPlayer()->IsAlive()
            ? shakeTime / shakeDuration
            : 0;
    const float t = shakeDuration - shakeTime;
    s.insert("shakeX", shakePower * shake * std::sin(t * 95.0f));
    s.insert("shakeY", shakePower * shake * .45f * std::sin(t * 127.0f));
    s.insert("hitStopping", hitStop > 0);
    s.insert("attackSequence", static_cast<qulonglong>(battle.GetAttackSequence()));
    s.insert("attackAirborne", battle.IsAttackAirborne());
    s.insert("parryProgress", battle.GetParryProgress());
    s.insert("hurtAnim", hurtAnim);
    s.insert("landAnim", landAnim);
    s.insert("healAnim", healAnim);
    s.insert("restAnim", restAnim);
    s.insert("turnAnim", turnAnim);
    s.insert("verticalSpeed", movement.GetVerticalSpeed());
    s.insert("bufferedAttack", battle.HasBufferedAttack());
    s.insert("finished", session && battle.IsFinished());
    if (session && page == 6)
    {
        s.insert("defeated", battle.GetDefeatedCount());
        s.insert("totalSecrets", battle.GetTotalSecretsFound());
        s.insert("runDifficulty", battle.GetRunDifficulty());
    }
    s.insert("safeAudio", safeAudio);
    s.insert("gates", gates);
    s.insert("regions", regions);
    if (session && battle.GetPlayer())
    {
        auto p = battle.GetPlayer();
        s.insert("secretsFound", battle.GetSecretsFound());
        s.insert("secretsTotal", WorldMap::SecretCount(l));
        s.insert("xp", battle.GetXP());
        s.insert("heroLevel", battle.GetHeroLevel());
        s.insert("skillPoints", battle.GetSkillPoints());
        s.insert("bladeRank", battle.GetUpgradeRank(0));
        s.insert("vigorRank", battle.GetUpgradeRank(1));
        s.insert("guardRank", battle.GetUpgradeRank(2));
        const Inventory &inv = battle.GetInventory();
        s.insert("weaponId", inv.GetWeaponId());
        if (inventory)
        {
            s.insert("weaponName", QString::fromUtf8(inv.GetEquippedName(EQUIP_WEAPON)));
            s.insert("armorName", QString::fromUtf8(inv.GetEquippedName(EQUIP_ARMOR)));
            s.insert("amuletName", QString::fromUtf8(inv.GetEquippedName(EQUIP_AMULET)));
            s.insert("weaponPower", p->GetWeaponPower());
            s.insert("armorPower", inv.GetEquippedPower(EQUIP_ARMOR));
            s.insert("poisonResist", inv.GetPoisonResistance());
            QVariantList itemInfo;
            for (int i = 0; i < inv.GetCount(); ++i)
            {
                Inventory::ItemInfo item;
                if (inv.GetItemInfo(i, item))
                    itemInfo.append(QVariantMap{{"id", item.id},
                                                {"name", QString::fromUtf8(item.name)},
                                                {"kind", int(item.kind)},
                                                {"rarity", item.rarity},
                                                {"power", item.power},
                                                {"extra", item.extra},
                                                {"passive", QString::fromUtf8(item.passive)},
                                                {"equipped", item.equipped}});
            }
            s.insert("itemInfo", itemInfo);
            s.insert("magicRes", inv.GetResistance(DAMAGE_MAGIC));
            s.insert("psychicRes", inv.GetResistance(DAMAGE_PSYCHIC));
            s.insert("energyRes", inv.GetResistance(DAMAGE_ENERGY));
            s.insert("armorId", inv.GetEquippedId(EQUIP_ARMOR));
            s.insert("amuletId", inv.GetEquippedId(EQUIP_AMULET));
            int power = 0, current = 0;
            EquipmentKind kind = EQUIP_WEAPON;
            if (inv.Compare(selection, power, current, kind))
            {
                s.insert("compareKind", int(kind));
                s.insert("comparePower", power);
                s.insert("compareCurrent", current);
            }
        }
        s.insert("hp", p->GetHealth());
        s.insert("maxHp", p->GetMaxHealth());
        s.insert("stamina", p->GetStamina());
        s.insert("maxStamina", p->GetMaxStamina());
        s.insert("exceed", p->GetExceed());
        s.insert("alive", p->IsAlive());
        s.insert("remaining", battle.GetAliveCount());
        s.insert("cooldown", battle.GetCooldown());
        s.insert("parryCooldown", battle.GetParryCooldown());
        s.insert("parrying", battle.IsParrying());
        s.insert("counterReady", battle.CounterReady());
        s.insert("skill", battle.GetSkill());
        s.insert("attacking", battle.IsAttacking());
        s.insert("spin", battle.IsSpinning());
        s.insert("spinRadius", Battle::GetSpinRadius());
        s.insert("dodging", battle.IsDodging());
        s.insert("dodgeProgress", battle.GetDodgeProgress());
        s.insert("combo", battle.GetCombo());
        s.insert("attackProgress", battle.GetAttackProgress());
        s.insert("bossPhase", battle.GetBossPhase());
        s.insert("bossVisualPhase", battle.GetBossVisualPhase());
        s.insert("bossAimX", battle.GetBossAimX());
        s.insert("bossAimY", battle.GetBossAimY());
        s.insert("bossComboStage", battle.GetBossComboStage());
        s.insert("bossEffect", battle.GetBossEffectTime());
        s.insert("bossRadius", battle.GetBossRadius());
        s.insert("bossAttack", battle.GetBossAttack());
        s.insert("bossLeft", battle.GetBossDangerLeft());
        s.insert("bossRight", battle.GetBossDangerRight());
        s.insert("bossCast", battle.GetBossCastProgress());
        s.insert("bossTransition", battle.GetBossTransition());
        s.insert("bossFacingRight", battle.IsBossFacingRight());
        s.insert("poison", battle.IsPoisoned());
        for (int i = 0; i < battle.GetEnemyCount(); ++i)
        {
            auto e = battle.GetEnemy(i);
            enemies.append(QVariantMap{
                {"x", battle.GetEnemyX(i) + 20},
                {"lift", battle.GetEnemyLift(i)},
                {"feet", battle.GetEnemyFeet(i)},
                {"hp", e->GetHealth()},
                {"maxHp", battle.GetEnemyMaxHealth(i)},
                {"sprite", QString::fromLatin1(*(sprites + (l == 4   ? 12
                                                            : i == 8 ? (l == 1   ? 1
                                                                        : l == 2 ? 7
                                                                                 : 8)
                                                            : i == 9 ? (l == 1   ? 1
                                                                        : l == 2 ? 5
                                                                                 : 9)
                                                                     : (l - 1) * 4 + i % 4)))},
                {"rank", battle.GetEnemyRank(i)},
                {"name", QString::fromUtf8(e->GetName())},
                {"visualId", l * 100 + i},
                {"windup", battle.GetEnemyWindup(i) > 0},
                {"windupTime", battle.GetEnemyWindup(i)},
                {"strikeTime", battle.GetEnemyStrikeTime(i)},
                {"hurtTime", battle.GetHitTime(i)},
                {"stagger", battle.GetEnemyStagger(i)},
                {"windupDuration", battle.GetEnemyWindupDuration(i)},
                {"strikeDuration", battle.GetEnemyStrikeDuration(i)},
                {"facingRight", battle.IsEnemyFacingRight(i)},
                {"miniAttack", battle.GetMiniAttack(i)},
                {"miniLeft", battle.GetMiniLeft(i)},
                {"miniRight", battle.GetMiniRight(i)},
                {"moving", battle.IsEnemyMoving(i)},
                {"evading", battle.IsEnemyEvading(i)},
                {"strike", battle.GetEnemyStrikeTime(i) > 0},
                {"damage", battle.GetLastDamage(i)},
                {"death", battle.GetEnemyDeathTime(i)},
                {"hit", battle.GetHitTime(i) > 0},
                {"boss", l == 4}});
            if (battle.HasProjectile(i))
                shots.append(QVariantMap{{"x", battle.GetProjectileX(i)},
                                         {"y", battle.GetProjectileY(i)},
                                         {"angle", battle.GetProjectileAngle(i)}});
        }
        if (l == 4)
            for (int i = 0; i < Battle::GetBossBladeCount(); ++i)
            {
                if (battle.HasBossBlade(i))
                    shots.append(QVariantMap{{"x", battle.GetBossBladeX(i)},
                                             {"y", battle.GetBossBladeY(i)},
                                             {"angle", battle.GetBossBladeAngle(i)},
                                             {"royal", true}});
            }
        for (int i = 0; i < 2; ++i)
        {
            if (l == 4 && battle.GetShadowHealth(i) > 0)
                enemies.append(QVariantMap{{"x", battle.GetShadowX(i) + 20},
                                           {"hp", battle.GetShadowHealth(i)},
                                           {"maxHp", battle.GetShadowMaxHealth(i)},
                                           {"sprite", "soldier"},
                                           {"visualId", l * 100 + 50 + i},
                                           {"windup", battle.GetShadowWindup(i) > 0},
                                           {"windupTime", battle.GetShadowWindup(i)},
                                           {"windupDuration", 0.32f},
                                           {"moving", battle.IsShadowMoving(i)},
                                           {"strike", battle.GetShadowStrike(i) > 0},
                                           {"strikeTime", battle.GetShadowStrike(i)},
                                           {"strikeDuration", 0.24f},
                                           {"damage", 0},
                                           {"death", 0},
                                           {"hit", false},
                                           {"boss", false}});
            float x = WorldMap::CheckpointX(l, i);
            objects.append(
                QVariantMap{{"x", x},
                            {"sprite", battle.HasCheckpoint() && battle.GetCheckpointX() == x
                                           ? "checkpoint_active"
                                           : "checkpoint"},
                            {"hint", "F - Rest"}});
        }
        for (int i = 0; i < battle.GetLootCount(); ++i)
        {
            int k = battle.GetLootKind(i);
            if (k >= 0)
                objects.append(
                    QVariantMap{{"x", battle.GetLootX(i)},
                                {"feet", battle.GetLootFeet(i)},
                                {"secret", k == 3},
                                {"sprite", k == 3   ? "secret_chest"
                                           : k == 2 ? "chest"
                                           : k == 1 ? "potion"
                                                    : "loot"},
                                {"hint", k == 3 ? "F - Open hidden cache" : "F - Pick up"}});
        }
        objects.append(
            QVariantMap{{"x", Story::NoteX(l)}, {"sprite", "note"}, {"hint", "F - Read"}});
        RefreshGeometry(l);
        if (inventory)
            for (int i = 0; i < battle.GetInventory().GetCount(); ++i)
            {
                char buf[1024]{};
                battle.GetInventory().Describe(i, buf, sizeof buf);
                items.append(QString::fromUtf8(buf));
            }
    }
    s.insert("enemies", enemies);
    s.insert("objects", objects);
    s.insert("gaps", session ? cachedGaps : QVariantList{});
    s.insert("platforms", session ? cachedPlatforms : QVariantList{});
    s.insert("floorSpans", session ? cachedFloorSpans : QVariantList{});
    s.insert("items", items);
    s.insert("shots", shots);
    return s;
}

namespace
{
const char *const soundNames[] = {
    "swing",        "spin",         "crescent",     "pierce",       "launcher",     "guard",
    "parry",        "counter",      "charge",       "dodge",        "jump",         "land",
    "step",         "hit",          "hurt",         "death",        "heal",         "pickup",
    "victory",      "levelup",      "warning",      "boss",         "phase",        "travel",
    "reveal",       "seal",         "oath",         "crown",        "page",         "step_stone_1",
    "step_stone_2", "step_stone_3", "step_wood_1",  "step_wood_2",  "step_wood_3",  "step_soil_1",
    "step_soil_2",  "step_soil_3",  "step_water_1", "step_water_2", "step_water_3", "swing_2",
    "swing_3",      "hit_metal_1",  "hit_metal_2",  "hit_flesh_1",  "hit_flesh_2",  "hit_magic_1",
    "hit_magic_2",  "enemy_blade",  "enemy_beast",  "enemy_cast",   "enemy_heavy",  "enemy_death",
    "break_wood",   "royal_blades", "royal_combo"};
const char *const layerNames[] = {"combat_outskirts", "combat_cathedral", "combat_forest",
                                  "combat_citadel", "combat_abyss"};
static_assert(sizeof(soundNames) / sizeof(*soundNames) == AudioDirector::Count);
static_assert(sizeof(layerNames) / sizeof(*layerNames) == AudioDirector::LayerCount);

} // namespace

void GameBridge::InitAudio()
{
    const QString root = QDir::currentPath() + "/assets/audio129/";
#ifdef Q_OS_WIN
    if (nativeAudio)
    {
        for (int i = 0; i < SoundCount; ++i)
        {
            const QString name = QString::fromLatin1((*(soundNames + i)));
            const QString file = i >= AudioDirector::OriginalCount
                                     ? QDir::currentPath() + "/assets/audio158/" + name + ".wav"
                                 : i < 24
                                     ? SelectSound(root, name)
                                     : QDir::currentPath() + "/assets/audio137/" + name + ".wav";
            if (!nativeAudio->LoadEffect(i, file))
            {
                const QString fallback = root + name + ".wav";
                const QString enhanced = QDir::currentPath() + "/assets/audio137/" + name + ".wav";
                if (!nativeAudio->LoadEffect(i, enhanced) && !nativeAudio->LoadEffect(i, fallback))
                    qWarning() << "MystHeaven: unsupported WAV" << file;
            }
        }
        for (int i = 0; i < 4; ++i)
            if (!nativeAudio->LoadAmbient(i, QDir::currentPath() + "/assets/audio137/" +
                                                 QString::fromLatin1((*(backgrounds + i))) +
                                                 "_ambience.wav"))
                qWarning() << "MystHeaven: missing ambience" << i;
        for (int i = 0; i < AudioDirector::LayerCount; ++i)
            if (!nativeAudio->LoadLayer(i, QDir::currentPath() + "/assets/audio158/" +
                                               QString::fromLatin1((*(layerNames + i))) + ".wav"))
                qWarning() << "MystHeaven: missing combat layer" << i;
        return;
    }
#endif
    for (int i = 0; i < SoundCount; ++i)
    {
        auto *a = new QSoundEffect(this);
        (*(sounds + i)) = a;
        a->setSource(QUrl::fromLocalFile(
            i >= AudioDirector::OriginalCount
                ? QDir::currentPath() + "/assets/audio158/" +
                      QString::fromLatin1((*(soundNames + i))) + ".wav"
            : i < 24 ? SelectSound(root, QString::fromLatin1((*(soundNames + i))))
                     : QDir::currentPath() + "/assets/audio137/" +
                           QString::fromLatin1((*(soundNames + i))) + ".wav"));
    }
    for (int i = 0; i < 4; ++i)
    {
        auto *a = new QSoundEffect(this);
        (*(ambience + i)) = a;
        a->setLoopCount(QSoundEffect::Infinite);
        a->setSource(QUrl::fromLocalFile(QDir::currentPath() + "/assets/audio137/" +
                                         QString::fromLatin1((*(backgrounds + i))) +
                                         "_ambience.wav"));
    }
    for (int i = 0; i < AudioDirector::LayerCount; ++i)
    {
        auto *a = new QSoundEffect(this);
        (*(combatLayers + i)) = a;
        a->setLoopCount(QSoundEffect::Infinite);
        a->setVolume(0);
        a->setSource(QUrl::fromLocalFile(QDir::currentPath() + "/assets/audio158/" +
                                         QString::fromLatin1((*(layerNames + i))) + ".wav"));
    }
    UpdateAudio();
}
void GameBridge::UpdateAudio()
{
    if (!audioReady || shuttingDown)
        return;
    if (QThread::currentThread() != thread())
    {
        QMetaObject::invokeMethod(this, [this] { UpdateAudio(); }, Qt::QueuedConnection);
        return;
    }
    const float volume = settings.GetEffectsVolume() / 100.0f;
    const int target = applicationActive && session && page < 0 && !inventory &&
                               battle.GetPlayer() &&
                               (battle.GetPlayer()->IsAlive() || scene == 5) && volume > 0
                           ? (travelTarget                    ? travelTarget - 1
                              : scene == 1 && lastCueBeat < 2 ? 3
                                                              : battle.GetLevelNumber() - 1)
                           : -1;
#ifdef Q_OS_WIN
    if (nativeAudio)
    {
        if (lastEffectsVolume != settings.GetEffectsVolume())
        {
            lastEffectsVolume = settings.GetEffectsVolume();
            for (int i = 0; i < SoundCount; ++i)
                nativeAudio->SetEffectVolume(i, volume * AudioDirector::CueGain(i));
            for (int i = 0; i < 4; ++i)
                nativeAudio->SetAmbientVolume(i, volume * .33f);
        }
        if (target != ambientRegion)
        {
            if (ambientRegion >= 0)
                nativeAudio->StopAmbient(ambientRegion);
            ambientRegion = target;
        }
        if (target >= 0)
            nativeAudio->PlayAmbient(target);
        return;
    }
#endif

    if (lastEffectsVolume != settings.GetEffectsVolume())
    {
        lastEffectsVolume = settings.GetEffectsVolume();
        for (int i = 0; i < SoundCount; ++i)
        {
            (*(sounds + i))->setVolume(volume * AudioDirector::CueGain(i));
            if (volume == 0)
                (*(sounds + i))->stop();
        }
        for (auto *a : ambience)
            a->setVolume(volume * .33f);
    }

    if (target != ambientRegion)
    {
        if (ambientRegion >= 0)
            (*(ambience + ambientRegion))->stop();
        ambientRegion = target;
    }
    if (target >= 0)
    {
        auto *a = (*(ambience + target));
        if (!a->isPlaying() && a->status() == QSoundEffect::Ready)
            a->play();
    }
}
void GameBridge::Play(const char *name)
{
    if (!audioReady || shuttingDown)
        return;
    if (QThread::currentThread() != thread())
    {
        const QByteArray cue(name);
        QMetaObject::invokeMethod(
            this, [this, cue] { Play(cue.constData()); }, Qt::QueuedConnection);
        return;
    }
    if (!applicationActive || settings.GetEffectsVolume() == 0)
        return;

    if (std::strcmp(name, "step") == 0)
    {
        PlayCue(audioDirector.Step(FootSurface()));
        return;
    }
    for (int i = 0; i < SoundCount; ++i)
        if (std::strcmp(name, (*(soundNames + i))) == 0 ||
            (i == 16 && std::strcmp(name, "respawn") == 0))
        {
            PlayCue(i);
            return;
        }
}
void GameBridge::PlayCue(int cue)
{
    if (!audioReady || shuttingDown || !applicationActive || settings.GetEffectsVolume() == 0 ||
        cue < 0 || cue >= SoundCount)
        return;
    if (QThread::currentThread() != thread())
    {
        QMetaObject::invokeMethod(this, [this, cue] { PlayCue(cue); }, Qt::QueuedConnection);
        return;
    }
#ifdef Q_OS_WIN
    if (nativeAudio)
    {
        if (!nativeAudio->PlayEffect(cue) && cue >= AudioDirector::OriginalCount)
            nativeAudio->PlayEffect(CueFallback(cue));
        return;
    }
#endif
    auto *a = (*(sounds + cue));
    if ((!a || a->status() != QSoundEffect::Ready) && cue >= AudioDirector::OriginalCount)
        a = (*(sounds + CueFallback(cue)));
    if (a && a->status() == QSoundEffect::Ready)
        a->play();
}
void GameBridge::PlaySwing()
{
    if (battle.GetSkill() == 4)
    {
        Play("counter");
        return;
    }
    const int combo = battle.GetCombo();
    if (combo == 2)
        PlayCue(AudioDirector::SwingTwo);
    else if (combo == 3)
        PlayCue(AudioDirector::SwingThree);
    else
        Play("swing");
}
void GameBridge::BreakCue()
{
    if (session && page < 0 && !scene && !travelTarget && !inventory && battle.GetPlayer() &&
        battle.GetPlayer()->IsAlive() && battle.IsAttacking())
        PlayCue(AudioDirector::Break);
}
int GameBridge::FootSurface() const
{
    const int region = battle.GetLevelNumber();
    const float y = movement.GetSupportY();
    const float x = movement.GetX() + 20;
    if (y < 499)
    {
        for (int i = 0; i < WorldMap::PlatformCount(region); ++i)
        {
            const float start = WorldMap::PlatformX(region, i);
            if (std::abs(y - WorldMap::PlatformY(i)) < 1 && x >= start - 20 &&
                x <= start + WorldMap::PlatformWidth(region, i) + 20)
                return WorldMap::PlatformStyle(region, i) == 0 ? 0 : 1;
        }
    }
    return region == 2 ? 3 : region == 3 ? 2 : 0;
}
int GameBridge::CombatThreat() const
{
    const float x = movement.GetX() + 20, y = movement.GetY() + 60;
    int threat = 0;
    for (int i = 0; i < battle.GetEnemyCount(); ++i)
    {
        const auto *e = battle.GetEnemy(i);
        if (!e || !e->IsAlive())
            continue;
        if (std::abs(x - battle.GetEnemyX(i) - 20) < 440 &&
            std::abs(y - battle.GetEnemyFeet(i)) < 180)
        {
            if (battle.GetLevelNumber() == 4 || battle.GetEnemyRank(i) > 0)
                return 2;
            threat = 1;
        }
    }
    return threat;
}
void GameBridge::UpdateCombatMusic(double elapsed)
{
    const bool gameplay = applicationActive && session && page < 0 && !scene && !travelTarget &&
                          !inventory && battle.GetPlayer() && battle.GetPlayer()->IsAlive() &&
                          !battle.IsFinished() && track == pendingTrack;
    const int region = gameplay ? battle.GetLevelNumber() : 0;
    audioDirector.Advance(static_cast<float>(elapsed), gameplay, region,
                          gameplay ? CombatThreat() : 0, gameplay ? battle.GetBossPhase() : 0,
                          settings.GetMusicVolume() / 100.f);
    const int target = audioDirector.ActiveLayer();
    const float volume = audioDirector.Gain();
    if (target != playingLayer)
    {
#ifdef Q_OS_WIN
        if (nativeAudio)
        {
            if (playingLayer >= 0)
                nativeAudio->StopLayer(playingLayer);
            if (target >= 0)
                nativeAudio->StartLayer(target);
        }
        else
#endif
        {
            if (playingLayer >= 0)
                (*(combatLayers + playingLayer))->stop();
            if (target >= 0)
            {
                (*(combatLayers + target))->setVolume(0);
                if ((*(combatLayers + target))->status() == QSoundEffect::Ready)
                    (*(combatLayers + target))->play();
            }
        }
        playingLayer = target;
        layerVolume = -1;
    }
    if (target < 0)
        return;
#ifdef Q_OS_WIN
    if (nativeAudio)
    {
        if (std::abs(volume - layerVolume) > .002f || volume == 0)
        {
            nativeAudio->LayerVolume(target, volume);
            layerVolume = volume;
        }
        return;
    }
#endif
    auto *layer = (*(combatLayers + target));
    if (!layer)
        return;
    if (std::abs(volume - layerVolume) > .002f || volume == 0)
    {
        layer->setVolume(volume);
        layerVolume = volume;
    }
    if (!layer->isPlaying() && layer->status() == QSoundEffect::Ready)
        layer->play();
}

void GameBridge::Upgrade(int branch)
{
    if (page == 4 && session && battle.Upgrade(branch))
        Save();
    PublishState();
}

void GameBridge::ResetSkills()
{
    if (page == 4 && session && battle.ResetUpgrades())
        Save();
    PublishState();
}

int GameBridge::ResidentX(int region)
{
    switch (region)
    {
    case 1:
        return 1480;
    case 2:
        return 3690;
    case 3:
        return 6200;
    default:
        return -1000;
    }
}

bool GameBridge::AtResident(int region, const PlayerMovement &movement)
{
    return region >= 1 && region <= 3 && movement.IsGrounded() && movement.GetY() + 60 > 470 &&
           std::abs(movement.GetX() + 20 - ResidentX(region)) < 64;
}

float GameBridge::FollowVertical(float current, float feet, bool grounded, float dt)
{
    float target = current;

    if (grounded && feet >= 499.0f)
        target = 0;
    else if (feet - current < 175.0f)
        target = feet - 175.0f;
    else if (feet - current > 435.0f)
        target = feet - 435.0f;
    if (target > 0)
        target = 0;
    if (target < -420.0f)
        target = -420.0f;
    float delta = (target - current) * 0.13f;
    const float limit = (delta < 0 ? 480.0f : 720.0f) * dt;
    if (delta > limit)
        delta = limit;
    if (delta < -limit)
        delta = -limit;
    if (delta > -0.05f && delta < 0.05f)
        return target;
    return current + delta;
}

void GameBridge::PrepareMap(QQmlPropertyMap &view, const QStringList &keys)
{
    QVariantHash values;
    for (const auto &key : keys)
        values.insert(key, QVariant(false));
    view.insert(values);
    for (const auto &key : keys)
        view.clear(key);
    view.freeze();
}

int GameBridge::UpdateMap(QQmlPropertyMap &view, const QVariantMap &values, const QStringList &keys)
{
    QVariantHash delta;
    for (const auto &name : keys)
    {
        const QVariant value = values.value(name);
        if (view.value(name) != value)
            delta.insert(name, value);
    }
    if (!delta.isEmpty())
        view.insert(delta);
    return static_cast<int>(delta.size());
}

int GameBridge::CueFallback(int cue)
{
    if (cue < AudioDirector::OriginalCount)
        return cue;
    if (cue < AudioDirector::SwingTwo)
        return 12;
    if (cue < AudioDirector::Metal)
        return 0;
    if (cue < AudioDirector::EnemyBlade)
        return 13;
    if (cue == AudioDirector::EnemyBlade || cue == AudioDirector::Beast)
        return 0;
    if (cue == AudioDirector::Cast || cue == AudioDirector::Heavy ||
        cue == AudioDirector::RoyalBlades || cue == AudioDirector::RoyalCombo)
        return 21;
    if (cue == AudioDirector::EnemyDeath)
        return 15;
    return 13;
}

QString GameBridge::SelectSound(const QString &root, const QString &name)
{
    const QString original = root + name + ".wav";
    const QString enhanced = QDir::currentPath() + "/assets/audio137/" + name + ".wav";
    if (!QFile::exists(enhanced))
        return original;

    const struct
    {
        const char *name;
        const char *sha;
    } defaults[] = {
        {"swing", "0480e9015f90e956fbd0dcc1963c3f5d32527108c83aeb17bcbb837b94adc1b8"},
        {"spin", "cc3483e9d433344896898d2b76eecb7883113426bb2fa97d1fe961aa12bedc8c"},
        {"crescent", "ba786772907cc15fb4a7bf50a5693d13a0057c039e56e45a01e63867f73cd512"},
        {"pierce", "eeab2e75e914d284fecf2b4eeb01ab59edacf2d435fcb6a0e1550286a4482362"},
        {"launcher", "146bd9c3e6069de83b0487a181b3f295fb23bcecff3181be03e52df8ea11b853"},
        {"guard", "e8de1cc24bf7b3dc583226d236a2e95bd46dd44ef75c79c3280e5328ca655131"},
        {"parry", "a53bcf7b3f8a253a51c255a8a999a094b80fd79824dfd97b61d504a695817bfa"},
        {"counter", "4071b2cc33e1e8b0d7498ced5ed34b07b88271f5ee171f5e8f0b08e5c5126558"},
        {"hit", "e1fb4cca15f0fe0f90987c33557b97bb5cdbf65d8b0c942b72d529baa81830dc"},
        {"step", "07891826ce6b1baad9028cbb3a665a5e15ea4c41780b809629ac495a14348f42"},
        {"boss", "60fae408b426e2fda8439341052abcd21cf84b2cd60803b487237821ff07b952"},
    };
    for (const auto &entry : defaults)
    {
        if (name != QString::fromLatin1(entry.name))
            continue;
        QFile file(original);
        if (!file.exists())
            return enhanced;
        if (file.open(QIODevice::ReadOnly) &&
            QCryptographicHash::hash(file.readAll(), QCryptographicHash::Sha256).toHex() ==
                QByteArray(entry.sha))
            return enhanced;
        break;
    }
    return original;
}
