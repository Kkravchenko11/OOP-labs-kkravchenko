#pragma once
#include "GameCatalog.h"
#include "Warrior.h"
#include "Enemy.h"
#include "PlayerMovement.h"
#include "Inventory.h"

class Battle
{
public:
    Battle();
    bool SaveProgress(const char* path, float x) const;
    bool LoadProgress(const char* path, float& x);
    int GetLootCount() const;
    float GetLootX(int index) const;
    int GetLootKind(int index) const;
    bool Interact(float x,float feet);
    bool HasCheckpoint() const;
    float GetCheckpointX() const;
    bool Respawn();
    void Fall();
    bool CanExit(float x) const;
    void SetDifficulty(int value);
    const Inventory& GetInventory() const;
    bool UseItem(int index);
    bool UseElixir();
    bool IsPoisoned() const;
    int GetBossPhase() const;
    int GetBossAttack() const;
    float GetBossEffectTime() const;
    float GetBossRadius() const;
    int GetShadowHealth(int index) const;
    float GetShadowX(int index) const;
    ~Battle();
    int GetEnemyCount() const;
    const Enemy* GetEnemy(int index) const;
    float GetEnemyX(int index) const;
    int GetAliveCount() const;
    bool Load(const char* path);
    bool NextLevel();
    int GetLevelNumber() const;
    int GetEnemyMaxHealth(int index) const;
    bool IsFinished() const;
    void Update(float dt, const PlayerMovement& movement);
    void UpdateVisualTimers(float dt);
    void Attack(const PlayerMovement& movement, bool facingRight);
    void Charge();
    void Spin(const PlayerMovement& movement, bool facingRight);
    bool StartDodge(bool facingRight);
    bool IsDodging() const;
    float GetDodgeProgress() const;
    bool IsDodgeRight() const;
    int GetCombo() const;
    bool IsSpinning() const;
    float GetEnemyWindup(int index) const;
    float GetEnemyStrikeTime(int index) const;
    float GetEnemyDeathTime(int index) const;
    bool IsEnemyMoving(int index) const;
    bool HasProjectile(int index) const;
    float GetProjectileX(int index) const;
    float GetProjectileY(int index) const;
    const Warrior* GetPlayer() const;
    const Enemy* GetEnemy() const;
    float GetEnemyX() const;
    bool IsAttacking() const;
    bool IsAttackRight() const;
    float GetAttackProgress() const;
    float GetHitTime(int index) const;
private:
    struct Loot {float x; int kind, reward; bool taken;};
    Loot* loot;
    int lootCount;
    int checkpoint;
    bool checkpointUsed[2];
    void ClearEnemies();
    void AddLoot(float x,int kind,int reward);
    struct ShadowState { float x, cooldown; int health; };
    ShadowState shadows[2];
    int bossAttack, bossSequence;
    float bossEffectTime;
    void ResetBoss();
    void UpdateBoss(float dt, const PlayerMovement& movement);
    int difficulty;
    GameCatalog catalog;
    Inventory inventory;
    float poisonTime, poisonTick;
    void DamagePlayer(int amount, DamageType type);
    Warrior* player;
    struct EnemyState
    {
        Enemy* enemy;
        float x;
        float cooldown;
        float hitTime;
        int maxHealth;
        float windup;
        float strikeTime, deathTime;
        bool moving;
        bool projectile;
        float projectileX, projectileY, projectileSpeed, projectileLife;
    };
    EnemyState* enemies;
    int enemyCount;
    int levelNumber;
    bool PrepareLevel(int number);
    float cooldown, regen, attackTime;
    Battle(const Battle&) = delete;
    Battle& operator=(const Battle&) = delete;
    bool attackRight;
    float dodgeTime, comboTime, attackDuration;
    bool dodgeRight, spinning;
    int combo;
    void PerformAttack(const PlayerMovement& movement, bool facingRight, bool spin);
    bool Overlaps(const PlayerMovement& movement, float left, float right) const;
};
