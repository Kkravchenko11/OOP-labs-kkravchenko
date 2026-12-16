#include "Battle.h"
#include "WorldMap.h"
#include <cassert>
#include <cmath>
#include <cstring>
#include <iostream>

using namespace std;

static constexpr float dt = 1.f / 60;
static void ClearExcept(Battle &b, int index)
{
    for (int i = 0; i < b.GetEnemyCount(); ++i)
        if (i != index)
            const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
}
static void Reach(Battle &b, int region)
{
    assert(b.Load("data/mystheaven.txt"));
    while (b.GetLevelNumber() < region)
    {
        ClearExcept(b, -1);
        assert(b.NextLevel());
    }
}
static void Tick(Battle &b, const PlayerMovement &p, int n)
{
    for (int i = 0; i < n; ++i)
        b.Update(dt, p);
}
int main()
{
    for (int difficulty = 0; difficulty < 3; ++difficulty)
    {
        Battle b;
        b.SetDifficulty(difficulty);
        Reach(b, 1);
        ClearExcept(b, 3);
        PlayerMovement p(b.GetEnemyX(3) + 175, 500, 40, 60);
        p.SetLevel(1);
        for (int i = 0; i < 200 && b.GetEnemyWindup(3) <= 0; ++i)
            Tick(b, p, 1);
        assert(b.GetEnemyWindup(3) > 0);
        p.Jump();
        for (int i = 0; i < 15; ++i)
        {
            p.Update(dt, false, false, WorldMap::Width(1));
            Tick(b, p, 1);
        }
        assert(!p.IsGrounded() && p.GetSupportY() == 500);
        for (int i = 0; i < 60 && !b.HasProjectile(3); ++i)
            Tick(b, p, 1);
        assert(b.HasProjectile(3));
        assert(b.GetProjectileAngle(3) < -5);
        const float y = b.GetProjectileY(3);
        Tick(b, p, 1);
        assert(b.GetProjectileY(3) < y);
        const int hp = b.GetPlayer()->GetHealth();
        for (int i = 0; i < 90 && b.HasProjectile(3); ++i)
            Tick(b, p, 1);
        assert(b.GetPlayer()->GetHealth() < hp);
        std::cout << "Difficulty " << difficulty
                  << ": diagonal cast from same floor, projectile Y and collision PASS\n";
    }
    {
        Battle b;
        Reach(b, 2);
        ClearExcept(b, 7);
        assert(b.GetEnemyFeet(7) == 330);
        PlayerMovement lower(b.GetEnemyX(7) - 120, 500, 40, 60);
        lower.SetLevel(2);
        Tick(b, lower, 180);
        assert(!b.HasProjectile(7) && b.GetEnemyWindup(7) <= 0);
        lower.Jump();
        for (int t = 0; t < 20; ++t)
        {
            lower.Update(dt, false, false, WorldMap::Width(2));
            Tick(b, lower, 1);
        }
        assert(lower.GetSupportY() == 500);
        assert(b.GetEnemyWindup(7) <= 0);
        PlayerMovement upper(b.GetEnemyX(7) - 120, 330, 40, 60);
        upper.SetLevel(2);
        for (int t = 0; t < 180 && !b.HasProjectile(7); ++t)
            Tick(b, upper, 1);
        assert(b.HasProjectile(7));
        std::cout
            << "Caster ignores lower floor and lower-floor jump, acquires same platform PASS\n";
    }
    for (int l = 1; l <= 3; ++l)
    {
        Battle b;
        Reach(b, l);
        ClearExcept(b, 9);
        const float ex = b.GetEnemyX(9);
        PlayerMovement p(ex - 90, 500, 40, 60);
        p.SetLevel(l);
        for (int t = 0; t < 240 && b.GetEnemyWindup(9) <= 0; ++t)
            Tick(b, p, 1);
        assert(b.GetMiniAttack(9) == l && b.GetEnemyWindup(9) > 0);
        assert(b.GetMiniLeft(9) < p.GetX() + 40 && b.GetMiniRight(9) > p.GetX());
        const float left = b.GetMiniLeft(9), right = b.GetMiniRight(9);
        const int hp = b.GetPlayer()->GetHealth();
        PlayerMovement safe(left - 70, 500, 40, 60);
        safe.SetLevel(l);
        for (int t = 0; t < 100 && b.GetEnemyWindup(9) > 0; ++t)
            Tick(b, safe, 1);
        assert(b.GetPlayer()->GetHealth() == hp);
        assert(b.GetMiniLeft(9) == left && b.GetMiniRight(9) == right);
        for (int t = 0; t < 240 && b.GetEnemyWindup(9) <= 0; ++t)
            Tick(b, p, 1);
        assert(b.GetEnemyWindup(9) > 0);
        for (int t = 0; t < 100 && b.GetEnemyWindup(9) > 0; ++t)
            Tick(b, p, 1);
        assert(b.GetPlayer()->GetHealth() < hp);
        std::cout << "Mini-boss " << l << ": locked danger zone, dodge and hit PASS\n";
    }
    {
        Battle b;
        Reach(b, 1);
        const Inventory &inv = b.GetInventory();
        int current = 0, selected = 0;
        EquipmentKind kind = EQUIP_ELIXIR;
        assert(inv.Compare(0, selected, current, kind));
        assert(kind == EQUIP_WEAPON && selected == current && inv.GetWeaponId() == 0);
        for (int i = 0; i < 10; ++i)
            const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
        assert(std::strlen(inv.GetEquippedName(EQUIP_WEAPON)) > 0);
        std::cout << "Inventory stat API PASS\n";
    }
}
