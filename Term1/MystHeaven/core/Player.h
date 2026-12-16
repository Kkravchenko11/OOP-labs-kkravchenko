#ifndef MYSTHEAVEN_PLAYER_H_INCLUDED
#define MYSTHEAVEN_PLAYER_H_INCLUDED
#include "ComputerGame.h"
#include "Equipment.h"
#include <cstddef>

using namespace std;

class Player : public ComputerGame
{
  public:
    Player(const Player &other);
    Player &operator=(const Player &other);
    virtual ~Player();

    void SetName(const char *name);
    const char *GetName() const override;

    int GetHealth() const;
    int GetMaxHealth() const;
    int GetStamina() const;
    int GetMaxStamina() const;
    int GetMadness() const;

    void SetHealth(int health);
    void SetMaxHealth(int maxHealth);
    void SetStamina(int stamina);
    void SetMaxStamina(int maxStamina);
    void SetMadness(int madness);

    int GetEquipmentCount() const;
    const Equipment &GetEquipment(int index) const;
    void AddEquipment(const Equipment &item);
    void ClearEquipment();
    void EquipWeapon(const Equipment &item);
    int GetWeaponPower() const;
    void LoadGearFromString(const char *text);

    void LoadData(int health, int stamina, int madness, const Equipment *items, int count);

    void TakeDamage(int amount);
    void Heal(int amount);
    void AddMadness(int amount);
    bool IsAlive() const;

    void Describe(char *buffer, int size) const override;

  protected:
    Player(const char *title, const char *developer, int releaseYear, const char *name,
           int maxHealth, int maxStamina);

    void AppendStats(char *buffer, int size) const;
    void AppendStatsToFile(char *buffer, int size) const;
    void AppendGearToFile(char *buffer, int size) const;

  private:
    void CopyFrom(const Player &other);

    char name[NAME_SIZE];
    int health;
    int maxHealth;
    int stamina;
    int maxStamina;
    int madness;
    Equipment *gear;
    int gearCount;
    int gearCapacity;
};

#endif
