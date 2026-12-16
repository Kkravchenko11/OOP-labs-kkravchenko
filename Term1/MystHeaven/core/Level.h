#ifndef MYSTHEAVEN_LEVEL_H_INCLUDED
#define MYSTHEAVEN_LEVEL_H_INCLUDED
#include "ComputerGame.h"
#include <cstddef>

using namespace std;

class Level : public ComputerGame
{
  public:
    Level(const char *title, const char *developer, int releaseYear, int number,
          const char *levelName, int difficulty, int timeLimitSeconds);

    void SetLevelName(const char *levelName);
    const char *GetName() const override;

    int GetNumber() const;
    int GetDifficulty() const;
    int GetTimeLimitSeconds() const;

    void SetNumber(int number);
    void SetDifficulty(int difficulty);
    void SetTimeLimitSeconds(int timeLimitSeconds);

    bool HasDifficulty(int difficulty) const;

    const char *KindTag() const override;
    void Describe(char *buffer, int size) const override;
    void ToFileString(char *buffer, int size) const override;

  private:
    int number;
    char levelName[NAME_SIZE];
    int difficulty;
    int timeLimitSeconds;
};

#endif
