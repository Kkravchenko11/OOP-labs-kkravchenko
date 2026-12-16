#include "Battle.h"
#include "WorldMap.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <fstream>
#include <cstdio>

using namespace std;

static constexpr float dt = 1.f / 60;
static void Tick(Battle &b, const PlayerMovement &p, int n = 1)
{
    for (int i = 0; i < n; ++i)
        b.Update(dt, p);
}
static Warrior *Hero(Battle &b)
{
    return const_cast<Warrior *>(b.GetPlayer());
}
static void King(Battle &b, bool second)
{
    assert(b.Load("data/mystheaven.txt"));
    while (b.GetLevelNumber() < 4)
    {
        for (int i = 0; i < b.GetEnemyCount(); ++i)
            const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
        assert(b.NextLevel());
    }
    if (second)
        const_cast<Enemy *>(b.GetEnemy())->SetHealth(b.GetEnemyMaxHealth(0) * 2 / 5);
}
static void WaitCast(Battle &b, const PlayerMovement &p, int kind, int stage = 0)
{
    for (int i = 0; i < 2200; ++i)
    {
        if (b.GetBossAttack() == kind && b.GetEnemyWindup(0) > 0 &&
            (!stage || b.GetBossComboStage() == stage))
            return;
        Hero(b)->SetHealth(Hero(b)->GetMaxHealth());
        Tick(b, p);
    }
    assert(false);
}
static void FinishCast(Battle &b, const PlayerMovement &p)
{
    for (int i = 0; i < 180 && b.GetEnemyWindup(0) > 0; ++i)
        Tick(b, p);
    assert(b.GetEnemyWindup(0) <= 0);
}
int main()
{
    for (int d = 0; d < 3; ++d)
        for (int phase = 1; phase <= 2; ++phase)
        {
            Battle b;
            b.SetDifficulty(d);
            King(b, phase == 2);
            PlayerMovement p(b.GetEnemyX() - 90, 500, 40, 60);
            p.SetLevel(4);
            WaitCast(b, p, 6);
            const float aimX = b.GetBossAimX(), aimY = b.GetBossAimY();
            assert(std::abs(aimX - p.GetX() - 20) < 1);
            assert(std::abs(aimY - (p.GetY() + 30)) < 1);
            PlayerMovement safe(aimX - 400, 500, 40, 60);
            safe.SetLevel(4);
            Hero(b)->SetHealth(Hero(b)->GetMaxHealth());
            FinishCast(b, safe);
            assert(b.HasBossBlade(0));
            assert(!b.HasBossBlade(1));
            assert(std::abs(b.GetBossBladeAngle(0)) > 1);
            const float x = b.GetBossBladeX(0), y = b.GetBossBladeY(0);
            Tick(b, safe, 2);
            assert(b.GetBossBladeX(0) < x && b.GetBossBladeY(0) > y);
            Tick(b, safe, 12);
            assert(b.HasBossBlade(1));
            if (phase == 2)
            {
                Tick(b, safe, 12);
                assert(b.HasBossBlade(2));
            }
            else
                assert(!b.HasBossBlade(2));
            b.Fall();
            assert(!b.HasBossBlade(0) && !b.HasBossBlade(1) && !b.HasBossBlade(2));
            assert(b.Respawn());
            assert(b.GetBossAttack() == 0 && b.GetBossComboStage() == 0);
            std::cout << "Difficulty " << d << ", phase " << phase
                      << ": aim lock, diagonal motion, staggered blades, reset PASS\n";
        }
    {
        Battle b;
        King(b, false);
        PlayerMovement p(b.GetEnemyX() - 90, 500, 40, 60);
        p.SetLevel(4);
        WaitCast(b, p, 6);
        Hero(b)->SetHealth(Hero(b)->GetMaxHealth());
        FinishCast(b, p);
        assert(b.HasBossBlade(0));
        for (int i = 0; i < 20 && b.GetBossBladeY(0) < p.GetY() - 14; ++i)
            Tick(b, p);
        assert(b.HasBossBlade(0));
        const int hp = Hero(b)->GetHealth();
        assert(b.Parry());
        for (int i = 0; i < 24 && !b.CounterReady(); ++i)
            Tick(b, p);
        assert(b.CounterReady() && Hero(b)->GetHealth() == hp);
        for (int i = 0; i < 3; ++i)
            assert(!b.HasBossBlade(i));
        std::cout << "Spectral volley parry cancels remaining blades PASS\n";
    }
    {
        Battle b;
        King(b, true);
        PlayerMovement p(b.GetEnemyX() - 75, 500, 40, 60);
        p.SetLevel(4);
        WaitCast(b, p, 7, 1);
        const float lo = b.GetBossDangerLeft();
        PlayerMovement safe(b.GetBossDangerRight() + 30, 500, 40, 60);
        safe.SetLevel(4);
        Hero(b)->SetHealth(Hero(b)->GetMaxHealth());
        const int hp = Hero(b)->GetHealth();
        FinishCast(b, safe);
        assert(b.GetBossComboStage() == 2);
        assert(Hero(b)->GetHealth() == hp);
        WaitCast(b, safe, 7, 3);
        assert(b.IsBossFacingRight());
        assert(b.GetBossDangerLeft() != lo);
        while (b.GetEnemyWindup(0) > .12f)
            Tick(b, safe);
        PlayerMovement target(b.GetBossDangerRight() - 35, 500, 40, 60);
        target.SetLevel(4);
        Hero(b)->SetHealth(Hero(b)->GetMaxHealth());
        assert(b.Parry());
        FinishCast(b, target);
        assert(b.CounterReady() && b.GetBossComboStage() == 0 && Hero(b)->GetHealth() == hp);
        std::cout << "Two independent combo warnings, dodge and parry second hit PASS\n";
    }
    {
        Battle b;
        King(b, true);
        PlayerMovement p(b.GetEnemyX() - 75, 500, 40, 60);
        p.SetLevel(4);
        WaitCast(b, p, 7, 1);
        while (b.GetEnemyWindup(0) > .12f)
            Tick(b, p);
        Hero(b)->SetHealth(Hero(b)->GetMaxHealth());
        assert(b.Parry());
        FinishCast(b, p);
        assert(b.GetBossComboStage() == 0 && b.CounterReady());
        std::cout << "Parry first hit cancels follow-up PASS\n";
    }
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        for (int i = 0; i < b.GetEnemyCount(); ++i)
            if (i != 8)
                const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
        const float ex = b.GetEnemyX(8);
        PlayerMovement p(ex - 75, 500, 40, 60);
        b.Attack(p, true);
        Tick(b, p);
        assert(b.IsEnemyEvading(8) && b.GetEnemyX(8) > ex);
        Tick(b, p, 10);
        assert(!b.IsEnemyEvading(8));
        std::cout << "Elite backstep is bounded and finite PASS\n";
    }
    {
        Battle b;
        King(b, false);
        PlayerMovement p(b.GetEnemyX() - 90, 500, 40, 60);
        p.SetLevel(4);
        WaitCast(b, p, 6);
        Hero(b)->SetHealth(Hero(b)->GetMaxHealth());
        FinishCast(b, p);
        const int hp = Hero(b)->GetHealth();
        for (int t = 0; t < 24 && Hero(b)->GetHealth() == hp; ++t)
            Tick(b, p);
        assert(Hero(b)->GetHealth() < hp);
        std::cout << "Spectral blade deals actual damage PASS\n";
    }
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        assert(b.SaveProgress("pack154_original.txt", 960));
        std::ifstream in("pack154_original.txt");
        std::ofstream out("pack154_cluster.txt");
        char line[2048];
        for (int i = 0; i < 4; ++i)
        {
            in.getline(line, sizeof line);
            out << line << '\n';
        }
        for (int i = 0; i < 10; ++i)
        {
            int hp;
            float x;
            assert(in >> hp >> x);
            out << ((i == 0 || i == 1 || i == 2 || i == 8) ? hp : 0) << ' ' << 1000 << '\n';
        }
        in.ignore(2048, '\n');
        while (in.getline(line, sizeof line))
            out << line << '\n';
        in.close();
        out.close();
        Battle cluster;
        float x;
        assert(cluster.LoadProgress("pack154_cluster.txt", x));
        PlayerMovement p(x, 500, 40, 60);
        int peak = 0;
        for (int i = 0; i < 300; ++i)
        {
            Hero(cluster)->SetHealth(Hero(cluster)->GetMaxHealth());
            Tick(cluster, p);
            int active = 0;
            for (int j = 0; j < 10; ++j)
                if (cluster.GetEnemyWindup(j) > 0)
                    ++active;
            assert(active <= 2);
            if (active > peak)
                peak = active;
        }
        assert(peak == 2);
        std::remove("pack154_original.txt");
        std::remove("pack154_cluster.txt");
        std::cout << "Cluster coordination: at most two nearby melee windups PASS\n";
    }
    {
        Battle b;
        King(b, true);
        PlayerMovement p(b.GetEnemyX() - 40, 500, 40, 60);
        p.SetLevel(4);
        Tick(b, p);
        const_cast<Enemy *>(b.GetEnemy())->SetHealth(1);
        b.Attack(p, true);
        Tick(b, p, 10);
        assert(b.IsFinished() && b.GetBossVisualPhase() == 2 && b.GetEnemyDeathTime(0) > 1);
        b.UpdateVisualTimers(.05f);
        assert(b.GetEnemyDeathTime(0) < 1.2f);
        std::cout << "Final death animation keeps phase II art and completes PASS\n";
    }
}
