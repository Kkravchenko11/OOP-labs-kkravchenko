#pragma once
class WorldMap {
public:
    static float Width(int level);
    static int GapCount(int level);
    static float GapX(int level,int index);
    static float GapWidth();
    static bool IsGap(int level,float x);
    static int PlatformCount(int level);
    static float PlatformX(int level,int index);
    static float PlatformY(int index);
    static float PlatformWidth();
    static float CheckpointX(int level,int index);
    static float EnemyX(int level,int index);
};
