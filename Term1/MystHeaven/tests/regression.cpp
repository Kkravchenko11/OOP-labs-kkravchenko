#include "Battle.h"
#include "WorldMap.h"
#include "GameSettings.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>

using namespace std;

static void ClearFixture(Battle &b)
{
    for (int i = 0; i < b.GetEnemyCount(); ++i)
        const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
    assert(b.IsRegionCleared(b.GetLevelNumber()));
}
int main()
{
    for (int d = 0; d < 3; ++d)
    {
        Battle b;
        b.SetDifficulty(d);
        assert(b.Load("data/mystheaven.txt"));
        assert(b.GetEnemyCount() == 10);
        assert(b.GetPlayer()->GetMaxHealth() == (d == 0 ? 125 : 100));
        assert(b.GetEnemyMaxHealth(0) == (d == 0 ? 32 : d == 2 ? 50 : 40));
        assert(!b.CanTravelTo(2));
        PlayerMovement p(b.GetEnemyX(0) - 45, 500, 40, 60);
        int hp = b.GetEnemy(0)->GetHealth();
        b.Charge();
        assert(b.GetPlayer()->GetExceed() == 1);
        b.Attack(p, true);
        for (int i = 0; i < 10; ++i)
            b.Update(1.f / 60, p);
        assert(b.GetEnemy(0)->GetHealth() < hp);
        assert(b.GetPlayer()->GetExceed() == 0);
        assert(b.Interact(320, 500));
        assert(!b.Interact(320, 500));
        assert(b.Interact(WorldMap::CheckpointX(1, 0), 500));
        b.Fall();
        assert(b.Respawn());
        assert(b.GetPlayer()->GetHealth() == b.GetPlayer()->GetMaxHealth());
        assert(b.GetHitTime(0) == 0);
        assert(!b.Respawn());
        ClearFixture(b);
        assert(b.TravelTo(d == 1 ? 2 : 3));
        int first = b.GetLevelNumber();
        int other = first == 2 ? 3 : 2;
        assert(!b.CanTravelTo(4));
        int original = b.GetEnemy(0)->GetHealth();
        const_cast<Enemy *>(b.GetEnemy(0))->SetHealth(original - 1);
        assert(b.TravelTo(other));
        ClearFixture(b);
        assert(b.TravelTo(first));
        assert(b.GetEnemy(0)->GetHealth() == original - 1);
        ClearFixture(b);
        if (first == 2)
            assert(b.TravelTo(3));
        assert(b.CanTravelTo(4));
        assert(b.TravelTo(4));
        assert(b.GetBossPhase() == 1);
        const_cast<Enemy *>(b.GetEnemy(0))->SetHealth(b.GetEnemyMaxHealth(0) * 2 / 5);
        assert(b.GetBossPhase() == 2);
        assert(b.SaveProgress("mh104_test_save.txt", 100));
        Battle loaded;
        float x = 0;
        assert(loaded.LoadProgress("mh104_test_save.txt", x));
        assert(x == 100 && loaded.GetLevelNumber() == 4 && loaded.GetBossPhase() == 2);
        assert(loaded.IsRegionCleared(1) && loaded.IsRegionCleared(2) && loaded.IsRegionCleared(3));
        assert(loaded.TravelTo(3));
        assert(loaded.TravelTo(1));
        assert(loaded.HasCheckpoint());
        assert(!loaded.Interact(320, 500));
        assert(loaded.TravelTo(3));
        assert(loaded.TravelTo(4));
        ClearFixture(loaded);
        assert(loaded.IsFinished());
        std::cout << "PASS difficulty " << d
                  << " combat, respawn, travel, save/load, boss phase and ending flag\n";
    }
    for (int l = 1; l <= 4; ++l)
        for (int i = 0; i < WorldMap::GateCount(l); ++i)
        {
            int to = WorldMap::GateTarget(l, i);
            float x = WorldMap::ArrivalX(l, to);
            assert(x >= 0 && x <= WorldMap::Width(to) - 40 && !WorldMap::IsGap(to, x + 20));
        }
    PlayerMovement m(100, 500, 40, 60);
    m.Jump();
    for (int i = 0; i < 12; ++i)
        m.Update(1.f / 60, false, false, 6000);
    assert(m.AirJump());
    assert(!m.AirJump());
    float before = m.GetX();
    assert(m.StartAirDash(true));
    for (int i = 0; i < 12; ++i)
        m.Update(1.f / 60, false, false, 6000);
    assert(std::abs(m.GetX() - before - 144) < 0.1);
    assert(!m.StartAirDash(true));
    for (int i = 0; i < 180 && !m.IsGrounded(); ++i)
        m.Update(1.f / 60, false, false, 6000);
    assert(m.IsGrounded() && m.CanAirDash() && m.CanAirJump());
    GameSettings s;
    s.Cycle(7, -1);
    assert(s.Save("mh104_test_settings.txt"));
    GameSettings loaded;
    assert(loaded.Load("mh104_test_settings.txt"));
    assert(loaded.GetMusicVolume() == 65);
    std::remove("mh104_test_save.txt");
    std::remove("mh104_test_settings.txt");
    std::cout << "PASS gate arrival, air abilities and settings\n";
}
