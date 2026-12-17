#ifndef MH_NATIVEAUDIO_H
#define MH_NATIVEAUDIO_H
#include <QtGlobal>
#ifdef Q_OS_WIN
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmreg.h>
#include <xaudio2.h>
#include <objbase.h>
#endif

#include <QByteArray>
#include <QString>
#include "AudioDirector.h"

using namespace std;

class NativeAudio
{
    struct Clip
    {
        QByteArray pcm;
        IXAudio2SourceVoice *voice = nullptr;
        void Clear();
        void Stop();
        void Volume(float v);
        bool Playing() const;
        void Play(bool loop);
    };
    HMODULE module = nullptr;
    IXAudio2 *engine = nullptr;
    IXAudio2MasteringVoice *master = nullptr;
    bool ownsCom = false;
    Clip effects[AudioDirector::Count], ambient[4], layers[AudioDirector::LayerCount], musicClip;
    bool Load(Clip &clip, const QString &path);

  public:
    ~NativeAudio();
    bool Start();
    bool LoadEffect(int i, const QString &path);
    bool LoadAmbient(int i, const QString &path);
    void SetEffectVolume(int i, float v);
    void SetAmbientVolume(int i, float v);
    void StopAmbient(int i);
    void PlayAmbient(int i);
    bool PlayEffect(int i);
    void StopEffect(int i);
    bool LoadLayer(int i, const QString &path);
    void StartLayer(int i);
    void StopLayer(int i);
    void LayerVolume(int i, float v);
    void MusicVolume(float v);
    bool SetMusic(const QString &path, float v);
};
#endif
#endif
