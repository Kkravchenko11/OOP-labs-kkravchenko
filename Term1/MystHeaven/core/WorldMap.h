#ifndef MYSTHEAVEN_WORLDMAP_H_INCLUDED
#define MYSTHEAVEN_WORLDMAP_H_INCLUDED
#include <cstddef>

using namespace std;

class WorldMap
{
    struct Terrace
    {
        float offset, height, width;
    };
    static const Terrace *Gallery(int level);

  public:
    static float Width(int level);
    static int SecretCount(int level);
    static float SecretX(int level, int index);
    static float SecretFeet(int index);
    static int GapCount(int level);
    static float GapX(int level, int index);
    static float GapWidth();
    static bool IsGap(int level, float x);
    static int PlatformCount(int level);
    static float PlatformX(int level, int index);
    static float PlatformY(int index);
    static float PlatformWidth();
    static float PlatformWidth(int level, int index);
    static int PlatformStyle(int level, int index);
    static int EnemyPlatform(int level, int index);
    static float EnemyFeet(int level, int index);
    static float ConstrainEnemyX(int level, int index, float x);
    static float CheckpointX(int level, int index);
    static float EnemyX(int level, int index);
    static int GateCount(int level);
    static int GateTarget(int level, int index);
    static float GateX(int level, int index);
    static float ArrivalX(int from, int to);
};

#endif
