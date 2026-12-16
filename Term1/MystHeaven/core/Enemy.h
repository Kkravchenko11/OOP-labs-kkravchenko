#ifndef MYSTHEAVEN_ENEMY_H_INCLUDED
#define MYSTHEAVEN_ENEMY_H_INCLUDED
#include "ComputerGame.h"
#include <cstddef>

using namespace std;

class Enemy : public ComputerGame
{
  public:
    Enemy(const char *title, const char *developer, int releaseYear, const char *enemyName,
          EnemyType enemyType, IntelligenceLevel intelligence, DamageType damageType, int health,
          int damage, const char *dialogue, int levelNumber = 1);

    void SetEnemyName(const char *enemyName);
    const char *GetName() const override;

    EnemyType GetEnemyType() const;
    IntelligenceLevel GetIntelligence() const;
    DamageType GetDamageType() const;
    int GetHealth() const;
    int GetDamage() const;
    const char *GetDialogue() const;

    int GetLevelNumber() const;
    void SetLevelNumber(int levelNumber);

    void SetEnemyType(EnemyType enemyType);
    void SetIntelligence(IntelligenceLevel intelligence);
    void SetDamageType(DamageType damageType);
    void SetHealth(int health);
    void SetDamage(int damage);
    void SetDialogue(const char *dialogue);

    void LoadData(EnemyType enemyType, IntelligenceLevel intelligence, DamageType damageType,
                  int health, int damage);

    void TakeDamage(int amount);
    bool IsAlive() const;

    const char *KindTag() const override;
    void Describe(char *buffer, int size) const override;
    void ToFileString(char *buffer, int size) const override;

  private:
    char enemyName[NAME_SIZE];
    EnemyType enemyType;
    IntelligenceLevel intelligence;
    DamageType damageType;
    int levelNumber;
    int health;
    int damage;
    char dialogue[TEXT_SIZE];
};

#endif
