#ifndef MYSTHEAVEN_INVENTORY_H_INCLUDED
#define MYSTHEAVEN_INVENTORY_H_INCLUDED
#include "Warrior.h"
#include <iosfwd>

using namespace std;

class Inventory
{
  public:
    Inventory();
    bool WriteState(std::ostream &out) const;
    bool ReadState(std::istream &in, Warrior &player);
    void SetDifficulty(int value);
    ~Inventory();
    bool Load(const char *path, const Warrior &player);
    void Grant(int level, int enemyIndex);
    void AddPotion();
    int GetCount() const;
    bool Describe(int index, char *text, int size) const;
    bool Use(int index, Warrior &player);
    bool Heal(Warrior &player);
    void Update(float dt);
    int ModifyDamage(int damage, int combo, const Warrior &player) const;
    int ReduceDamage(int damage, DamageType type) const;
    int GetPoisonResistance() const;
    int GetWeaponId() const;
    int GetEquippedPower(EquipmentKind kind) const;
    const char *GetEquippedName(EquipmentKind kind) const;
    struct ItemInfo
    {
        int id, power, extra, rarity;
        EquipmentKind kind;
        const char *name;
        const char *passive;
        bool equipped;
    };
    bool GetItemInfo(int index, ItemInfo &info) const;
    int GetEquippedId(EquipmentKind kind) const;
    int GetHitRefund(int combo, int skill, bool spinning) const;
    int GetParryRefund() const;
    int GetDodgeDiscount() const;
    int GetParryDiscount() const;
    int GetResistance(DamageType type) const;
    bool Compare(int index, int &power, int &current, EquipmentKind &kind) const;

  private:
    struct Entry
    {
        Equipment item;
        int id, level, enemyIndex, extra, quantity;
        bool granted;
    };
    Entry *entries;
    int count;
    int difficulty;
    int weapon, armor, amulet;
    float buffTime;
    int baseMaxHealth;
    int FindId(int id) const;
    int VisibleIndex(int index) const;
    bool Add(const Entry &entry);
    Inventory(const Inventory &) = delete;
    Inventory &operator=(const Inventory &) = delete;
};

#endif
