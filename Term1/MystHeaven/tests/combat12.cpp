#include "Battle.h"
#include <cassert>
#include <iostream>

using namespace std;

int main()
{
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        PlayerMovement p(b.GetEnemyX(0) - 45, 500, 40, 60);
        assert(b.Launch(p, true));
        for (int i = 0; i < 20; ++i)
            b.Update(1.f / 60, p);
        assert(b.GetEnemyLift(0) > 0);
        p.Jump();
        int hp = b.GetEnemy(0)->GetHealth();
        for (int i = 0; i < 5; ++i)
        {
            p.Update(1.f / 60, false, false, 6000);
            b.Update(1.f / 60, p);
        }
        b.Attack(p, true);
        for (int i = 0; i < 12; ++i)
        {
            p.Update(1.f / 60, false, false, 6000);
            b.Update(1.f / 60, p);
        }
        assert(b.GetEnemy(0)->GetHealth() < hp);
        std::cout << "launch and air hit PASS\n";
    }
    {
        Battle b;
        assert(b.Load("data/mystheaven.txt"));
        PlayerMovement p(b.GetEnemyX(0) - 20, 500, 40, 60);
        for (int i = 0; i < 60 && b.GetEnemyWindup(0) <= 0; ++i)
            b.Update(1.f / 60, p);
        assert(b.GetEnemyWindup(0) > 0);
        while (b.GetEnemyWindup(0) > .15f)
            b.Update(1.f / 60, p);
        int hp = b.GetPlayer()->GetHealth();
        assert(b.Parry());
        for (int i = 0; i < 12; ++i)
            b.Update(1.f / 60, p);
        assert(b.GetPlayer()->GetHealth() == hp);
        assert(b.CounterReady());
        b.Attack(p, true);
        assert(b.GetSkill() == 4);
        assert(!b.CounterReady());
        std::cout << "parry and counter PASS\n";
    }
}
