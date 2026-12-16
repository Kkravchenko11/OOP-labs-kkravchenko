#ifndef MYSTHEAVEN_GAMECATALOG_H_INCLUDED
#define MYSTHEAVEN_GAMECATALOG_H_INCLUDED
#include "ComputerGame.h"
#include <cstddef>

using namespace std;

class GameCatalog
{
  public:
    GameCatalog();
    ~GameCatalog();

    void Add(ComputerGame *item);
    bool Replace(int index, ComputerGame *item);
    bool Remove(int index);
    void Clear();

    int GetCount() const;
    const ComputerGame *Get(int index) const;
    ComputerGame *Get(int index);

    void DescribeAll(char *buffer, int size) const;

    int FindByName(const char *text, int *foundIndexes, int maxFound) const;
    int FindByEntityType(EntityType type, int *foundIndexes, int maxFound) const;
    int FindEnemiesByLevel(int levelNumber, int *foundIndexes, int maxFound) const;
    int FindLevelsByDifficulty(int difficulty, int *foundIndexes, int maxFound) const;

  private:
    GameCatalog(const GameCatalog &other);
    GameCatalog &operator=(const GameCatalog &other);

    ComputerGame **items;
    int count;
    int capacity;
};

#endif
