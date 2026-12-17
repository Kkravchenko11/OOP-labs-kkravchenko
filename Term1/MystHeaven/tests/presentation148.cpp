#include "Battle.h"
#include "WorldMap.h"
#include <cassert>
#include <cstdio>
#include <iostream>

using namespace std;

int main(){
    Battle b;
    b.SetDifficulty(2);
    assert(b.Load("data/mystheaven.txt"));
    assert(b.GetRunDifficulty()==2 && b.GetDefeatedCount()==0 && b.GetTotalSecretsFound()==0);
    int defeated=0;
    for(int level=1;level<=4;++level){
        if(level<4){assert(b.Interact(WorldMap::SecretX(level,0),WorldMap::SecretFeet(0)));assert(b.GetTotalSecretsFound()==level);}
        for(int i=0;i<b.GetEnemyCount();++i){const_cast<Enemy*>(b.GetEnemy(i))->SetHealth(0);++defeated;}
        assert(b.IsRegionCleared(level));assert(b.GetDefeatedCount()==defeated);
        assert(b.SaveProgress("presentation148_save.txt",100));
        Battle loaded;float x=0;assert(loaded.LoadProgress("presentation148_save.txt",x));
        assert(loaded.GetDefeatedCount()==defeated && loaded.GetTotalSecretsFound()==b.GetTotalSecretsFound());
        assert(loaded.GetRunDifficulty()==2);
        assert(loaded.IsFinished()==(level==4));
        if(level<4)assert(b.NextLevel());
    }
    assert(defeated==31 && b.IsFinished());
    std::remove("presentation148_save.txt");
    std::cout<<"Journey record: 31 enemies, 3 secrets, all four chapters and difficulty persisted across save/load: PASS\n";
}
