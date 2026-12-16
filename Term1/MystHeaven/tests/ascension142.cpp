#include "Battle.h"
#include "WorldMap.h"
#include <cassert>
#include <iostream>

using namespace std;

static void Step(Battle &b, const PlayerMovement &p, int n)
{
    for (int i = 0; i < n; ++i)
        b.Update(1.f / 60, p);
}
int main()
{
    for (int d = 0; d < 3; ++d)
    {
        Battle b;
        b.SetDifficulty(d);
        assert(b.Load("data/mystheaven.txt"));
        PlayerMovement p(100, 500, 40, 60);
        auto start = b.GetAttackSequence();
        b.Attack(p, true);
        assert(b.GetAttackSequence() == start + 1);
        assert(b.GetCombo() == 1);
        b.Attack(p, false);
        assert(!b.HasBufferedAttack());
        Step(b, p, 11);
        b.Attack(p, false);
        assert(b.HasBufferedAttack());
        assert(b.GetAttackSequence() == start + 1);
        b.Attack(p, false);
        assert(b.GetAttackSequence() == start + 1);
        Step(b, p, 9);
        assert(b.GetAttackSequence() == start + 2);
        assert(b.GetCombo() == 2);
        assert(!b.IsAttackRight());
        assert(!b.HasBufferedAttack());
        Step(b, p, 11);
        b.Attack(p, true);
        assert(b.HasBufferedAttack());
        b.ClearAttackBuffer();
        Step(b, p, 15);
        assert(b.GetAttackSequence() == start + 2);
        b.Attack(p, true);
        Step(b, p, 24);
        b.Attack(p, false);
        if (b.HasBufferedAttack())
        {
            b.Fall();
            assert(!b.HasBufferedAttack());
            assert(b.Respawn());
            assert(!b.HasBufferedAttack());
        }
        std::cout
            << "combo buffer, one queued attack, captured direction, cancellation, difficulty " << d
            << " PASS\n";
    }
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        const int i = 1;
        PlayerMovement p(b.GetEnemyX(i) - 40, 500, 40, 60);
        assert(b.Skill(p, true, 1));
        Step(b, p, 13);
        assert(b.GetEnemy(i)->IsAlive());
        assert(b.GetEnemyStagger(i) > 0);
        assert(b.GetEnemyWindup(i) <= 0);
        assert(b.GetEnemyStrikeTime(i) <= 0);
        Step(b, p, 17);
        assert(b.GetEnemyStagger(i) == 0);
        std::cout << "heavy attack staggers and recovers PASS\n";
    }
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        PlayerMovement p(b.GetEnemyX(9) - 40, 500, 40, 60);
        assert(b.Skill(p, true, 2));
        Step(b, p, 17);
        assert(b.GetEnemy(9)->GetHealth() < b.GetEnemyMaxHealth(9));
        assert(b.GetEnemyStagger(9) == 0);
        std::cout << "mini-boss stagger immunity PASS\n";
    }
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        assert(b.Interact(WorldMap::CheckpointX(1, 0), 500));
        assert(b.WasRestInteraction());
        assert(!b.Interact(-999, 500));
        assert(!b.WasRestInteraction());
        std::cout << "rest event classification PASS\n";
    }
}
