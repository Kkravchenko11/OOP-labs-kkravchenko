#include "GameSettings.h"
#include <fstream>
#include <cstdio>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

using namespace std;

#endif
GameSettings::GameSettings()
    : difficulty(1), resolution(2), mode(0), fps(1), counter(1), effects(1), shake(1),
      musicVolume(70), effectsVolume(85)
{
}
bool GameSettings::Load(const char *path)
{
    std::ifstream in(path);
    int d, r, m, f, c;
    if (!(in >> d >> r >> m >> f >> c) || d < 0 || d > 2 || r < 0 || r > 4 || m < 0 || m > 1 ||
        f < 0 || f > 1 || c < 0 || c > 1)
        return false;
    int p = 1, s = 1;
    in >> std::ws;
    if (!in.eof() && (!(in >> p >> s) || p < 0 || p > 1 || s < 0 || s > 1))
        return false;
    int mv = 70, ev = 85;
    in >> std::ws;
    if (!in.eof() && (!(in >> mv >> ev) || mv < 0 || mv > 100 || ev < 0 || ev > 100))
        return false;
    musicVolume = mv;
    effectsVolume = ev;
    difficulty = d;
    resolution = r;
    mode = m;
    fps = f;
    counter = c;
    effects = p;
    shake = s;
    return true;
}
bool GameSettings::Save(const char *path) const
{
    if (!path || !*path)
        return false;
    char temp[512];
    const int written = std::snprintf(temp, sizeof(temp), "%s.tmp", path);
    if (written < 0 || written >= static_cast<int>(sizeof(temp)))
        return false;
    std::ofstream out(temp);
    if (!out)
        return false;
    out << difficulty << ' ' << resolution << ' ' << mode << ' ' << fps << ' ' << counter << ' '
        << effects << ' ' << shake << ' ' << musicVolume << ' ' << effectsVolume << '\n';
    out.close();
    if (!out)
    {
        std::remove(temp);
        return false;
    }
#ifdef _WIN32
    if (!MoveFileExA(temp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        std::remove(temp);
        return false;
    }
#else
    if (std::rename(temp, path) != 0)
    {
        std::remove(temp);
        return false;
    }
#endif
    return true;
}
void GameSettings::Cycle(int row, int direction)
{
    int step = direction < 0 ? -1 : 1;
    switch (row)
    {
    case 0:
        difficulty = (difficulty + 3 + step) % 3;
        break;
    case 1:
        resolution = (resolution + 5 + step) % 5;
        break;
    case 2:
        mode = (mode + 2 + step) % 2;
        break;
    case 3:
        fps = (fps + 2 + step) % 2;
        break;
    case 4:
        counter = (counter + 2 + step) % 2;
        break;
    case 5:
        effects = (effects + 2 + step) % 2;
        break;
    case 6:
        shake = (shake + 2 + step) % 2;
        break;
    case 7:
        musicVolume = musicVolume + step * 5;
        if (musicVolume > 100)
            musicVolume = 0;
        if (musicVolume < 0)
            musicVolume = 100;
        break;
    case 8:
        effectsVolume = effectsVolume + step * 5;
        if (effectsVolume > 100)
            effectsVolume = 0;
        if (effectsVolume < 0)
            effectsVolume = 100;
        break;
    }
}
int GameSettings::GetDifficulty() const
{
    return difficulty;
}
int GameSettings::GetWidth() const
{
    const int widths[] = {1280, 1600, 1920, 2560, 3840};
    return *(widths + resolution);
}
int GameSettings::GetHeight() const
{
    const int heights[] = {720, 900, 1080, 1440, 2160};
    return *(heights + resolution);
}
int GameSettings::GetMode() const
{
    return mode;
}
int GameSettings::GetFpsLimit() const
{
    return fps ? 60 : 30;
}
bool GameSettings::ShowsFps() const
{
    return counter != 0;
}

bool GameSettings::ShowsEffects() const
{
    return effects != 0;
}
bool GameSettings::UsesShake() const
{
    return shake != 0;
}

int GameSettings::GetMusicVolume() const
{
    return musicVolume;
}
int GameSettings::GetEffectsVolume() const
{
    return effectsVolume;
}
