#include "WorldMap.h"
#include <cstddef>

using namespace std;

float WorldMap::Width(int level)
{
    return level == 4 ? 3000.0f : 6000.0f + (level - 1) * 1000.0f;
}
// QT.16.6.3: continuous ground; retain GapX as an anchor for existing raised platforms.
int WorldMap::GapCount(int /*level*/)
{
    return 0;
}
float WorldMap::GapX(int level, int index)
{
    return 1250.0f + index * (Width(level) - 1800.0f) / 3;
}
float WorldMap::GapWidth()
{
    return 105;
}
bool WorldMap::IsGap(int level, float x)
{
    for (int i = 0; i < GapCount(level); ++i)
        if (x > GapX(level, i) && x < GapX(level, i) + GapWidth())
            return true;
    return false;
}
int WorldMap::PlatformCount(int level)
{
    return level == 4 ? 0 : 18;
}
const WorldMap::Terrace *WorldMap::Gallery(int level)
{
    static const Terrace streets[6] = {{-200, 410, 190}, {-65, 330, 220}, {75, 250, 230},
                                       {215, 170, 210},  {355, 90, 210},  {515, 170, 240}};
    static const Terrace cloister[6] = {{-230, 410, 230}, {-65, 330, 270}, {100, 250, 250},
                                        {270, 170, 270},  {440, 90, 250},  {615, 170, 235}};
    static const Terrace canopy[6] = {{-210, 410, 200}, {-85, 330, 200}, {45, 250, 270},
                                      {230, 170, 220},  {370, 90, 230},  {535, 170, 260}};
    return level == 2 ? cloister : level == 3 ? canopy : streets;
}
float WorldMap::PlatformX(int level, int index)
{
    if (index < 0 || index >= PlatformCount(level))
        return 0;
    if (index < 6)
    {
        const int gap = index / 2;
        return GapX(level, gap) + (index % 2 == 0 ? -60.0f : -350.0f);
    }
    const int group = (index - 6) / 6, step = (index - 6) % 6;
    const float anchor =
        group == 0 ? (level == 1 ? 1750.0f : Width(level) * 0.25f) : Width(level) * 0.58f;
    return anchor + (Gallery(level) + step)->offset;
}
float WorldMap::PlatformY(int index)
{
    return index < 6 ? (index % 2 ? 385.0f : 425.0f) : (Gallery(1) + (index - 6) % 6)->height;
}
float WorldMap::PlatformWidth()
{
    return 165;
}
float WorldMap::PlatformWidth(int level, int index)
{
    if (index < 0 || index >= PlatformCount(level))
        return 0;
    if (index < 6)
        return index % 2 ? (level == 2 ? 240.0f : 190.0f) : (level == 3 ? 250.0f : 225.0f);
    return (Gallery(level) + (index - 6) % 6)->width;
}
int WorldMap::PlatformStyle(int level, int index)
{
    if (level == 2)
        return 0;
    if (level == 3)
        return index % 2 == 0 || index >= 6 ? 2 : 0;
    return index % 2 == 0 || index >= 6 ? 1 : 0;
}
int WorldMap::EnemyPlatform(int level, int index)
{
    return level < 4 ? (index == 4 ? 7 : index == 7 ? 13 : -1) : -1;
}
float WorldMap::EnemyFeet(int level, int index)
{
    const int p = EnemyPlatform(level, index);
    return p >= 0 ? PlatformY(p) : 500;
}
float WorldMap::ConstrainEnemyX(int level, int index, float x)
{
    const int p = EnemyPlatform(level, index);
    if (p >= 0)
    {
        const float left = PlatformX(level, p) + 12,
                    right = PlatformX(level, p) + PlatformWidth(level, p) - 52;
        return x < left ? left : x > right ? right : x;
    }
    const float limit = Width(level) - 40;
    if (x < 0)
        x = 0;
    if (x > limit)
        x = limit;
    for (int i = 0; i < GapCount(level); ++i)
    {
        const float left = GapX(level, i), right = left + GapWidth(), center = x + 20;
        if (center > left && center < right)
            return center - left < right - center ? left - 20 : right - 20;
    }
    return x;
}
float WorldMap::CheckpointX(int level, int index)
{
    float x = index == 0 ? 180.0f : (level == 4 ? 650.0f : Width(level) * 0.50f);
    while (IsGap(level, x))
        x += 20;
    return x;
}
float WorldMap::EnemyX(int level, int index)
{
    if (level == 4)
        return 1500;
    int p = EnemyPlatform(level, index);
    if (p >= 0)
        return PlatformX(level, p) + PlatformWidth(level, p) * 0.5f - 20;
    float x = index == 8   ? Width(level) - 1150
              : index == 9 ? Width(level) - 310
                           : 700 + index * (Width(level) - 1400) / 7;
    while (IsGap(level, x + 20))
        x += 120;
    return x;
}

int WorldMap::GateCount(int level)
{
    return level == 4 ? 1 : level == 3 ? 3 : 2;
}
int WorldMap::GateTarget(int level, int index)
{
    if (index < 0 || index >= GateCount(level))
        return 0;
    if (level == 1)
        return index == 0 ? 2 : 3;
    if (level == 2)
        return index == 0 ? 1 : 3;
    if (level == 3)
        return index == 0 ? 1 : index == 1 ? 2 : 4;
    return level == 4 ? 3 : 0;
}
float WorldMap::GateX(int level, int index)
{
    if (level == 1 && index == 0)
        return Width(level) - 100;
    if (level == 2 && index == 1)
        return Width(level) - 100;
    if (level == 3 && index == 2)
        return Width(level) - 100;
    if ((level == 1 && index == 1) || (level == 3 && index == 1))
    {
        float x = Width(level) * 0.72f;
        while (IsGap(level, x) || IsGap(level, x + 40) || IsGap(level, x - 40))
            x += 50;
        return x;
    }
    return 65;
}
float WorldMap::ArrivalX(int from, int to)
{
    for (int i = 0; i < GateCount(to); ++i)
        if (GateTarget(to, i) == from)
        {
            float x = GateX(to, i);
            float arrival = x > Width(to) - 250 ? x - 135 : x < 200 ? x + 220 : x - 145;

            for (int attempt = 0; attempt < 30; ++attempt)
            {
                if (arrival >= 0 && arrival <= Width(to) - 40 && !IsGap(to, arrival + 20))
                    return arrival;
                arrival -= 20;
            }
            return 100;
        }
    return 100;
}

int WorldMap::SecretCount(int level)
{
    return level >= 1 && level <= 3 ? 2 : 0;
}
float WorldMap::SecretX(int level, int index)
{
    return PlatformX(level, index == 0 ? 10 : 16) +
           PlatformWidth(level, index == 0 ? 10 : 16) * 0.5f;
}
float WorldMap::SecretFeet(int index)
{
    return PlatformY(index == 0 ? 10 : 16);
}
