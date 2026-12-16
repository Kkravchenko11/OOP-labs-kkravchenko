#include "Battle.h"
#include <cassert>
#include <iostream>

using namespace std;

static void Tick(Battle &b, const PlayerMovement &p, int n)
{
    for (int i = 0; i < n; ++i)
        b.Update(1.f / 60, p);
}
int main()
{
    assert(Battle::GetSpinRadius() == 125.f);
    for (int d = 0; d < 3; ++d)
    {
        Battle b;
        b.SetDifficulty(d);
        assert(b.Load("data/mystheaven.txt"));
        PlayerMovement p(b.GetEnemyX(0) - 45, 500, 40, 60);
        const int hp = b.GetEnemy(0)->GetHealth();
        assert(b.Launch(p, true));
        Tick(b, p, 8);
        assert(b.GetEnemy(0)->GetHealth() == hp);
        assert(b.IsAttacking());
        Tick(b, p, 4);
        assert(b.GetEnemy(0)->GetHealth() < hp);
        assert(b.GetEnemyLift(0) > 0 || !b.GetEnemy(0)->IsAlive());
        Tick(b, p, 7);
        assert(b.IsAttacking());
        Tick(b, p, 5);
        assert(!b.IsAttacking());
        Tick(b, p, 2);
        assert(b.GetPlayer()->IsAlive());
        b.Attack(p, true);
        assert(b.IsAttacking());
        std::cout << "U duration, delayed impact, recovery, difficulty " << d << " PASS\n";
    }
    for (bool face : {false, true})
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));

        const float ex = b.GetEnemyX(0);
        PlayerMovement p(face ? ex - 160 : ex + 160, 500, 40, 60);
        const int hp = b.GetEnemy(0)->GetHealth();
        b.Spin(p, face);
        assert(b.IsSpinning());
        Tick(b, p, 13);
        assert(b.GetEnemy(0)->GetHealth() == hp);
        const float center = p.GetX() + 20;
        const float distance = face ? b.GetEnemyX(0) - center : center - (b.GetEnemyX(0) + 40);
        assert(distance > 110.f && distance < 125.f);
        Tick(b, p, 2);
        assert(b.GetEnemy(0)->GetHealth() < hp);
        std::cout << "Q reach " << face << " PASS\n";
    }
}
