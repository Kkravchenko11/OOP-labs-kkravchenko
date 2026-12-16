#include "Battle.h"
#include "WorldMap.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <iostream>

using namespace std;

static void Tick(Battle &b, const PlayerMovement &p, int frames)
{
    for (int i = 0; i < frames; ++i)
        b.Update(1.f / 60, p);
}
int main()
{
    for (int difficulty = 0; difficulty < 3; ++difficulty)
    {
        Battle b;
        b.SetDifficulty(difficulty);
        assert(b.Load("data/mystheaven.txt"));
        auto *w = const_cast<Warrior *>(b.GetPlayer());
        PlayerMovement p(b.GetEnemyX(0) - 45, 500, 40, 60);
        w->SetStamina(29);
        assert(!b.Skill(p, true, 1));
        assert(w->GetStamina() == 29);
        w->SetStamina(100);
        assert(b.Skill(p, true, 1));
        assert(w->GetStamina() == 70);
        assert(b.GetSkill() == 1);
        assert(!b.Skill(p, true, 2));
        Tick(b, p, 40);
        assert(!b.IsAttacking());
        Tick(b, p, 30);
        w->SetStamina(100);
        assert(b.Skill(p, true, 2));
        assert(w->GetStamina() == 60);
        assert(b.GetSkill() == 2);
        Tick(b, p, 80);
        w->SetHealth(w->GetMaxHealth());
        w->SetStamina(100);
        assert(b.Parry());
        assert(w->GetStamina() == 85);
        assert(!b.Parry());
        Tick(b, p, 60);
        w->SetHealth(w->GetMaxHealth());
        w->SetStamina(100);
        assert(b.StartDodge(true));
        assert(w->GetStamina() == 80);
        assert(!b.StartDodge(true));
        Tick(b, p, 40);

        PlayerMovement m(100, 500, 40, 60);
        m.SetLevel(1);
        for (int j = 0; j < 60; ++j)
            m.Update(1.f / 60, false, true, WorldMap::Width(1));
        assert(std::abs(m.GetX() - 360) < .1f);
        assert(b.SaveProgress("release1210_save.txt", 100));
        Battle loaded;
        float x;
        assert(loaded.LoadProgress("release1210_save.txt", x));
        assert(x == 100 && loaded.GetXP() == b.GetXP());
        assert(!loaded.SaveProgress("release1210_bad/path.txt", 100));
        std::remove("release1210_save.txt");
        std::cout
            << "difficulty " << difficulty
            << ": T/Y stamina and cooldown, parry, dodge, movement, save and failed save PASS\n";
    }
}
