#include "Battle.h"
#include "Inventory.h"
#include "WorldMap.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <sstream>
#include <cstdio>

using namespace std;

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
static void Fight(Battle &b, int i)
{

    Warrior *w = const_cast<Warrior *>(b.GetPlayer());
    for (int k = 0; k < 30 && b.GetEnemy(i)->IsAlive(); ++k)
    {
        w->SetHealth(w->GetMaxHealth());
        w->SetStamina(w->GetMaxStamina());
        PlayerMovement p(b.GetEnemyX(i) - 36, 500, 40, 60);
        p.SetLevel(b.GetLevelNumber());
        b.Attack(p, true);
        for (int tick = 0; tick < 40; ++tick)
            b.Update(1.f / 60, p);
    }
    assert(b.GetEnemy(i)->GetHealth() == 0);
    w->SetHealth(w->GetMaxHealth());
}
int main()
{
    for (int difficulty = 0; difficulty < 3; ++difficulty)
    {
        Battle b;
        b.SetDifficulty(difficulty);
        assert(b.Load("data/mystheaven.txt"));
        assert(b.GetEnemyCount() == 10 && b.GetEnemyRank(8) == 1 && b.GetEnemyRank(9) == 2);
        assert(b.GetEnemyMaxHealth(9) == 150 *
                                             (difficulty == 0   ? 80
                                              : difficulty == 2 ? 125
                                                                : 100) /
                                             100);
    }
    Battle b;
    assert(b.Load("data/mystheaven.txt"));
    auto *w = const_cast<Warrior *>(b.GetPlayer());
    PlayerMovement p(b.GetEnemyX(9) - 36, 500, 40, 60);
    assert(b.Launch(p, true));
    for (int tick = 0; tick < 20; ++tick)
        b.Update(1.f / 60, p);
    assert(b.GetEnemyLift(9) == 0);
    assert(b.GetEnemy(9)->GetHealth() < 150);
    Fight(b, 8);
    assert(b.GetXP() == 50);
    int armor = Find(b.GetInventory(), "Ashguard armor");
    assert(armor >= 0 && b.UseItem(armor));
    assert(b.GetInventory().ReduceDamage(100, DAMAGE_PHYSICAL) == 88 &&
           b.GetInventory().GetPoisonResistance() == 10);
    Fight(b, 9);
    assert(b.GetXP() == 125);
    int sword = Find(b.GetInventory(), "Emberfang sword");
    assert(sword >= 0 && b.UseItem(sword));
    assert(w->GetWeaponPower() == 24 && b.GetInventory().ModifyDamage(24, 3, *w) == 27);
    assert(b.SaveProgress("/tmp/mh126_test_save.txt", 100));
    Battle c;
    float x;
    assert(c.LoadProgress("/tmp/mh126_test_save.txt", x));
    assert(c.GetXP() == 125 && c.GetEnemy(8)->GetHealth() == 0 && c.GetEnemy(9)->GetHealth() == 0);
    assert(c.GetPlayer()->GetWeaponPower() == 24);
    assert(c.GetInventory().GetPoisonResistance() == 10);
    c.Fall();
    assert(c.Respawn());
    assert(c.GetEnemy(9)->GetHealth() == 0 && c.GetPlayer()->GetWeaponPower() == 24);
    std::remove("/tmp/mh126_test_save.txt");
    Inventory inv;
    Warrior hero("MystHeaven", "Studio", 2026, "Assassin", 100, 100);
    assert(inv.Load("data/items.txt", hero));
    inv.Grant(2, 8);
    inv.Grant(2, 9);
    inv.Grant(3, 8);
    inv.Grant(3, 9);
    assert(inv.Use(Find(inv, "Sanctuary amulet"), hero));
    assert(inv.ReduceDamage(100, DAMAGE_MAGIC) == 86 &&
           inv.ReduceDamage(100, DAMAGE_PSYCHIC) == 86);
    assert(inv.Use(Find(inv, "Abyssal knight armor"), hero));
    assert(inv.GetPoisonResistance() == 20 && inv.ReduceDamage(100, DAMAGE_PHYSICAL) == 84);
    assert(inv.Use(Find(inv, "Bloodthorn sword"), hero));
    assert(hero.GetWeaponPower() == 28 && inv.ModifyDamage(28, 3, hero) == 32);
    assert(inv.Use(Find(inv, "Thornheart amulet"), hero));
    assert(hero.GetMaxHealth() == 112);
    hero.SetHealth(10);
    assert(inv.ModifyDamage(28, 1, hero) == 30);
    int count = inv.GetCount();
    inv.Grant(3, 9);
    assert(inv.GetCount() == count);
    std::cout << "ranked foes, launch immunity, kills and XP, 6 rewards, equipment stats, save and "
                 "respawn PASS\n";
}
