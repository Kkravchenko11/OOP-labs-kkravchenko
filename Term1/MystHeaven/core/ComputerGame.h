#ifndef MYSTHEAVEN_COMPUTERGAME_H_INCLUDED
#define MYSTHEAVEN_COMPUTERGAME_H_INCLUDED
#include "GameTypes.h"
#include "TextUtils.h"
#include <cstddef>

using namespace std;

class ComputerGame
{
  public:
    ComputerGame(EntityType entityType = ENTITY_GAME, const char *title = "",
                 const char *developer = "", int releaseYear = 0);
    virtual ~ComputerGame();

    EntityType GetEntityType() const;
    const char *GetTitle() const;
    const char *GetDeveloper() const;
    int GetReleaseYear() const;

    void SetEntityType(EntityType entityType);
    void SetTitle(const char *title);
    void SetDeveloper(const char *developer);
    void SetReleaseYear(int releaseYear);

    virtual const char *GetName() const;
    virtual const char *KindTag() const;
    virtual void Describe(char *buffer, int size) const;
    virtual void ToFileString(char *buffer, int size) const;

  private:
    EntityType entityType;
    char title[NAME_SIZE];
    char developer[NAME_SIZE];
    int releaseYear;
};

#endif
