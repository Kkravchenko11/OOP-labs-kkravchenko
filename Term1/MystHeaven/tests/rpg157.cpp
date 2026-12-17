#include "Battle.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <cstdio>
#include <cstring>

using namespace std;

static Warrior &Hero(Battle &b)
{
    return *const_cast<Warrior *>(b.GetPlayer());
}
static int Find(const Inventory &i, int id)
{
    for (int n = 0; n < i.GetCount(); ++n)
    {
        Inventory::ItemInfo x;
        assert(i.GetItemInfo(n, x));
        if (x.id == id)
            return n;
    }
    return -1;
}
static void Equip(Battle &b, int id)
{
    int n = Find(b.GetInventory(), id);
    assert(n >= 0 && b.UseItem(n));
}
static void Step(Battle &b, const PlayerMovement &p, int n)
{
    for (int j = 0; j < n; ++j)
        b.Update(1.f / 60, p);
}
static void Seed()
{
    Battle b;
    assert(b.Load("data/mystheaven.txt"));
    assert(b.SaveProgress("rpg157_base.txt", 100));
    std::ifstream in("rpg157_base.txt");
    std::ofstream out("rpg157_seed.txt");
    char line[8192]{};
    while (in.getline(line, sizeof line))
    {
        if (std::strncmp(line, "PROGRESSION_1", sizeof "PROGRESSION_1" - 1) == 0)
            out << "PROGRESSION_1 1000 0 0 0";
        else
            out << line;
        out << '\n';
    }
}
static void Load(Battle &b)
{
    float x;
    assert(b.LoadProgress("rpg157_seed.txt", x));
    assert(b.GetSkillPoints() == 10);
}
int main()
{
    Seed();
    {
        Battle b;
        Load(b);
        assert(!b.Upgrade(2));
        for (int k = 0; k < 5; ++k)
            assert(b.Upgrade(0));
        assert(!b.Upgrade(0));
        for (int k = 0; k < 5; ++k)
            assert(b.Upgrade(1));
        assert(b.GetSkillPoints() == 0 && !b.Upgrade(2));
        assert(b.GetBladeBonus() == 18 && b.GetRegenBonus() == 9 && b.GetSkillDiscount() == 3 &&
               b.GetDodgeCost() == 17);
        PlayerMovement p(100, 500, 40, 60);
        auto &h = Hero(b);
        h.SetStamina(40);
        assert(b.Skill(p, true, 2));
        assert(h.GetStamina() == 3);
        Step(b, p, 90);
        h.SetStamina(25);
        assert(b.StartDodge(true));
        assert(h.GetStamina() == 8);
        Step(b, p, 40);
        h.SetStamina(20);
        b.Charge();
        assert(h.GetExceed() == 1 && h.GetStamina() == 17);
        h.SetHealth(30);
        h.SetStamina(22);
        assert(b.SaveProgress("rpg157_upgraded.txt", 100));
        Battle c;
        float x;
        assert(c.LoadProgress("rpg157_upgraded.txt", x));
        assert(c.GetUpgradeRank(0) == 5 && c.GetUpgradeRank(1) == 5 && c.GetSkillPoints() == 0);
        assert(c.ResetUpgrades());
        assert(c.GetSkillPoints() == 10 && c.GetPlayer()->GetHealth() == 30 &&
               c.GetPlayer()->GetStamina() == 22 && c.GetPlayer()->GetExceed() == 1);
        assert(!c.ResetUpgrades());
        assert(c.SaveProgress("rpg157_reset.txt", 100));
        Battle d;
        assert(d.LoadProgress("rpg157_reset.txt", x) && d.GetSkillPoints() == 10 &&
               d.GetUpgradeRank(0) == 0);
        std::cout << "15-rank specialization, skill and dodge cost, charge refund, rank "
                     "persistence and non-healing reset PASS\n";
    }
    {
        Battle b;
        Load(b);
        assert(b.Upgrade(0));
        for (int k = 0; k < 5; ++k)
            assert(b.Upgrade(2));
        assert(b.GetParryWindow() > .359f && b.GetParryWindow() < .361f);
        assert(b.GetParryCost() == 12);
        auto &inv = const_cast<Inventory &>(b.GetInventory());
        inv.Grant(1, 0);
        inv.Grant(1, 8);
        inv.Grant(2, 9);
        Equip(b, 1);
        Equip(b, 12);
        assert(b.GetParryCost() == 10);
        Equip(b, 9);
        assert(b.GetParryCost() == 12 && inv.GetParryRefund() == 5);
        PlayerMovement p(b.GetEnemyX(0) - 20, 500, 40, 60);
        for (int j = 0; j < 120 && b.GetEnemyWindup(0) <= 0; ++j)
            b.Update(1.f / 60, p);
        assert(b.GetEnemyWindup(0) > 0);
        while (b.GetEnemyWindup(0) > .08f)
            b.Update(1.f / 60, p);
        auto &h = Hero(b);
        h.SetStamina(25);
        int hp = h.GetHealth();
        assert(b.Parry());
        assert(h.GetStamina() == 13);
        for (int j = 0; j < 12 && !b.CounterReady(); ++j)
            b.Update(1.f / 60, p);
        assert(b.CounterReady() && h.GetHealth() == hp && h.GetStamina() >= 21);
        std::cout << "Guard V, equipment parry discount, actual successful parry refunds PASS\n";
    }
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        auto &inv = const_cast<Inventory &>(b.GetInventory());
        for (int l = 1; l <= 4; ++l)
            for (int e = 0; e < 10; ++e)
                inv.Grant(l, e);
        for (int id = 0; id <= 14; ++id)
        {
            Inventory::ItemInfo item;
            assert(inv.GetItemInfo(Find(inv, id), item) && item.id == id && *item.name &&
                   *item.passive && item.rarity >= 0 && item.rarity <= 4);
        }
        Inventory::ItemInfo invalid;
        assert(!inv.GetItemInfo(-1, invalid));
        Equip(b, 3);
        Equip(b, 11);
        assert(inv.GetResistance(DAMAGE_PHYSICAL) == 9 && inv.GetResistance(DAMAGE_MAGIC) == 17 &&
               inv.GetResistance(DAMAGE_PSYCHIC) == 14 && inv.GetResistance(DAMAGE_ENERGY) == 5);
        assert(inv.ReduceDamage(100, DAMAGE_MAGIC) == 83);
        Equip(b, 5);
        assert(b.GetDodgeCost() == 18);
        Equip(b, 10);
        assert(inv.GetHitRefund(3, 0, false) == 3 && inv.GetHitRefund(2, 0, false) == 0 &&
               inv.GetHitRefund(3, 1, false) == 0);
        Equip(b, 13);
        assert(inv.GetHitRefund(0, 1, false) == 2 && inv.GetHitRefund(0, 0, true) == 2 &&
               inv.GetHitRefund(0, 0, false) == 0);
        Equip(b, 7);
        assert(inv.GetHitRefund(1, 4, false) == 4 && Hero(b).GetWeaponPower() == 32);
        Equip(b, 0);
        auto &h = Hero(b);
        PlayerMovement p(b.GetEnemyX(0) - 36, 500, 40, 60);
        h.SetStamina(40);
        b.Attack(p, true);
        Step(b, p, 9);
        assert(b.GetLastDamage(0) == 17 && h.GetStamina() >= 33);
        std::cout << "All item metadata, equipment passives, actual hit, retained base damage and "
                     "resistances PASS\n";
    }
    {
        Battle b;
        Load(b);
        for (int i = 0; i < 5; ++i)
            assert(b.Upgrade(0));
        PlayerMovement p(100, 500, 40, 60);
        auto &h = Hero(b);
        h.SetStamina(22);
        assert(b.Launch(p, true) && h.GetStamina() == 0);
        Step(b, p, 30);
        h.SetStamina(22);
        b.Spin(p, true);
        assert(b.IsSpinning() && h.GetStamina() == 0);
        std::cout << "Launcher and Spin rank IV discount and boundary stamina PASS\n";
    }
    for (const char *p :
         {"rpg157_base.txt", "rpg157_seed.txt", "rpg157_upgraded.txt", "rpg157_reset.txt"})
        std::remove(p);
}
