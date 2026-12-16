#include "Battle.h"
#include "GameSettings.h"
#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>

using namespace std;

int main()
{
    const char *settingsPath = "mh149_settings.txt";
    const char *blockedPath = "mh149_settings.txt.tmp";
    std::filesystem::remove_all(blockedPath);
    GameSettings first;
    first.Cycle(7, -1);
    assert(first.Save(settingsPath));
    GameSettings changed;
    changed.Cycle(7, 1);
    assert(std::filesystem::create_directory(blockedPath));
    assert(!changed.Save(settingsPath));
    GameSettings loaded;
    assert(loaded.Load(settingsPath) && loaded.GetMusicVolume() == 65);
    std::filesystem::remove(blockedPath);
    assert(changed.Save(settingsPath));
    assert(loaded.Load(settingsPath) && loaded.GetMusicVolume() == 75);
    {
        std::ofstream bad(settingsPath);
        bad << "99 99";
    }
    assert(!loaded.Load(settingsPath) && loaded.GetMusicVolume() == 75);
    std::remove(settingsPath);
    Battle original;
    assert(original.Load("data/mystheaven.txt"));
    assert(original.SaveProgress("mh149_valid.txt", 100));
    {
        std::ofstream bad("mh149_bad.txt");
        bad << "MYSTHEAVEN_SAVE_1\n1 1 100 100 0 0\n0";
    }
    Battle recovered;
    float x = 0;
    assert(!recovered.LoadProgress("mh149_bad.txt", x));
    assert(recovered.LoadProgress("mh149_valid.txt", x));
    assert(recovered.GetPlayer() && recovered.GetPlayer()->IsAlive() &&
           recovered.GetEnemyCount() == 10 && x == 100);
    std::remove("mh149_valid.txt");
    std::remove("mh149_bad.txt");
    std::cout << "Atomic settings replacement, failed writes, invalid settings and retry after "
                 "corrupt save PASS\n";
}
