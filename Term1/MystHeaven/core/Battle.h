#pragma once
#include "GameCatalog.h"
#include "Warrior.h"
#include "Enemy.h"
#include "PlayerMovement.h"
#include "Inventory.h"
#include <iosfwd>

class Battle
{
public:
    Battle();
    bool SaveProgress(const char* path, float x) const;
    bool LoadProgress(const char* path, float& x);
    int GetLootCount() const;
    float GetLootX(int index) const;
    int GetLootKind(int index) const;
    float GetLootFeet(int index) const;
    int GetSecretsFound() const;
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
    bool TravelTo(int number);
    bool HasVisited(int number) const;
    bool IsRegionCleared(int number) const;
    bool CanTravelTo(int number) const;
    int GetLevelNumber() const;
    int GetEnemyMaxHealth(int index) const;
    bool IsFinished() const;
    void Update(float dt, const PlayerMovement& movement);
    void UpdateVisualTimers(float dt);
    void Attack(const PlayerMovement& movement, bool facingRight);
    void Charge();
    bool Launch(PlayerMovement& movement, bool facingRight);
    bool Parry();
    bool IsParrying() const { return parryTime>0; }
    bool CounterReady() const { return counterTime>0; }
    float GetEnemyLift(int index) const;
    bool Skill(const PlayerMovement& movement, bool facingRight, int kind);
    int GetSkill() const { return IsAttacking() ? skill : 0; }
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
    int GetLastDamage(int index) const;
    bool ConsumeImpact();
private:
    struct Loot {float x; int kind, reward; bool taken;};
    Loot* loot;
    int lootCount;
    int checkpoint;
    bool checkpointUsed[2];
    void ClearEnemies();
    void AddLoot(float x,int kind,int reward);
    void EnsureSecrets(int level);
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
    bool DamagePlayer(int amount, DamageType type);
    Warrior* player;
    struct EnemyState
    {
        Enemy* enemy;
        float x;
        float lift=0, liftSpeed=0;
        float cooldown;
        float hitTime;
        int maxHealth, lastDamage;
        float windup;
        float strikeTime, deathTime;
        bool moving;
        bool projectile;
        float projectileX, projectileY, projectileSpeed, projectileLife;
    };
    // Each inactive region owns its enemy and loot arrays.
    struct RegionState {
        EnemyState* enemies = nullptr;
        Loot* loot = nullptr;
        int enemyCount = 0, lootCount = 0, checkpoint = -1;
        bool checkpointFirst = false, checkpointSecond = false;
    };
    RegionState* regions = new RegionState[4];
    void ClearRegions();
    void ParkRegion();
    void RestoreRegion(int number);
    bool WriteRegions(std::ostream& out) const;
    bool ReadRegions(std::istream& in, int activeLevel);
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
    float parryTime=0, counterTime=0, parryCooldown=0;
    int skill = 0;
    int pendingDamage = 0;
    bool impact = false;
    void ResolveAttack(const PlayerMovement& movement, bool facingRight, bool spin, int damage);
    void PerformAttack(const PlayerMovement& movement, bool facingRight, bool spin);
    bool Overlaps(const PlayerMovement& movement, float left, float right) const;
};
