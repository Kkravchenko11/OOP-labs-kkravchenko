#ifndef MYSTHEAVEN_BATTLE_H_INCLUDED
#define MYSTHEAVEN_BATTLE_H_INCLUDED
#include "GameCatalog.h"
#include "Warrior.h"
#include "Enemy.h"
#include "PlayerMovement.h"
#include "Inventory.h"
#include <iosfwd>

using namespace std;

class Battle
{
  public:
    Battle();
    int GetXP() const
    {
        return experience;
    }
    int GetHeroLevel() const
    {
        return 1 + experience / 100;
    }
    int GetSkillPoints() const
    {
        int earned = experience / 100;
        for (int region = 1; region <= 3; ++region)
            if (IsRegionCleared(region))
                earned += 2;
        return (earned > 15 ? 15 : earned) - bladeRank - vigorRank - guardRank;
    }
    int GetUpgradeRank(int branch) const;
    bool Upgrade(int branch);
    bool ResetUpgrades();
    int GetBladeBonus() const
    {
        return 6 * (bladeRank > 3 ? 3 : bladeRank);
    }
    int GetRegenBonus() const
    {
        return 3 * (vigorRank > 3 ? 3 : vigorRank);
    }
    int GetDodgeCost() const
    {
        return 20 - inventory.GetDodgeDiscount() - (vigorRank >= 4 ? 3 : 0);
    }
    int GetParryCost() const
    {
        return 15 - inventory.GetParryDiscount() - (guardRank >= 4 ? 3 : 0);
    }
    float GetParryWindow() const
    {
        return .24f + .04f * (guardRank > 3 ? 3 : guardRank);
    }
    int GetSkillDiscount() const
    {
        return bladeRank >= 4 ? 3 : 0;
    }

    bool SaveProgress(const char *path, float x) const;
    bool LoadProgress(const char *path, float &x);
    int GetLootCount() const;
    float GetLootX(int index) const;
    int GetLootKind(int index) const;
    float GetLootFeet(int index) const;
    int GetSecretsFound() const;
    int GetTotalSecretsFound() const;
    int GetDefeatedCount() const;
    int GetRunDifficulty() const
    {
        return difficulty;
    }
    bool Interact(float x, float feet);
    bool HasCheckpoint() const;
    float GetCheckpointX() const;
    bool Respawn();
    void Fall();
    bool CanExit(float x) const;
    void SetDifficulty(int value);
    const Inventory &GetInventory() const;
    bool UseItem(int index);
    bool UseElixir();
    bool IsPoisoned() const;
    int GetBossPhase() const;
    int GetBossVisualPhase() const
    {
        return bossLastPhase;
    }
    int GetBossAttack() const;
    float GetBossEffectTime() const;
    float GetBossRadius() const;
    float GetBossDangerLeft() const
    {
        return bossLeft;
    }
    float GetBossDangerRight() const
    {
        return bossRight;
    }
    float GetBossCastProgress() const;
    float GetBossTransition() const
    {
        return bossTransition;
    }
    bool IsBossFacingRight() const
    {
        return bossRightFacing;
    }
    static constexpr int GetBossBladeCount()
    {
        return 3;
    }
    bool HasBossBlade(int index) const;
    float GetBossBladeX(int index) const;
    float GetBossBladeY(int index) const;
    float GetBossBladeAngle(int index) const;
    float GetBossAimX() const
    {
        return bossAimX;
    }
    float GetBossAimY() const
    {
        return bossAimY;
    }
    int GetBossComboStage() const
    {
        return bossComboStage;
    }
    bool IsEnemyEvading(int index) const;
    int GetShadowHealth(int index) const;
    int GetShadowMaxHealth(int index) const;
    float GetShadowWindup(int index) const;
    float GetShadowX(int index) const;
    bool IsShadowMoving(int index) const;
    float GetShadowStrike(int index) const;
    ~Battle();
    int GetEnemyCount() const;
    int GetEnemyRank(int index) const;
    const Enemy *GetEnemy(int index) const;
    float GetEnemyX(int index) const;
    int GetAliveCount() const;
    bool Load(const char *path);
    bool NextLevel();
    bool TravelTo(int number);
    bool HasVisited(int number) const;
    bool ShouldReadStory(float center, float feet) const;
    void MarkStoryRead();
    bool IsRegionCleared(int number) const;
    bool CanTravelTo(int number) const;
    int GetLevelNumber() const;
    int GetEnemyMaxHealth(int index) const;
    bool IsFinished() const;
    void Update(float dt, const PlayerMovement &movement);
    void UpdateVisualTimers(float dt);
    void Attack(const PlayerMovement &movement, bool facingRight);
    void ClearAttackBuffer()
    {
        attackBuffer = 0;
    }
    bool HasBufferedAttack() const
    {
        return attackBuffer > 0;
    }
    unsigned int GetAttackSequence() const
    {
        return attackSequence;
    }
    bool WasRestInteraction() const
    {
        return restInteraction;
    }
    float GetEnemyStagger(int index) const;
    void Charge();
    bool Launch(PlayerMovement &movement, bool facingRight);
    bool Parry();
    bool IsParrying() const
    {
        return parryTime > 0;
    }
    float GetCooldown() const
    {
        return cooldown > 0 ? cooldown : 0;
    }
    float GetParryCooldown() const
    {
        return parryCooldown > 0 ? parryCooldown : 0;
    }
    bool CounterReady() const
    {
        return counterTime > 0;
    }
    float GetEnemyLift(int index) const;
    float GetEnemyFeet(int index) const;
    bool Skill(const PlayerMovement &movement, bool facingRight, int kind);
    int GetSkill() const
    {
        return IsAttacking() ? skill : 0;
    }
    void Spin(const PlayerMovement &movement, bool facingRight);
    static constexpr float GetSpinRadius()
    {
        return 125.0f;
    }
    bool StartDodge(bool facingRight);
    bool IsDodging() const;
    float GetDodgeProgress() const;
    bool IsDodgeRight() const;
    int GetCombo() const;
    bool IsSpinning() const;
    float GetEnemyWindup(int index) const;
    float GetEnemyWindupDuration(int index) const;
    float GetEnemyStrikeDuration(int index) const;
    bool IsEnemyFacingRight(int index) const;
    int GetMiniAttack(int index) const;
    float GetMiniLeft(int index) const;
    float GetMiniRight(int index) const;
    float GetProjectileAngle(int index) const;
    float GetEnemyStrikeTime(int index) const;
    float GetEnemyDeathTime(int index) const;
    bool IsEnemyMoving(int index) const;
    bool HasProjectile(int index) const;
    float GetProjectileX(int index) const;
    float GetProjectileY(int index) const;
    const Warrior *GetPlayer() const;
    const Enemy *GetEnemy() const;
    float GetEnemyX() const;
    bool IsAttacking() const;
    bool IsAttackRight() const;
    bool IsAttackAirborne() const
    {
        return IsAttacking() && attackAirborne;
    }
    float GetParryProgress() const
    {
        return IsParrying() ? 1 - parryTime / GetParryWindow() : 1;
    }
    float GetAttackProgress() const;
    float GetHitTime(int index) const;
    int GetLastDamage(int index) const;
    bool ConsumeImpact();

  private:
    struct Loot
    {
        float x;
        int kind, reward;
        bool taken;
    };
    Loot *loot;
    int lootCount;
    int checkpoint;
    bool checkpointUsed[2];
    void ClearEnemies();
    void AddLoot(float x, int kind, int reward);
    void EnsureSecrets(int level);
    struct ShadowState
    {
        float x, cooldown, windup;
        int health, maxHealth;
        bool moving = false;
        float strike = 0;
    };
    ShadowState shadows[2];
    int bossAttack, bossSequence;
    float bossEffectTime, bossTransition, bossCastDuration, bossLeft, bossRight;
    int bossLastPhase;
    bool bossRightFacing;
    struct BladeState
    {
        float x = 0, y = 0, vx = 0, vy = 0, life = 0, delay = 0;
        bool active = false;
    };
    BladeState bossBlades[3];
    float bossAimX = 0, bossAimY = 0;
    int bossComboStage = 0;
    void SpawnBossBlades(bool second);
    void UpdateBossBlades(float dt, const PlayerMovement &movement);
    void ClearBossBlades();
    void ResetBoss();
    void UpdateBoss(float dt, const PlayerMovement &movement);
    int difficulty;
    GameCatalog catalog;
    Inventory inventory;
    float poisonTime, poisonTick;
    bool DamagePlayer(int amount, DamageType type);
    Warrior *player;
    struct EnemyState
    {
        Enemy *enemy;
        float x;
        float lift = 0, liftSpeed = 0, stagger = 0;
        float cooldown;
        float hitTime;
        int maxHealth, lastDamage;
        float windup;
        float strikeTime, deathTime;
        bool moving;
        bool projectile;
        float projectileX, projectileY, projectileSpeed, projectileLife;
        float projectileVY = 0, windupDuration = 0.32f, strikeDuration = 0.24f;
        float dangerLeft = 0, dangerRight = 0;
        bool facingRight = true;
        int miniAttack = 0, miniSequence = 0;
        float evadeTime = 0, evadeCooldown = 0, evadeDirection = 0;
        unsigned int lastEvadeSequence = 0;
    };

    struct RegionState
    {
        EnemyState *enemies = nullptr;
        Loot *loot = nullptr;
        int enemyCount = 0, lootCount = 0, checkpoint = -1;
        bool checkpointFirst = false, checkpointSecond = false;
    };
    RegionState *regions = new RegionState[4];
    void ClearRegions();
    void ParkRegion();
    void RestoreRegion(int number);
    bool WriteRegions(std::ostream &out) const;
    bool ReadRegions(std::istream &in, int activeLevel, bool legacy);
    EnemyState *enemies;
    int enemyCount;
    int levelNumber;
    bool PrepareLevel(int number);
    void MigrateEncounters(int oldCount);
    float cooldown, regen, attackTime;
    Battle(const Battle &) = delete;
    Battle &operator=(const Battle &) = delete;
    bool attackRight;
    float dodgeTime, comboTime, attackDuration;
    bool dodgeRight, spinning;
    int combo;
    float parryTime = 0, counterTime = 0, parryCooldown = 0;
    int experience = 0, bladeRank = 0, vigorRank = 0, guardRank = 0;
    int storyMask = 0;
    bool attackAirborne = false;
    float attackBuffer = 0;
    bool bufferedRight = true, restInteraction = false;
    unsigned int attackSequence = 0;
    int skill = 0;
    int pendingDamage = 0;
    bool impact = false;
    void ResolveAttack(const PlayerMovement &movement, bool facingRight, bool spin, int damage);
    void PerformAttack(const PlayerMovement &movement, bool facingRight, bool spin);
    bool Overlaps(const PlayerMovement &movement, float left, float right) const;
};

#endif
