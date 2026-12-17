#include "Battle.h"
#include <cassert>
#include <fstream>
#include <cstdio>
#include <cstring>

using namespace std;

int main()
{
    Battle b;
    assert(b.Load("data/mystheaven.txt"));
    int xp = 0;
    for (int i=1;i<=3;++i) {
        for (int j=0;j<b.GetEnemyCount();++j) {
            xp += 25*(1+b.GetEnemyRank(j));
            const_cast<Enemy*>(b.GetEnemy(j))->SetHealth(0);
        }
        assert(b.GetSkillPoints()==2*i);
        assert(b.NextLevel());
    }
    assert(xp==975);
    assert(b.SaveProgress("tree_base.txt",100));
    {
        std::ifstream in("tree_base.txt");
        std::ofstream out("tree_test.txt");
        char line[8192]{};
        while(in.getline(line, sizeof line))
            out<<(std::strncmp(line, "PROGRESSION_1", sizeof "PROGRESSION_1" - 1) == 0 ? "PROGRESSION_1 975 0 0 0" : line)<<'\n';
    }
    float x;
    assert(b.LoadProgress("tree_test.txt",x));
    assert(b.GetSkillPoints()==15);
    for(int branch=0;branch<3;++branch)
        for(int i=0;i<5;++i)
            assert(b.Upgrade(branch));
    assert(b.SaveProgress("tree_test.txt",100));
    assert(b.LoadProgress("tree_test.txt",x));
    assert(b.GetSkillPoints()==0);
    assert(b.ResetUpgrades() && b.GetSkillPoints()==15);
    std::remove("tree_base.txt");
    std::remove("tree_test.txt");
    std::puts("15 ranks before boss and save roundtrip PASS");
}
