#include "Battle.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <cstdio>

using namespace std;

static void ReachKing(Battle &b)
{
    assert(b.Load("data/mystheaven.txt"));
    for (int l = 1; l < 4; ++l)
    {
        for (int i = 0; i < b.GetEnemyCount(); ++i)
            const_cast<Enemy *>(b.GetEnemy(i))->SetHealth(0);
        assert(b.NextLevel());
    }
    assert(b.GetLevelNumber() == 4);
}
static void Tick(Battle &b, const PlayerMovement &p, int n = 1)
{
    for (int i = 0; i < n; ++i)
        b.Update(1.f / 60, p);
}
static void WaitCast(Battle &b, const PlayerMovement &p, int kind)
{
    for (int i = 0; i < 900; ++i)
    {
        if (b.GetBossAttack() == kind && b.GetEnemyWindup(0) > 0)
            return;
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
    {
        Battle b;
        b.SetDifficulty(d);
        ReachKing(b);
        assert(b.GetBossPhase() == 1);
        assert(b.GetEnemyMaxHealth(0) == 1000 * (d == 0 ? 80 : d == 2 ? 125 : 100) / 100);
    }
    Battle b;
    ReachKing(b);
    auto *w = const_cast<Warrior *>(b.GetPlayer());
    PlayerMovement p(b.GetEnemyX() - 40, 500, 40, 60);
    p.SetLevel(4);
    WaitCast(b, p, 1);
    assert(!b.IsBossFacingRight());
    assert(b.GetBossDangerLeft() < p.GetX() && b.GetBossDangerRight() > p.GetX() + 40);
    while (b.GetEnemyWindup(0) > .12f)
        Tick(b, p);
    int hp = w->GetHealth();
    assert(b.Parry());
    FinishCast(b, p);
    assert(w->GetHealth() == hp && b.CounterReady());
    b.Attack(p, true);
    assert(b.GetSkill() == 4);
    Tick(b, p, 20);
    w->SetHealth(w->GetMaxHealth());
    WaitCast(b, p, 2);
    while (b.GetEnemyWindup(0) > .20f)
        Tick(b, p);
    p.Jump();
    for (int i = 0; i < 30 && b.GetEnemyWindup(0) > 0; ++i)
    {
        p.Update(1.f / 60, false, false, 3000);
        Tick(b, p);
    }
    assert(w->GetHealth() == w->GetMaxHealth());
    for (int i = 0; i < 60 && !p.IsGrounded(); ++i)
    {
        p.Update(1.f / 60, false, false, 3000);
        Tick(b, p);
    }
    WaitCast(b, p, 4);
    float lo = b.GetBossDangerLeft(), hi = b.GetBossDangerRight();
    PlayerMovement safe(hi + 25, 500, 40, 60);
    safe.SetLevel(4);
    assert(hi > lo);
    FinishCast(b, safe);
    assert(w->GetHealth() == w->GetMaxHealth());
    assert(b.GetBossDangerLeft() == lo && b.GetBossDangerRight() == hi);
    WaitCast(b, p, 3);
    FinishCast(b, p);
    assert(b.GetShadowHealth(0) == 20 && b.GetShadowMaxHealth(0) == 20 &&
           b.GetShadowHealth(1) == 20);

    w->SetHealth(w->GetMaxHealth());
    const_cast<Enemy *>(b.GetEnemy())->SetHealth(b.GetEnemyMaxHealth(0) * 2 / 5);
    Tick(b, p);
    assert(b.GetBossPhase() == 2 && b.GetBossTransition() > 1.f && b.GetBossAttack() == 0);
    assert(b.GetEnemyWindup(0) == 0);
    for (int i = 0; i < 90; ++i)
    {
        w->SetHealth(w->GetMaxHealth());
        Tick(b, p);
    }
    for (int i = 0; i < 600 && !(b.GetBossAttack() == 5 && b.GetEnemyWindup(0) > 0); ++i)
    {
        w->SetHealth(w->GetMaxHealth());
        Tick(b, p);
    }
    assert(b.GetBossAttack() == 5 && b.GetEnemyWindup(0) > 0);
    assert(b.GetBossDangerRight() - b.GetBossDangerLeft() > 250);
    b.Fall();
    assert(b.Respawn());
    assert(b.GetShadowHealth(0) == 0 && b.GetBossAttack() == 0 && b.GetBossPhase() == 2);
    assert(b.SaveProgress("boss128_test_save.txt", 100));
    Battle c;
    float x;
    assert(c.LoadProgress("boss128_test_save.txt", x));
    assert(c.GetBossPhase() == 2);
    std::remove("boss128_test_save.txt");

    const_cast<Enemy *>(c.GetEnemy())->SetHealth(1);
    PlayerMovement finish(c.GetEnemyX() - 40, 500, 40, 60);
    finish.SetLevel(4);
    c.Attack(finish, true);
    Tick(c, finish, 20);
    assert(c.IsFinished() && c.GetBossAttack() == 0 && c.GetShadowHealth(0) == 0 &&
           c.GetXP() == 100);
    std::cout << "three difficulties, cleave parry/counter, wave jump, locked brand dodge, "
                 "summons, phase switch, thrust, respawn, save/load, final blow PASS\n";
}
