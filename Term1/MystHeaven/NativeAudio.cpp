#include "NativeAudio.h"
#ifdef Q_OS_WIN
#include <QFile>
#include <QtEndian>
#include <cstring>

using namespace std;

void NativeAudio::Clip::Clear()
{
    if (voice)
    {
        voice->DestroyVoice();
        voice = nullptr;
    }
    pcm.clear();
}

void NativeAudio::Clip::Stop()
{
    if (voice)
    {
        voice->Stop();
        voice->FlushSourceBuffers();
    }
}

void NativeAudio::Clip::Volume(float v)
{
    if (voice)
        voice->SetVolume(v);
}

bool NativeAudio::Clip::Playing() const
{
    if (!voice)
        return false;
    XAUDIO2_VOICE_STATE state{};
    voice->GetState(&state, XAUDIO2_VOICE_NOSAMPLESPLAYED);
    return state.BuffersQueued != 0;
}

void NativeAudio::Clip::Play(bool loop)
{
    if (!voice || pcm.isEmpty())
        return;
    Stop();
    XAUDIO2_BUFFER b{};
    b.Flags = XAUDIO2_END_OF_STREAM;
    b.AudioBytes = static_cast<UINT32>(pcm.size());
    b.pAudioData = reinterpret_cast<const BYTE *>(pcm.constData());
    b.LoopCount = loop ? XAUDIO2_LOOP_INFINITE : 0;
    if (SUCCEEDED(voice->SubmitSourceBuffer(&b)))
        voice->Start();
}
bool NativeAudio::Load(Clip &clip, const QString &path)
{
    clip.Clear();
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly) || f.size() > 64 * 1024 * 1024)
        return false;
    const QByteArray bytes = f.readAll();
    if (bytes.size() < 12 || bytes.mid(0, 4) != "RIFF" || bytes.mid(8, 4) != "WAVE")
        return false;
    WAVEFORMATEX format{};
    qsizetype dataStart = 0, dataSize = 0;
    bool formatReady = false;
    for (qsizetype pos = 12; pos + 8 <= bytes.size();)
    {
        const auto *raw = reinterpret_cast<const uchar *>(bytes.constData() + pos);
        const quint32 size = qFromLittleEndian<quint32>(raw + 4);
        pos += 8;
        if (size > static_cast<quint64>(bytes.size() - pos))
            return false;
        const auto *chunk = reinterpret_cast<const uchar *>(bytes.constData() + pos);
        if (!std::memcmp(raw, "fmt ", 4) && size >= 16)
        {
            format.wFormatTag = qFromLittleEndian<quint16>(chunk);
            format.nChannels = qFromLittleEndian<quint16>(chunk + 2);
            format.nSamplesPerSec = qFromLittleEndian<quint32>(chunk + 4);
            format.nAvgBytesPerSec = qFromLittleEndian<quint32>(chunk + 8);
            format.nBlockAlign = qFromLittleEndian<quint16>(chunk + 12);
            format.wBitsPerSample = qFromLittleEndian<quint16>(chunk + 14);
            if (format.wFormatTag == WAVE_FORMAT_EXTENSIBLE && size >= 40 &&
                qFromLittleEndian<quint32>(chunk + 24) == 1)
                format.wFormatTag = WAVE_FORMAT_PCM;
            formatReady = true;
        }
        else if (!std::memcmp(raw, "data", 4))
        {
            dataStart = pos;
            dataSize = size;
        }
        pos += size + (size & 1u);
    }
    if (!formatReady || format.wFormatTag != WAVE_FORMAT_PCM || format.nChannels < 1 ||
        format.nChannels > 2 || format.wBitsPerSample != 16 || format.nSamplesPerSec < 8000 ||
        format.nSamplesPerSec > 192000 || format.nBlockAlign != format.nChannels * 2 ||
        format.nAvgBytesPerSec != format.nSamplesPerSec * format.nBlockAlign || dataSize <= 0 ||
        dataSize % format.nBlockAlign)
        return false;
    clip.pcm = bytes.mid(dataStart, dataSize);
    if (FAILED(engine->CreateSourceVoice(&clip.voice, &format)))
    {
        clip.Clear();
        return false;
    }
    return true;
}

NativeAudio::~NativeAudio()
{
    for (auto &a : effects)
        a.Clear();
    for (auto &a : ambient)
        a.Clear();
    for (auto &a : layers)
        a.Clear();
    musicClip.Clear();
    if (master)
        master->DestroyVoice();
    if (engine)
        engine->Release();
    if (module)
        FreeLibrary(module);
    if (ownsCom)
        CoUninitialize();
}

bool NativeAudio::Start()
{
    const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ownsCom = SUCCEEDED(com);
    if (FAILED(com) && com != RPC_E_CHANGED_MODE)
        return false;
    module = LoadLibraryExW(L"xaudio2_9.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module)
        return false;
    using Create = HRESULT(WINAPI *)(IXAudio2 **, UINT32, XAUDIO2_PROCESSOR);
    const auto create = reinterpret_cast<Create>(GetProcAddress(module, "XAudio2Create"));
    return create && SUCCEEDED(create(&engine, 0, XAUDIO2_DEFAULT_PROCESSOR)) &&
           SUCCEEDED(engine->CreateMasteringVoice(&master));
}

bool NativeAudio::LoadEffect(int i, const QString &path)
{
    return Load((*(effects + i)), path);
}

bool NativeAudio::LoadAmbient(int i, const QString &path)
{
    return Load((*(ambient + i)), path);
}

void NativeAudio::SetEffectVolume(int i, float v)
{
    (*(effects + i)).Volume(v);
    if (v <= 0)
        (*(effects + i)).Stop();
}

void NativeAudio::SetAmbientVolume(int i, float v)
{
    (*(ambient + i)).Volume(v);
}

void NativeAudio::StopAmbient(int i)
{
    (*(ambient + i)).Stop();
}

void NativeAudio::PlayAmbient(int i)
{
    if (!(*(ambient + i)).Playing())
        (*(ambient + i)).Play(true);
}

bool NativeAudio::PlayEffect(int i)
{
    if (!(*(effects + i)).voice)
        return false;
    (*(effects + i)).Play(false);
    return true;
}

void NativeAudio::StopEffect(int i)
{
    (*(effects + i)).Stop();
}

bool NativeAudio::LoadLayer(int i, const QString &path)
{
    return Load((*(layers + i)), path);
}

void NativeAudio::StartLayer(int i)
{
    (*(layers + i)).Volume(0);
    (*(layers + i)).Play(true);
}

void NativeAudio::StopLayer(int i)
{
    (*(layers + i)).Stop();
}

void NativeAudio::LayerVolume(int i, float v)
{
    (*(layers + i)).Volume(v);
}

void NativeAudio::MusicVolume(float v)
{
    musicClip.Volume(v);
}

bool NativeAudio::SetMusic(const QString &path, float v)
{
    if (!Load(musicClip, path))
        return false;
    musicClip.Volume(v);
    musicClip.Play(true);
    return true;
}
#endif
