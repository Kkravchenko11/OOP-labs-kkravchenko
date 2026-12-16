#include "Battle.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <fstream>
#include <cstdio>

using namespace std;

static void King(Battle &b)
{
    assert(b.Load("data/mystheaven.txt"));
    while (b.GetLevelNumber() < 4)
    {
        for (int i = 0; i < b.GetEnemyCount(); ++i)
            const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
        assert(b.NextLevel());
    }
}
static int Find(const Inventory &inv, const char *name)
{
    char buf[1024];
    for (int i = 0; i < inv.GetCount(); ++i)
    {
        inv.Describe(i, buf, sizeof buf);
        if (std::strstr(buf, name))
            return i;
    }
    return -1;
}
int main(int argc, char **argv)
{
    for (int d = 0; d < 3; ++d)
    {
        Battle b;
        b.SetDifficulty(d);
        King(b);
        assert(b.GetEnemyMaxHealth(0) == 1000 * (d == 0 ? 80 : d == 2 ? 125 : 100) / 100);
        auto *w = const_cast<Warrior *>(b.GetPlayer());
        assert(w->GetWeaponPower() == 17);
        w->SetExceed(3);
        assert(w->Strike() == 29);
        w->SetStamina(w->GetMaxStamina());
        const_cast<Inventory &>(b.GetInventory()).Grant(3, 8);
        assert(b.UseItem(Find(b.GetInventory(), "Bloodthorn sword")));
        assert(w->GetWeaponPower() == 28);
        w->SetExceed(3);
        assert(w->Strike() == 49);
        w->SetStamina(w->GetMaxStamina());
        const_cast<Enemy *>(b.GetEnemy())->SetHealth(b.GetEnemyMaxHealth(0) * 2 / 5);
        assert(b.GetBossPhase() == 2);
        assert(b.SaveProgress("balance156_save.txt", 100));
        Battle c;
        float x;
        assert(c.LoadProgress("balance156_save.txt", x));
        assert(c.GetBossPhase() == 2 && c.GetEnemy()->GetHealth() == b.GetEnemy()->GetHealth() &&
               c.GetPlayer()->GetWeaponPower() == 28);
        std::remove("balance156_save.txt");
    }
    if (argc == 4)
    {
        float x;
        Battle a;
        assert(a.LoadProgress(*(argv + 1), x));
        assert(a.GetLevelNumber() == 4 && a.GetEnemy()->GetHealth() == 800 &&
               a.GetEnemyMaxHealth(0) == 800);
        Battle b;
        assert(b.LoadProgress(*(argv + 2), x));
        assert(b.GetEnemy()->GetHealth() == 400 && b.GetBossPhase() == 1);
        assert(b.GetPlayer()->GetMaxHealth() == 140 && b.GetPlayer()->GetHealth() == 140 &&
               b.GetPlayer()->GetWeaponPower() == 28);
        Battle c;
        assert(c.LoadProgress(*(argv + 3), x));
        assert(c.GetLevelNumber() == 3 && c.TravelTo(4) && c.GetEnemy()->GetHealth() == 400);
    }
    std::cout << "Balance, Exceed, three difficulties, current and legacy saves PASS\n";
}
