#include "AudioDirector.h"

using namespace std;

int AudioDirector::Step(int surface)
{
    if (surface < 0 || surface > 3)
        surface = 0;
    const unsigned v = (*(steps + surface))++;
    return Stone + surface * 3 + int(v % 3);
}

int AudioDirector::Hit(int material)
{
    if (material < 0 || material > 2)
        material = 0;
    return Metal + material * 2 + int((*(hits + material))++ % 2);
}

float AudioDirector::CueGain(int i)
{
    if (i == 12 || (i >= Stone && i < SwingTwo))
        return .09f;
    if (i >= 24 && i < OriginalCount)
        return .50f;
    if (i >= EnemyBlade && i <= Heavy)
        return .46f;
    if (i == EnemyDeath || i == Break)
        return .46f;
    if (i == RoyalBlades || i == RoyalCombo)
        return .65f;
    return .72f;
}

void AudioDirector::Advance(float dt, bool gameplay, int region, int threat, int phase,
                            float volume)
{
    if (!(dt > 0))
        return;
    if (dt > .1f)
        dt = .1f;
    if (region != lastRegion || !gameplay)
        hold = 0;
    lastRegion = region;
    if (gameplay && region >= 1 && region <= 4)
    {
        if (threat > 0)
        {
            hold = 2.0f;
            intensity = threat;
        }
        else
        {
            hold -= dt;
            if (hold < 0)
                hold = 0;
        }
    }
    const int desired = gameplay && hold > 0 && volume > 0 && region >= 1 && region <= 4
                            ? (region == 4 && phase == 2 ? 4 : region - 1)
                            : -1;
    const float strength = desired == 4 ? .49f : intensity > 1 ? .40f : .29f;
    const float goal = active == desired && desired >= 0 ? strength * volume : 0.f;
    const float speed = (goal > gain ? .65f : 1.0f) * dt;
    if (gain < goal)
        gain = goal - gain < speed ? goal : gain + speed;
    else if (gain > goal)
        gain = gain - goal < speed ? goal : gain - speed;
    if (gain <= .00001f && active != desired)
    {
        gain = 0;
        active = desired;
    }
}

int AudioDirector::ActiveLayer() const
{
    return active;
}

float AudioDirector::Gain() const
{
    return gain;
}
