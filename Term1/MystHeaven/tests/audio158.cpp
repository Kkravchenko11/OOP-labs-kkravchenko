#include "../AudioDirector.h"
#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

void Advance(AudioDirector &d, int count, bool playing, int region, int threat, int phase,
             float volume)
{
    for (int i = 0; i < count; ++i)
        d.Advance(.032f, playing, region, threat, phase, volume);
}
int main()
{
    AudioDirector d;
    for (int m = 0; m < 4; ++m)
    {
        for (int i = 0; i < 6; ++i)
            assert(d.Step(m) == AudioDirector::Stone + m * 3 + i % 3);
    }
    for (int m = 0; m < 3; ++m)
    {
        for (int i = 0; i < 6; ++i)
            assert(d.Hit(m) == AudioDirector::Metal + m * 2 + i % 2);
    }
    for (int i = 0; i < AudioDirector::Count; ++i)
        assert(d.CueGain(i) > 0 && d.CueGain(i) <= 1);
    Advance(d, 30, true, 1, 0, 0, 1);
    assert(d.ActiveLayer() == -1 && d.Gain() == 0);
    Advance(d, 30, true, 1, 1, 0, 1);
    assert(d.ActiveLayer() == 0 && std::abs(d.Gain() - .29f) < .0001);
    Advance(d, 30, true, 1, 2, 0, 1);
    assert(std::abs(d.Gain() - .40f) < .0001);
    Advance(d, 40, true, 1, 0, 0, 1);
    assert(d.ActiveLayer() == 0);
    Advance(d, 70, true, 1, 0, 0, 1);
    assert(d.ActiveLayer() == -1 && d.Gain() == 0);
    Advance(d, 30, true, 4, 2, 1, 1);
    assert(d.ActiveLayer() == 3);
    Advance(d, 40, true, 4, 2, 2, 1);
    assert(d.ActiveLayer() == 4 && std::abs(d.Gain() - .49f) < .0001);
    Advance(d, 40, true, 4, 2, 2, .5f);
    assert(std::abs(d.Gain() - .245f) < .0001);
    Advance(d, 40, true, 4, 2, 2, 0);
    assert(d.ActiveLayer() == -1 && d.Gain() == 0);
    Advance(d, 40, true, 4, 2, 2, 1);
    assert(d.ActiveLayer() == 4);
    Advance(d, 30, false, 0, 0, 0, 1);
    assert(d.ActiveLayer() == -1 && d.Gain() == 0);
    Advance(d, 40, true, 2, 1, 0, 1);
    assert(d.ActiveLayer() == 1);
    Advance(d, 40, true, 3, 0, 0, 1);
    assert(d.ActiveLayer() == -1);
    Advance(d, 40, true, 3, 1, 0, 1);
    assert(d.ActiveLayer() == 2);
    std::cout << "Surface/impact variation, cue gains, combat hysteresis, region and phase "
                 "changes, volume, pause and mute PASS\n";
}
