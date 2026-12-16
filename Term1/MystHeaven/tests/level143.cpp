#include "WorldMap.h"
#include "Battle.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <cstdio>

using namespace std;

static constexpr float dt = 1.f / 60;
static float Feet(const PlayerMovement &m)
{
    return m.GetY() + m.GetHeight();
}
static bool Walk(PlayerMovement &m, int l, float target, float feet)
{
    for (int t = 0; t < 400; ++t)
    {
        float delta = target - m.GetX() - 20;
        if (std::abs(delta) < 5)
            return m.IsGrounded() && std::abs(Feet(m) - feet) < 1;
        m.Update(dt, delta < 0, delta > 0, WorldMap::Width(l));
        if (!m.IsGrounded() || std::abs(Feet(m) - feet) > 1)
            return false;
    }
    return false;
}
static bool JumpTo(PlayerMovement &m, int l, float target, float feet)
{
    m.Jump();
    for (int t = 0; t < 130; ++t)
    {
        float delta = target - m.GetX() - 20;
        m.Update(dt, delta < -4, delta > 4, WorldMap::Width(l));
        if (m.IsGrounded())
            return std::abs(Feet(m) - feet) < 1;
        if (m.HasFallen())
            return false;
    }
    return false;
}
static void Clear(Battle &b)
{
    for (int i = 0; i < b.GetEnemyCount(); ++i)
        const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
}
int main()
{
    for (int l = 1; l <= 3; ++l)
    {
        for (int g = 0; g < 3; ++g)
        {
            int i = g * 2;
            float x = WorldMap::GapX(l, g);
            assert(WorldMap::PlatformX(l, i) < x &&
                   WorldMap::PlatformX(l, i) + WorldMap::PlatformWidth(l, i) >
                       x + WorldMap::GapWidth());
            PlayerMovement m(x - 90, 500, 40, 60);
            m.SetLevel(l);
            if (!JumpTo(m, l, x + 45, WorldMap::PlatformY(i)))
            {
                std::cerr << "bridge fail " << l << " " << g << " feet " << Feet(m) << " x "
                          << m.GetX() << "\n";
                return 1;
            }
            assert(Walk(m, l, x + WorldMap::GapWidth() + 25, WorldMap::PlatformY(i)));
        }
        for (int group = 0; group < 2; ++group)
        {
            int first = 6 + group * 6;
            float x = WorldMap::PlatformX(l, first), w = WorldMap::PlatformWidth(l, first);
            float start = x + w * .55f;
            while (WorldMap::IsGap(l, start) && start < x + w - 15)
                start += 5;
            assert(!WorldMap::IsGap(l, start));
            PlayerMovement m(start - 20, 500, 40, 60);
            m.SetLevel(l);
            assert(JumpTo(m, l, start, WorldMap::PlatformY(first)));
            for (int i = first + 1; i < first + 5; ++i)
            {
                float prevEnd = WorldMap::PlatformX(l, i - 1) + WorldMap::PlatformWidth(l, i - 1);
                float next = WorldMap::PlatformX(l, i) + 32;
                float launch = prevEnd - 28;
                assert(Walk(m, l, launch, WorldMap::PlatformY(i - 1)));
                if (!JumpTo(m, l, next, WorldMap::PlatformY(i)))
                {
                    std::cerr << "failed l=" << l << " i=" << i << " feet=" << Feet(m)
                              << " x=" << m.GetX() << "\n";
                    return 1;
                }
            }
            assert(Walk(m, l, WorldMap::SecretX(l, group), WorldMap::SecretFeet(group)));
            assert(std::abs(Feet(m) - 90) < 1);
        }
        std::cout << "Level " << l
                  << ": three bridge crossings and both five-height routes (real movement) PASS\n";
    }
    Battle b;
    assert(b.Load("data/mystheaven.txt"));
    for (int l = 1; l <= 3; ++l)
    {
        if (l > 1)
        {
            Clear(b);
            assert(b.NextLevel());
        }
        int i = 4;
        assert(b.GetEnemyFeet(i) == 330);
        float ex = b.GetEnemyX(i);
        int hp = b.GetEnemy(i)->GetHealth();
        PlayerMovement below(ex - 35, 500, 40, 60);
        below.SetLevel(l);
        b.Attack(below, true);
        for (int t = 0; t < 30; ++t)
            b.Update(dt, below);
        assert(b.GetEnemy(i)->GetHealth() == hp);
        PlayerMovement above(b.GetEnemyX(i) - 35, b.GetEnemyFeet(i), 40, 60);
        above.SetLevel(l);
        b.Attack(above, true);
        for (int t = 0; t < 30; ++t)
            b.Update(dt, above);
        assert(b.GetEnemy(i)->GetHealth() < hp);
        assert(b.GetEnemyX(i) == WorldMap::ConstrainEnemyX(l, i, b.GetEnemyX(i)));
        assert(b.Interact(WorldMap::SecretX(l, 0), WorldMap::SecretFeet(0)));
        assert(b.SaveProgress("level143_test_save.txt", 100));
        Battle loaded;
        float px;
        assert(loaded.LoadProgress("level143_test_save.txt", px));
        assert(loaded.GetSecretsFound() == 1);
        assert(loaded.GetEnemyFeet(i) == 330);
        assert(loaded.GetEnemyX(i) == WorldMap::ConstrainEnemyX(l, i, loaded.GetEnemyX(i)));
        std::remove("level143_test_save.txt");
    }
    Clear(b);
    assert(b.NextLevel());
    assert(WorldMap::PlatformCount(4) == 0 && b.GetEnemyFeet(0) == 500);
    std::cout << "Upper enemy elevation, attacks, bounds, secret saves and flat boss floor PASS\n";
}
