#pragma once
#include "Warrior.h"
#include <iosfwd>

class Inventory
{
public:
    Inventory();
    bool WriteState(std::ostream& out) const;
    bool ReadState(std::istream& in, Warrior& player);
    void SetDifficulty(int value);
    ~Inventory();
    bool Load(const char* path, const Warrior& player);
    void Grant(int level, int enemyIndex);
    void AddPotion();
    int GetCount() const;
    bool Describe(int index, char* text, int size) const;
    bool Use(int index, Warrior& player);
    bool Heal(Warrior& player);
    void Update(float dt);
    int ModifyDamage(int damage, int combo, const Warrior& player) const;
    int ReduceDamage(int damage, DamageType type) const;
    int GetPoisonResistance() const;
private:
    struct Entry
    {
        Equipment item;
        int id, level, enemyIndex, extra, quantity;
        bool granted;
    };
    Entry* entries;
    int count;
    int difficulty;
    int weapon, armor, amulet;
    float buffTime;
    int baseMaxHealth;
    int FindId(int id) const;
    int VisibleIndex(int index) const;
    bool Add(const Entry& entry);
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;
};
