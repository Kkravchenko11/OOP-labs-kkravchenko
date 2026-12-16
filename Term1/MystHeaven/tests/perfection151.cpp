#include "Battle.h"
#include "WorldMap.h"
#include <cassert>
#include <cmath>
#include <limits>
#include <iostream>

using namespace std;

static constexpr float dt = 1.f / 60;
static void Step(Battle &b, const PlayerMovement &p, int count)
{
    for (int i = 0; i < count; ++i)
        b.Update(dt, p);
}

int main()
{
    for (int d = 0; d < 3; ++d)
    {
        Battle b;
        b.SetDifficulty(d);
        assert(b.Load("data/mystheaven.txt"));
        for (int i = 0; i < b.GetEnemyCount(); ++i)
            if (i != 3)
                const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
        PlayerMovement p(b.GetEnemyX(3) + 175, 500, 40, 60);
        for (int i = 0; i < 200 && !b.HasProjectile(3); ++i)
            Step(b, p, 1);
        assert(b.HasProjectile(3));
        PlayerMovement target(b.GetProjectileX(3) - 20, b.GetProjectileY(3) + 30, 40, 60);
        const int hp = b.GetPlayer()->GetHealth();
        const_cast<Enemy *>(b.GetEnemy(3))->SetHealth(0);
        Step(b, target, 1);
        assert(!b.HasProjectile(3));
        assert(b.GetPlayer()->GetHealth() == hp);
        std::cout << "Difficulty " << d << ": projectile from defeated caster cannot hit PASS\n";
    }
    for (int d = 0; d < 3; ++d)
    {
        Battle b;
        b.SetDifficulty(d);
        assert(b.Load("data/mystheaven.txt"));
        PlayerMovement p(100, 500, 40, 60);
        assert(b.Parry());
        const int stamina = b.GetPlayer()->GetStamina(), charge = b.GetPlayer()->GetExceed();
        b.Charge();
        assert(b.GetPlayer()->GetStamina() == stamina && b.GetPlayer()->GetExceed() == charge);
        assert(b.GetParryProgress() >= 0 && b.GetParryProgress() < 0.01f);
        Step(b, p, 5);
        assert(b.GetParryProgress() > 0);
        b.Fall();
        assert(!b.IsParrying() && !b.IsAttacking() && !b.IsDodging() && !b.CounterReady());
        assert(b.Respawn());
        b.Attack(p, true);
        assert(b.IsAttacking() && !b.IsAttackAirborne());
        p.Jump();
        p.Update(dt, false, false, WorldMap::Width(1));
        assert(!p.IsGrounded() && !b.IsAttackAirborne());
        b.Fall();
        assert(!b.IsAttacking() && !b.HasBufferedAttack());
        assert(b.Respawn());
        b.Attack(p, true);
        assert(b.IsAttackAirborne());
        const float progress = b.GetAttackProgress();
        b.Update(std::numeric_limits<float>::quiet_NaN(), p);
        assert(progress == b.GetAttackProgress());
        std::cout
            << "Difficulty " << d
            << ": guard/charge exclusion, fall cancellation, stable air pose and invalid dt PASS\n";
    }
    for (int l = 1; l <= 3; ++l)
    {
        for (int i = 0; i < WorldMap::GapCount(l); ++i)
        {
            const float left = WorldMap::GapX(l, i), right = left + WorldMap::GapWidth();
            float a = WorldMap::ConstrainEnemyX(l, 0, left - 20 + 10),
                  b = WorldMap::ConstrainEnemyX(l, 0, right - 20 - 10);
            assert(a + 20 == left && b + 20 == right && !WorldMap::IsGap(l, a + 20) &&
                   !WorldMap::IsGap(l, b + 20));
        }
        assert(WorldMap::ConstrainEnemyX(l, 0, -10) == 0);
        assert(WorldMap::ConstrainEnemyX(l, 0, 99999) == WorldMap::Width(l) - 40);
    }
    PlayerMovement p(100, 500, 40, 60);
    p.Update(std::numeric_limits<float>::quiet_NaN(), true, false, 6000);
    p.Dash(std::numeric_limits<float>::infinity(), 6000);
    assert(p.GetX() == 100 && p.IsGrounded());
    std::cout << "Ground enemy bounds, nine gap edges and invalid movement input PASS\n";
}
