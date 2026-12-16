#ifndef MYSTHEAVEN_EQUIPMENT_H_INCLUDED
#define MYSTHEAVEN_EQUIPMENT_H_INCLUDED
#include "GameTypes.h"
#include "TextUtils.h"
#include <cstddef>

using namespace std;

class Equipment
{
  public:
    Equipment(EquipmentKind kind = EQUIP_WEAPON, const char *name = "", int power = 0);

    EquipmentKind GetKind() const;
    const char *GetName() const;
    int GetPower() const;

    void SetKind(EquipmentKind kind);
    void SetName(const char *name);
    void SetPower(int power);

    void Describe(char *buffer, int size) const;
    void ToFileString(char *buffer, int size) const;
    static Equipment FromFileString(const char *text);

  private:
    EquipmentKind kind;
    char name[NAME_SIZE];
    int power;
};

#endif
