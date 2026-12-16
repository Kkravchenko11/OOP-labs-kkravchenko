#include "Battle.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include <cstdio>

using namespace std;

int main()
{
    Battle fresh;
    assert(fresh.Load("data/mystheaven.txt"));
    assert(fresh.GetXP() == 0 && !fresh.Upgrade(0));
    assert(fresh.SaveProgress("/tmp/mh124_old.txt", 100));

    std::ifstream in("/tmp/mh124_old.txt");
    std::ofstream out("/tmp/mh124_legacy.txt");
    std::string line;
    int number = 0;
    while (std::getline(in, line))
    {
        ++number;
        if (line.rfind("PROGRESSION_1", 0) == 0)
            break;
        if (number >= 5 && number <= 8)
            line = "0" + line.substr(line.find(' '));
        out << line << '\n';
    }
    out.close();
    in.close();
    Battle b;
    float x;
    assert(b.LoadProgress("/tmp/mh124_legacy.txt", x));
    assert(b.GetXP() == 100 && b.GetHeroLevel() == 2 && b.GetSkillPoints() == 1);
    assert(!b.Upgrade(2));
    assert(b.Upgrade(0));
    assert(b.GetSkillPoints() == 0 && !b.Upgrade(1));
    assert(b.SaveProgress("/tmp/mh124_new.txt", 100));
    Battle c;
    assert(c.LoadProgress("/tmp/mh124_new.txt", x));
    assert(c.GetXP() == 100 && c.GetUpgradeRank(0) == 1 && c.GetSkillPoints() == 0);
    c.Fall();
    assert(c.Respawn());
    assert(c.GetUpgradeRank(0) == 1);
    assert(c.Load("data/mystheaven.txt"));
    assert(c.GetXP() == 0 && c.GetUpgradeRank(0) == 0);
    std::cout << "legacy migration, purchase, persistence, respawn, new game PASS\n";
}
