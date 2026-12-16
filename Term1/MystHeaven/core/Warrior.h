#ifndef MYSTHEAVEN_WARRIOR_H_INCLUDED
#define MYSTHEAVEN_WARRIOR_H_INCLUDED
#include "Player.h"
#include <cstddef>

using namespace std;

class Warrior : public Player
{
  public:
    Warrior(const char *title, const char *developer, int releaseYear, const char *name,
            int maxHealth, int maxStamina);

    int GetExceed() const;
    void SetExceed(int exceed);
    static int GetMaxExceed();

    bool RevExceed();
    int Strike();

    const char *KindTag() const override;
    void Describe(char *buffer, int size) const override;
    void ToFileString(char *buffer, int size) const override;

  private:
    int exceed;
};

#endif
