#include "Battle.h"
#include "WorldMap.h"
#include <cassert>
#include <cstdio>

using namespace std;

int main()
{
    Battle b;
    assert(b.Load("data/mystheaven.txt"));
    float x = WorldMap::SecretX(1, 0), y = WorldMap::SecretFeet(0);
    int n = b.GetInventory().GetCount();
    assert(!b.Interact(x, 500));
    assert(b.Interact(x, y));
    assert(b.GetSecretsFound() == 1);
    assert(b.GetInventory().GetCount() == n + 2);
    assert(!b.Interact(x, y));
    assert(b.SaveProgress("secret_test.txt", 100));
    Battle c;
    float px;
    assert(c.LoadProgress("secret_test.txt", px));
    assert(c.GetSecretsFound() == 1);
    assert(!c.Interact(x, y));
    assert(c.Interact(WorldMap::SecretX(1, 1), WorldMap::SecretFeet(1)));
    assert(c.GetSecretsFound() == 2);
    for (int i = 0; i < c.GetEnemyCount(); ++i)
        const_cast<Enemy *>(c.GetEnemy(i))->SetHealth(0);
    assert(c.TravelTo(2));
    assert(c.GetSecretsFound() == 0);
    assert(c.Interact(WorldMap::SecretX(2, 0), WorldMap::SecretFeet(0)));
    assert(c.TravelTo(1));
    assert(c.GetSecretsFound() == 2);
    assert(c.SaveProgress("secret_test.txt", 100));
    Battle d;
    assert(d.LoadProgress("secret_test.txt", px));
    assert(d.GetSecretsFound() == 2);
    assert(d.TravelTo(2));
    assert(d.GetSecretsFound() == 1);
    std::remove("secret_test.txt");
}
