#include "Battle.h"
#include <cassert>
#include <cstring>
#include <iostream>

using namespace std;

static bool Has(const Inventory &inv, const char *name)
{
    char buf[1024];
    for (int i = 0; i < inv.GetCount(); ++i)
    {
        inv.Describe(i, buf, sizeof buf);
        if (std::strstr(buf, name))
            return true;
    }
    return false;
}
int main(int argc, char **argv)
{
    assert(argc == 4);
    float x;
    {
        Battle b;
        assert(b.LoadProgress(*(argv + 1), x));
        assert(b.GetLevelNumber() == 1 && b.GetEnemyCount() == 10 && b.GetAliveCount() == 10);
        assert(b.GetInventory().GetCount() == 4);
        assert(!Has(b.GetInventory(), "Emberfang"));
    }
    {
        Battle b;
        assert(b.LoadProgress(*(argv + 2), x));
        assert(b.GetAliveCount() == 0 && b.IsRegionCleared(1));
        assert(Has(b.GetInventory(), "Emberfang"));
        assert(b.NextLevel());
        assert(b.GetEnemyCount() == 10 && b.GetAliveCount() == 10);
    }
    {
        Battle b;
        assert(b.LoadProgress(*(argv + 3), x));
        assert(b.GetLevelNumber() == 2 && b.IsRegionCleared(1) && b.GetAliveCount() == 10);
        assert(Has(b.GetInventory(), "Emberfang"));
        assert(b.SaveProgress("/tmp/mh126_migrated.txt", 100));
        Battle c;
        assert(c.LoadProgress("/tmp/mh126_migrated.txt", x));
        assert(c.IsRegionCleared(1) && Has(c.GetInventory(), "Emberfang"));
    }
    std::cout << "12.4 save migration: active, cleared, inactive region, dynamic potion and resave "
                 "PASS\n";
}
