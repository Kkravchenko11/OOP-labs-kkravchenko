#ifndef MYSTHEAVEN_GAMESETTINGS_H_INCLUDED
#define MYSTHEAVEN_GAMESETTINGS_H_INCLUDED
#include <cstddef>

using namespace std;

class GameSettings
{
  public:
    GameSettings();
    bool Load(const char *path);
    bool Save(const char *path) const;
    void Cycle(int row, int direction);
    int GetDifficulty() const;
    int GetWidth() const;
    int GetHeight() const;
    int GetMode() const;
    int GetFpsLimit() const;
    bool ShowsFps() const;
    bool ShowsEffects() const;
    bool UsesShake() const;
    int GetMusicVolume() const;
    int GetEffectsVolume() const;

  private:
    int difficulty, resolution, mode, fps, counter, effects, shake, musicVolume, effectsVolume;
};

#endif
