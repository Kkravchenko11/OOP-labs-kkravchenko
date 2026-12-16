#ifndef MYSTHEAVEN_AUDIO_DIRECTOR_H_INCLUDED
#define MYSTHEAVEN_AUDIO_DIRECTOR_H_INCLUDED
#include <cstddef>

using namespace std;

class AudioDirector
{
  public:
    enum Cue
    {
        OriginalCount = 29,
        Stone = 29,
        Wood = 32,
        Soil = 35,
        Water = 38,
        SwingTwo = 41,
        SwingThree = 42,
        Metal = 43,
        Flesh = 45,
        Magic = 47,
        EnemyBlade = 49,
        Beast = 50,
        Cast = 51,
        Heavy = 52,
        EnemyDeath = 53,
        Break = 54,
        RoyalBlades = 55,
        RoyalCombo = 56,
        Count = 57,
        LayerCount = 5
    };
    int Step(int surface);
    int Hit(int material);
    static float CueGain(int i);
    void Advance(float dt, bool gameplay, int region, int threat, int phase, float volume);
    int ActiveLayer() const;
    float Gain() const;

  private:
    unsigned steps[4]{}, hits[3]{};
    int active = -1, lastRegion = 0, intensity = 0;
    float hold = 0, gain = 0;
};
#endif
