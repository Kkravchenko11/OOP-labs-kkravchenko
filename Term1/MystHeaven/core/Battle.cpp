#include "Battle.h"
#include "FileManager.h"
#include "Story.h"
#include "WorldMap.h"
#include <fstream>
#include <cstdio>
#include <cmath>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

using namespace std;

#endif

Battle::Battle()
    : loot(nullptr), lootCount(0), checkpoint(-1), checkpointUsed{false, false}, difficulty(1),
      poisonTime(0), poisonTick(0), player(nullptr), enemies(nullptr), enemyCount(0),
      levelNumber(1), cooldown(0), regen(0), attackTime(0), attackRight(true), dodgeTime(0),
      comboTime(0), attackDuration(0.2f), dodgeRight(true), spinning(false), combo(0)
{
    ResetBoss();
}

void Battle::SetDifficulty(int value)
{
    difficulty = value >= 0 && value <= 2 ? value : 1;
}

Battle::~Battle()
{
    ClearEnemies();
    delete[] loot;
    ClearRegions();
    delete[] regions;
}
void Battle::ClearEnemies()
{
    for (int i = 0; i < enemyCount; ++i)
        delete (enemies + i)->enemy;
    delete[] enemies;
    enemies = nullptr;
    enemyCount = 0;
}

bool Battle::Load(const char *path)
{
    experience = bladeRank = vigorRank = guardRank = 0;
    storyMask = 0;
    ClearEnemies();
    ClearRegions();
    delete[] loot;
    loot = nullptr;
    lootCount = 0;
    checkpoint = -1;
    enemies = nullptr;
    enemyCount = 0;
    player = nullptr;
    levelNumber = 1;
    catalog.Clear();
    cooldown = regen = attackTime = dodgeTime = comboTime = 0;
    pendingDamage = 0;
    impact = false;
    ClearAttackBuffer();
    restInteraction = false;
    parryTime = counterTime = parryCooldown = 0;
    combo = 0;
    spinning = false;
    attackRight = true;
    if (FileManager::Load(catalog, path) < 0)
        return false;
    for (int i = 0; i < catalog.GetCount(); ++i)
    {
        if (!player)
            player = dynamic_cast<Warrior *>(catalog.Get(i));
    }
    poisonTime = poisonTick = 0;
    if (player)
    {
        if (difficulty == 0)
        {
            player->SetMaxHealth(125);
            player->SetHealth(125);
        }
    }
    inventory.SetDifficulty(difficulty);
    if (player == nullptr || !inventory.Load("data/items.txt", *player) || !PrepareLevel(1))
    {
        player = nullptr;
        return false;
    }
    return true;
}

bool Battle::PrepareLevel(int number)
{
    int count = 0;
    for (int i = 0; i < catalog.GetCount(); ++i)
    {
        Enemy *candidate = dynamic_cast<Enemy *>(catalog.Get(i));
        if (candidate && candidate->GetLevelNumber() == number)
            ++count;
    }
    if (count == 0)
        return false;
    int originalCount = count;
    if (number != 4)
        count = count * 2 + 2;
    EnemyState *next = new EnemyState[count];
    int index = 0;
    for (int i = 0; i < catalog.GetCount(); ++i)
    {
        Enemy *candidate = dynamic_cast<Enemy *>(catalog.Get(i));
        if (candidate && candidate->GetLevelNumber() == number)
        {
            EnemyState *state = next + index;
            state->enemy = new Enemy(*candidate);
            state->x = WorldMap::EnemyX(number, index);
            state->cooldown = 0;
            state->hitTime = 0;
            state->lastDamage = 0;
            state->strikeTime = state->deathTime = 0;
            state->moving = false;
            state->windup = 0;
            state->projectile = false;
            state->projectileX = state->projectileY = state->projectileSpeed =
                state->projectileLife = 0;
            state->enemy->SetHealth(candidate->GetHealth() *
                                    (difficulty == 0 ? 80 : (difficulty == 2 ? 125 : 100)) / 100);
            state->maxHealth = state->enemy->GetHealth();
            ++index;
        }
    }
    if (number != 4)
        for (int i = 0; i < originalCount; ++i)
        {
            EnemyState *dest = next + originalCount + i;
            *dest = *(next + i);
            dest->enemy = new Enemy(*(next + i)->enemy);
            dest->x = WorldMap::EnemyX(number, originalCount + i);
        }
    if (number != 4)
    {
        static const char *const eliteNames[] = {"Ashguard Sentinel", "Sanctuary Inquisitor",
                                                 "Thornblade"};
        static const char *const miniNames[] = {"Ember Warden", "Abyssal Knight",
                                                "Thornheart Guardian"};
        for (int rank = 0; rank < 2; ++rank)
        {
            const int idx = originalCount * 2 + rank;
            EnemyState &e = *(next + idx);
            e = *(next + (rank == 0 && number == 2 ? 3 : 1));
            e.enemy = new Enemy(*e.enemy);
            e.enemy->SetEnemyName(rank == 0 ? *(eliteNames + number - 1)
                                            : *(miniNames + number - 1));
            e.enemy->SetIntelligence(INTEL_HIGH);
            e.enemy->SetEnemyType(rank == 0 ? (number == 2 ? ENEMY_HERETIC : ENEMY_MONSTER)
                                            : ENEMY_CONSTRUCT);
            e.enemy->SetDamageType(rank == 0 && number == 2 ? DAMAGE_MAGIC : DAMAGE_PHYSICAL);
            e.enemy->SetHealth((rank == 0 ? 100 + 25 * (number - 1) : 150 + 35 * (number - 1)) *
                               (difficulty == 0   ? 80
                                : difficulty == 2 ? 125
                                                  : 100) /
                               100);
            e.enemy->SetDamage(rank == 0 ? 15 + 4 * (number - 1) : 20 + 4 * (number - 1));
            e.maxHealth = e.enemy->GetHealth();
            e.x = WorldMap::EnemyX(number, idx);
            e.cooldown = .7f;
        }
    }
    ClearEnemies();
    enemies = next;
    delete[] loot;
    loot = nullptr;
    lootCount = 0;
    checkpoint = -1;
    *checkpointUsed = false;
    *(checkpointUsed + 1) = false;
    if (number != 4)
    {
        AddLoot(320, 1, -1);
        AddLoot(WorldMap::Width(number) * 0.5f - 180, 2, -1);
        AddLoot(WorldMap::Width(number) - 400, 1, -1);
    }
    EnsureSecrets(number);
    enemyCount = count;
    levelNumber = number;
    ResetBoss();
    poisonTime = poisonTick = 0;
    cooldown = regen = attackTime = dodgeTime = comboTime = 0;
    pendingDamage = 0;
    impact = false;
    ClearAttackBuffer();
    restInteraction = false;
    parryTime = counterTime = parryCooldown = 0;
    combo = 0;
    spinning = false;
    return true;
}

void Battle::ClearRegions()
{
    for (int n = 0; n < 4; ++n)
    {
        RegionState &r = *(regions + n);
        for (int i = 0; i < r.enemyCount; ++i)
            delete (r.enemies + i)->enemy;
        delete[] r.enemies;
        delete[] r.loot;
        r = RegionState{};
    }
}
void Battle::ParkRegion()
{
    RegionState &r = *(regions + levelNumber - 1);
    r.enemies = enemies;
    r.enemyCount = enemyCount;
    r.loot = loot;
    r.lootCount = lootCount;
    r.checkpoint = checkpoint;
    r.checkpointFirst = *checkpointUsed;
    r.checkpointSecond = *(checkpointUsed + 1);
    enemies = nullptr;
    enemyCount = 0;
    loot = nullptr;
    lootCount = 0;
}
void Battle::RestoreRegion(int number)
{
    RegionState &r = *(regions + number - 1);
    enemies = r.enemies;
    enemyCount = r.enemyCount;
    loot = r.loot;
    lootCount = r.lootCount;
    checkpoint = r.checkpoint;
    *checkpointUsed = r.checkpointFirst;
    *(checkpointUsed + 1) = r.checkpointSecond;
    r = RegionState{};
    levelNumber = number;
    for (int i = 0; i < enemyCount; ++i)
    {
        EnemyState &e = *(enemies + i);
        e.cooldown = 0.8f;
        e.windup = e.hitTime = e.strikeTime = e.deathTime = 0;
        e.projectile = false;
        e.moving = false;
        e.lastDamage = 0;
        e.lift = e.liftSpeed = e.stagger = 0;
        e.miniAttack = e.miniSequence = 0;
        e.projectileVY = 0;
        e.dangerLeft = e.dangerRight = 0;
        e.evadeTime = e.evadeCooldown = e.evadeDirection = 0;
        e.lastEvadeSequence = 0;
    }
    ResetBoss();
    cooldown = regen = attackTime = dodgeTime = comboTime = 0;
    pendingDamage = 0;
    impact = false;
    ClearAttackBuffer();
    restInteraction = false;
    parryTime = counterTime = parryCooldown = 0;
    combo = 0;
    spinning = false;
}
bool Battle::HasVisited(int number) const
{
    return number >= 1 && number <= 4 &&
           ((number == levelNumber && enemyCount > 0) || (regions + number - 1)->enemyCount > 0);
}
bool Battle::IsRegionCleared(int number) const
{
    if (!HasVisited(number))
        return false;
    if (number == levelNumber)
        return GetAliveCount() == 0;
    const RegionState &r = *(regions + number - 1);
    for (int i = 0; i < r.enemyCount; ++i)
        if ((r.enemies + i)->enemy->IsAlive())
            return false;
    return true;
}
bool Battle::CanTravelTo(int number) const
{
    if (!player || !player->IsAlive() || number == levelNumber || number < 1 || number > 4)
        return false;
    if (number == 1)
        return levelNumber == 2 || levelNumber == 3;
    if (number == 2)
        return (levelNumber == 1 && IsRegionCleared(1)) || levelNumber == 3;
    if (number == 3)
        return (levelNumber == 1 && IsRegionCleared(1)) || levelNumber == 2 || levelNumber == 4;
    return levelNumber == 3 && IsRegionCleared(1) && IsRegionCleared(2) && IsRegionCleared(3);
}
bool Battle::TravelTo(int number)
{
    if (!CanTravelTo(number))
        return false;
    int previous = levelNumber;
    float oldPoison = poisonTime, oldTick = poisonTick;
    ParkRegion();
    if (HasVisited(number))
        RestoreRegion(number);
    else if (!PrepareLevel(number))
    {
        RestoreRegion(previous);
        return false;
    }
    poisonTime = oldPoison;
    poisonTick = oldTick;
    return true;
}
bool Battle::NextLevel()
{
    return GetAliveCount() == 0 && TravelTo(levelNumber + 1);
}
int Battle::GetLevelNumber() const
{
    return levelNumber;
}
int Battle::GetEnemyMaxHealth(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->maxHealth : 0;
}
bool Battle::IsFinished() const
{
    return player && player->IsAlive() && levelNumber == 4 && enemyCount > 0 &&
           GetAliveCount() == 0;
}

bool Battle::Overlaps(const PlayerMovement &movement, float left, float right) const
{
    return movement.GetX() < right && movement.GetX() + movement.GetWidth() > left &&
           movement.GetY() < movement.GetGroundY() &&
           movement.GetY() + movement.GetHeight() > movement.GetGroundY() - 60;
}

void Battle::UpdateVisualTimers(float dt)
{
    if (!std::isfinite(dt) || dt <= 0)
        return;
    attackTime -= dt;
    if (attackTime < 0)
        attackTime = 0;
    for (int i = 0; i < enemyCount; ++i)
    {
        EnemyState &state = *(enemies + i);
        state.moving = false;
        if (state.hitTime > 0)
            state.hitTime -= dt;
        if (state.strikeTime > 0)
            state.strikeTime -= dt;
        if (state.deathTime > 0)
            state.deathTime -= dt;
    }
}

void Battle::Update(float dt, const PlayerMovement &movement)
{
    if (!player || !player->IsAlive())
    {
        ClearAttackBuffer();
        return;
    }
    if (!std::isfinite(dt) || dt <= 0)
        return;
    if (dt > 0.05f)
        dt = 0.05f;
    UpdateVisualTimers(dt);
    if (pendingDamage > 0 && GetAttackProgress() >= 0.46f)
    {
        int damage = pendingDamage;
        pendingDamage = 0;
        ResolveAttack(movement, attackRight, spinning, damage);
    }
    inventory.Update(dt);
    if (poisonTime > 0)
    {
        poisonTime -= dt;
        poisonTick += dt;
        if (poisonTick >= 1.0f)
        {
            poisonTick -= 1.0f;
            player->TakeDamage(4 * (100 - inventory.GetPoisonResistance()) / 100);
            if (!player->IsAlive())
            {
                ClearAttackBuffer();
                return;
            }
        }
    }
    cooldown -= dt;
    comboTime -= dt;
    parryTime -= dt;
    counterTime -= dt;
    parryCooldown -= dt;
    if (comboTime <= 0)
        combo = 0;

    regen += dt * ((difficulty == 0 ? 22 : (difficulty == 2 ? 14 : 18)) + GetRegenBonus());
    if (regen >= 1)
    {
        int amount = static_cast<int>(regen);
        player->SetStamina(player->GetStamina() + amount);
        regen -= amount;
    }
    for (int i = 0; i < enemyCount && player->IsAlive(); ++i)
    {
        EnemyState &state = *(enemies + i);
        Enemy *enemy = state.enemy;
        if (!enemy->IsAlive())
        {
            state.projectile = false;
            state.windup = 0;
            state.evadeTime = 0;
            if (state.lift > 0 || state.liftSpeed > 0)
            {
                state.liftSpeed -= 900 * dt;
                state.lift += state.liftSpeed * dt;
                if (state.lift <= 0)
                    state.lift = state.liftSpeed = 0;
            }
            continue;
        }
        if (state.projectile)
        {
            state.projectileX += state.projectileSpeed * dt;
            state.projectileY += state.projectileVY * dt;
            state.projectileLife -= dt;
            if (state.projectileLife <= 0 || state.projectileX < 0 ||
                state.projectileX > WorldMap::Width(levelNumber) || state.projectileY < -300 ||
                state.projectileY > 560)
                state.projectile = false;
            else if (state.projectileX + 10 > movement.GetX() &&
                     state.projectileX - 10 < movement.GetX() + movement.GetWidth() &&
                     state.projectileY + 10 > movement.GetY() &&
                     state.projectileY - 10 < movement.GetY() + movement.GetHeight())
            {
                if (!IsDodging() && !movement.IsAirDashing())
                    DamagePlayer(enemy->GetDamage(), enemy->GetDamageType());
                state.projectile = false;
            }
        }
        if (!player->IsAlive())
            break;
        if (state.lift > 0 || state.liftSpeed > 0)
        {
            state.liftSpeed -= 900 * dt;
            state.lift += state.liftSpeed * dt;
            if (state.lift <= 0)
            {
                state.lift = state.liftSpeed = 0;
            }
            else
            {
                state.windup = 0;
                state.moving = false;
                continue;
            }
        }
        if (levelNumber == 4)
        {
            UpdateBoss(dt, movement);
            continue;
        }
        state.cooldown -= dt * (difficulty == 0 ? 0.85f : (difficulty == 2 ? 1.15f : 1.0f));
        if (state.stagger > 0)
        {
            state.stagger -= dt;
            state.evadeTime = 0;
            state.moving = false;
            continue;
        }
        state.evadeCooldown -= dt;
        bool magic =
            enemy->GetDamageType() == DAMAGE_MAGIC || enemy->GetDamageType() == DAMAGE_ENERGY;
        bool tactical = enemy->GetIntelligence() != INTEL_LOW;
        bool high = enemy->GetIntelligence() == INTEL_HIGH;
        const float enemyFeet = GetEnemyFeet(i);
        const float playerFeet = movement.GetY() + movement.GetHeight();
        const bool sameFloor = std::abs(movement.GetSupportY() - enemyFeet) < 1.0f;
        const bool reachable =
            sameFloor && (magic ? std::abs(playerFeet - enemyFeet) < 260
                                : playerFeet > enemyFeet - 100 && playerFeet < enemyFeet + 65);
        const auto meleeOverlap = [&](float left, float right)
        {
            return movement.GetX() < right && movement.GetX() + movement.GetWidth() > left &&
                   movement.GetY() < enemyFeet && playerFeet > enemyFeet - 60;
        };
        const bool mini = GetEnemyRank(i) == 2;
        const bool elite = GetEnemyRank(i) == 1;
        const int archetype = i % 4;
        const bool beast = !mini && !elite && levelNumber == 1 && archetype == 2;
        const bool spider = !mini && !elite && levelNumber == 3 && archetype == 2;
        const bool heavy = (!mini && !elite && levelNumber >= 2 && archetype == 1);
        float reach = magic             ? 150.0f
                      : mini            ? 75.0f
                      : heavy           ? 52.0f
                      : beast || spider ? 58.0f
                                        : 40.0f;
        float detection = mini       ? 650.0f
                          : elite    ? 580.0f
                          : high     ? 520.0f
                          : tactical ? 420.0f
                                     : 300.0f;
        const float speed = (mini     ? 155.0f
                             : elite  ? 165.0f
                             : beast  ? 225.0f
                             : spider ? 190.0f
                             : heavy  ? 115.0f
                             : magic  ? 128.0f
                                      : (tactical ? 148.0f : 125.0f)) *
                            0.88f;
        float distance = movement.GetX() + movement.GetWidth() / 2 - (state.x + 20);
        float absolute = distance < 0 ? -distance : distance;
        if (elite && !magic && state.windup <= 0 && state.strikeTime <= 0 && state.evadeTime <= 0 &&
            state.evadeCooldown <= 0 && reachable && absolute < 95 && IsAttacking() &&
            GetAttackProgress() < .38f && state.lastEvadeSequence != GetAttackSequence() &&
            !IsSpinning() && IsAttackRight() == (distance < 0))
        {
            state.lastEvadeSequence = GetAttackSequence();
            state.evadeTime = .15f;
            state.evadeCooldown = 2.8f;
            state.evadeDirection = distance > 0 ? -1.0f : 1.0f;
        }
        if (state.evadeTime > 0)
        {
            const float before = state.x;
            state.evadeTime -= dt;
            state.x = WorldMap::ConstrainEnemyX(levelNumber, i,
                                                state.x + state.evadeDirection * 245 * dt);
            if (WorldMap::EnemyPlatform(levelNumber, i) < 0 &&
                WorldMap::IsGap(levelNumber, state.x + 20))
                state.x = before;
            state.moving = state.x != before;
            if (!state.moving)
                state.evadeTime = 0;
            continue;
        }
        if (state.windup > 0)
        {
            state.moving = false;
            state.windup -= dt * (difficulty == 0 ? 0.85f : (difficulty == 2 ? 1.15f : 1.0f));
            if (state.windup <= 0)
            {
                if (magic && !state.projectile && reachable && absolute <= 340.0f)
                {
                    state.projectile = true;
                    state.projectileX = state.x + 20;
                    state.projectileY = enemyFeet - 35;
                    const float dx = movement.GetX() + movement.GetWidth() / 2 - state.projectileX;
                    const float dy =
                        movement.GetY() + movement.GetHeight() * 0.5f - state.projectileY;
                    const float length = std::sqrt(dx * dx + dy * dy);
                    const float velocity = high ? 470.0f : 410.0f;
                    state.facingRight = dx >= 0;
                    state.projectileSpeed = length > 0.01f ? velocity * dx / length : velocity;
                    state.projectileVY = length > 0.01f ? velocity * dy / length : 0;
                    state.projectileLife = 2.5f;
                }
                else if (mini && state.miniAttack > 0 && sameFloor && !IsDodging() &&
                         !movement.IsAirDashing())
                {
                    const bool inside = movement.GetX() < state.dangerRight &&
                                        movement.GetX() + movement.GetWidth() > state.dangerLeft;
                    const float height = state.miniAttack == 3   ? 105
                                         : state.miniAttack == 1 ? 42
                                                                 : 70;
                    if (inside && playerFeet > enemyFeet - height && playerFeet < enemyFeet + 55)
                        DamagePlayer(enemy->GetDamage() + (state.miniAttack == 2 ? 3 : 0),
                                     state.miniAttack == 3 ? DAMAGE_MAGIC : DAMAGE_PHYSICAL);
                }
                else if (!magic && !mini && sameFloor && !IsDodging() && !movement.IsAirDashing() &&
                         meleeOverlap(state.x + 20 -
                                          (state.facingRight ? 32
                                           : heavy           ? 75
                                           : beast || spider ? 79
                                                             : 60),
                                      state.x + 20 +
                                          (state.facingRight ? (heavy             ? 75
                                                                : beast || spider ? 79
                                                                                  : 60)
                                                             : 32)))
                {
                    bool damaged = DamagePlayer(enemy->GetDamage(), enemy->GetDamageType());
                    if (damaged && enemy->GetDamageType() == DAMAGE_PSYCHIC)
                        player->AddMadness(8);
                    if (damaged && levelNumber == 3 && i < 8 && i % 4 == 2)
                    {
                        poisonTime = 3.0f;
                        poisonTick = 0;
                    }
                }
                state.strikeDuration = mini ? .32f : magic ? .26f : heavy ? .28f : .22f;
                state.strikeTime = state.strikeDuration;
                state.cooldown = mini     ? .77f
                                 : magic  ? (high ? .82f : 1.0f)
                                 : beast  ? .48f
                                 : spider ? .55f
                                 : heavy  ? .78f
                                          : .62f;
            }
            continue;
        }
        float previousX = state.x;
        if (state.strikeTime <= 0)
            state.facingRight = distance >= 0;
        if (state.strikeTime <= 0 && reachable && absolute < detection)
        {

            if (magic && absolute < (high ? 145.0f : 95.0f))
                state.x += (distance > 0 ? -speed : speed) * dt;
            else if (!magic && tactical && !mini && state.cooldown > 0.35f && absolute < 65.0f)
                state.x += (distance > 0 ? -speed : speed) * dt * 0.65f;
            else if (absolute > (magic ? 225.0f : reach))
                state.x += (distance > 0 ? speed : -speed) * dt;
        }
        if (state.x < 0)
            state.x = 0;
        if (state.x > WorldMap::Width(levelNumber) - 40)
            state.x = WorldMap::Width(levelNumber) - 40;
        if (WorldMap::EnemyPlatform(levelNumber, i) >= 0)
            state.x = WorldMap::ConstrainEnemyX(levelNumber, i, state.x);
        else if (WorldMap::IsGap(levelNumber, state.x + 20))
            state.x = previousX;
        if (!mini && state.x != previousX && reachable)
        {
            for (int j = 0; j < enemyCount; ++j)
            {
                if (j == i || !(enemies + j)->enemy->IsAlive() || GetEnemyFeet(j) != enemyFeet)
                    continue;
                const float other = (enemies + j)->x;
                if (std::abs(state.x - other) < 28 &&
                    std::abs(previousX - other) > std::abs(state.x - other))
                {
                    state.x = previousX;
                    break;
                }
            }
        }
        state.moving = state.x != previousX;
        int nearbyWindups = 0;
        if (!magic && !mini)
            for (int j = 0; j < enemyCount; ++j)
            {
                if (j == i || GetEnemyRank(j) == 2 || !(enemies + j)->enemy->IsAlive() ||
                    GetEnemyFeet(j) != enemyFeet)
                    continue;
                const EnemyState &other = *(enemies + j);
                if (other.windup > 0 && std::abs(other.x - state.x) < 145 &&
                    other.enemy->GetDamageType() != DAMAGE_MAGIC &&
                    other.enemy->GetDamageType() != DAMAGE_ENERGY)
                    ++nearbyWindups;
            }
        const float miniReach = levelNumber == 1 ? 112.0f : levelNumber == 2 ? 185.0f : 220.0f;
        if (reachable && state.strikeTime <= 0 && state.cooldown <= 0 && nearbyWindups < 2 &&
            (!magic || !state.projectile) &&
            absolute <= (magic             ? 280.0f
                         : mini            ? miniReach
                         : heavy           ? 65.0f
                         : beast || spider ? 65.0f
                                           : 48.0f) &&
            (magic || mini || meleeOverlap(state.x - 35, state.x + 75)))
        {
            state.facingRight = distance >= 0;
            state.windupDuration = (mini    ? (levelNumber == 1   ? .48f
                                               : levelNumber == 2 ? .56f
                                                                  : .62f)
                                    : magic ? (high ? .34f : .40f)
                                    : heavy ? .38f
                                    : elite ? .28f
                                    : beast ? .23f
                                            : .26f) +
                                   (magic ? .12f : .10f);
            state.windup = state.windupDuration;
            if (mini)
            {
                const float origin = state.x + 20;
                state.miniAttack = (state.miniSequence % 2 == 1 && absolute < 72) ? 4 : levelNumber;
                ++state.miniSequence;
                if (state.miniAttack == 4)
                {
                    state.dangerLeft = origin - (state.facingRight ? 22 : 88);
                    state.dangerRight = origin + (state.facingRight ? 88 : 22);
                    state.windupDuration = .44f;
                    state.windup = state.windupDuration;
                }
                else if (levelNumber == 1)
                {
                    state.dangerLeft = origin - 115;
                    state.dangerRight = origin + 115;
                }
                else if (levelNumber == 2)
                {
                    state.dangerLeft = origin - (state.facingRight ? 28 : 205);
                    state.dangerRight = origin + (state.facingRight ? 205 : 28);
                }
                else
                {
                    const float target = movement.GetX() + movement.GetWidth() / 2;
                    state.dangerLeft = target - 80;
                    state.dangerRight = target + 80;
                }
                if (state.dangerLeft < 0)
                    state.dangerLeft = 0;
                if (state.dangerRight > WorldMap::Width(levelNumber))
                    state.dangerRight = WorldMap::Width(levelNumber);
            }
        }
    }
    if (dodgeTime > 0)
        dodgeTime -= dt;

    if (attackBuffer > 0)
    {
        if (!player->IsAlive() || movement.IsAirDashing() || IsDodging() || IsParrying())
            ClearAttackBuffer();
        else if (cooldown <= 0 && !IsAttacking())
        {
            const bool right = bufferedRight;
            ClearAttackBuffer();
            PerformAttack(movement, right, false);
        }
        else
        {
            attackBuffer -= dt;
            if (attackBuffer < 0)
                attackBuffer = 0;
        }
    }
}

void Battle::Attack(const PlayerMovement &movement, bool facingRight)
{
    if (player && player->IsAlive() && !movement.IsAirDashing() && !IsDodging() && !IsParrying() &&
        cooldown > 0 && cooldown <= 0.16f && combo > 0 && skill == 0 && !spinning)
    {
        attackBuffer = 0.19f;
        bufferedRight = facingRight;
        return;
    }
    PerformAttack(movement, facingRight, false);
}
void Battle::Spin(const PlayerMovement &movement, bool facingRight)
{
    PerformAttack(movement, facingRight, true);
}
void Battle::PerformAttack(const PlayerMovement &movement, bool facingRight, bool spin)
{
    if (!player || !player->IsAlive() || movement.IsAirDashing() || cooldown > 0 || IsDodging() ||
        IsParrying())
        return;
    if (spin && player->GetStamina() < 25 - GetSkillDiscount())
        return;
    int damage = player->Strike();
    if (damage < 0)
        return;
    ClearAttackBuffer();
    ++attackSequence;
    skill = 0;
    if (!spin && counterTime > 0)
    {
        skill = 4;
        counterTime = 0;
        damage = damage * 175 / 100;
    }
    spinning = spin;
    if (spin)
    {
        player->SetStamina(player->GetStamina() - 15 + GetSkillDiscount());
        damage = damage * 130 / 100;
        combo = 0;
    }
    else
    {
        combo = combo % 3 + 1;
        damage = damage * (100 + (combo - 1) * 12) / 100;
    }
    damage = inventory.ModifyDamage(damage, combo, *player);
    damage = damage * (100 + GetBladeBonus()) / 100;
    comboTime = 0.9f;
    attackDuration = spin ? 0.48f : 0.26f;
    cooldown = spin ? 0.75f : (combo == 3 ? 0.48f : 0.30f);
    attackTime = attackDuration;
    attackRight = facingRight;
    attackAirborne = !movement.IsGrounded();
    pendingDamage = damage;
}
bool Battle::Skill(const PlayerMovement &movement, bool facingRight, int kind)
{
    if (kind != 1 && kind != 2)
        return false;
    const int cost = (kind == 1 ? 30 : 40) - GetSkillDiscount();
    if (!player || !player->IsAlive() || movement.IsAirDashing() || cooldown > 0 || IsDodging() ||
        IsParrying() || player->GetStamina() < cost)
        return false;
    const float savedCounter = counterTime;
    counterTime = 0;
    PerformAttack(movement, facingRight, false);
    counterTime = savedCounter;
    if (!IsAttacking() || pendingDamage <= 0)
        return false;
    skill = kind;
    player->SetStamina(player->GetStamina() - (cost - 10));
    pendingDamage = pendingDamage * (kind == 1 ? 135 : 155) / 100;
    attackDuration = kind == 1 ? 0.42f : 0.55f;
    attackTime = attackDuration;
    cooldown = kind == 1 ? 0.85f : 1.1f;
    return true;
}
void Battle::ResolveAttack(const PlayerMovement &movement, bool facingRight, bool spin, int damage)
{
    float center = movement.GetX() + movement.GetWidth() / 2;
    float reach = skill == 1 ? 130.0f : skill == 2 ? 190.0f : skill == 4 ? 115.0f : 80.0f;
    float left = spin ? center - GetSpinRadius() : (facingRight ? center : center - reach);
    float right = spin ? center + GetSpinRadius() : (facingRight ? center + reach : center);
    bool hitEnemy = false;
    if (levelNumber == 4)
    {
        for (int i = 0; i < 2; ++i)
        {
            ShadowState &shadow = *(shadows + i);
            if (shadow.health > 0 && left < shadow.x + 40 && right > shadow.x &&
                movement.GetY() + movement.GetHeight() > movement.GetGroundY() - 75)
            {
                shadow.health = shadow.health > damage ? shadow.health - damage : 0;
                impact = true;
                hitEnemy = true;
            }
        }
    }
    for (int i = 0; i < enemyCount; ++i)
    {
        EnemyState &state = *(enemies + i);
        if (state.enemy->IsAlive() && left < state.x + 40 && right > state.x &&
            movement.GetY() < GetEnemyFeet(i) - state.lift &&
            movement.GetY() + movement.GetHeight() > GetEnemyFeet(i) - state.lift - 90)
        {
            int oldHp = state.enemy->GetHealth();
            state.enemy->TakeDamage(damage);
            state.lastDamage = oldHp - state.enemy->GetHealth();
            impact = true;
            hitEnemy = true;
            if (levelNumber != 4 && GetEnemyRank(i) != 2 && state.enemy->IsAlive())
            {
                float nx = state.x + (state.x + 20 >= center ? 1 : -1) * (spin         ? 34.0f
                                                                          : skill == 2 ? 38.0f
                                                                          : skill == 1 ? 25.0f
                                                                          : skill == 4 ? 30.0f
                                                                                       : 15.0f);
                if (WorldMap::EnemyPlatform(levelNumber, i) >= 0)
                    state.x = WorldMap::ConstrainEnemyX(levelNumber, i, nx);
                else if (nx >= 0 && nx <= WorldMap::Width(levelNumber) - 40 &&
                         !WorldMap::IsGap(levelNumber, nx + 20))
                    state.x = nx;
            }
            if (!state.enemy->IsAlive())
            {
                experience += levelNumber == 4       ? 100
                              : GetEnemyRank(i) == 2 ? 75
                              : GetEnemyRank(i) == 1 ? 50
                                                     : 25;
                state.deathTime = levelNumber == 4 ? 1.2f : 0.65f;
                state.projectile = false;
                state.windup = state.strikeTime = state.stagger = 0;
                state.moving = false;
                if (levelNumber == 4 || GetEnemyRank(i) > 0)
                    inventory.Grant(levelNumber, i);
                else if ((levelNumber == 1 && (i == 0 || i == 2)) ||
                         (levelNumber == 2 && (i == 1 || i == 3)) ||
                         (levelNumber == 3 && (i == 0 || i == 1)))
                {
                    float drop = state.x + 20;
                    while (WorldMap::IsGap(levelNumber, drop))
                        drop += 5;
                    AddLoot(drop, 0, i);
                }
                if (levelNumber == 4)
                {
                    const int visualPhase = bossLastPhase;
                    ResetBoss();
                    bossLastPhase = visualPhase;
                }
            }
            if (levelNumber != 4 && GetEnemyRank(i) != 2 && state.enemy->IsAlive())
            {
                if (skill == 3)
                {
                    state.lift = 1;
                    state.liftSpeed = 440;
                    state.windup = 0;
                }
                else if (!movement.IsGrounded() && state.lift > 0)
                {
                    state.liftSpeed = 150;
                    state.windup = 0;
                }
            }

            if (levelNumber != 4 && GetEnemyRank(i) != 2 && state.enemy->IsAlive() &&
                (spin || skill == 1 || skill == 2 || skill == 4))
            {
                state.stagger = GetEnemyRank(i) == 1 ? 0.10f
                                : skill == 4         ? 0.24f
                                : skill == 2         ? 0.20f
                                                     : 0.14f;
                state.windup = 0;
                state.strikeTime = 0;
                state.moving = false;
                if (state.cooldown < 0.35f)
                    state.cooldown = 0.35f;
            }
            state.hitTime = 0.22f;
        }
    }
    if (hitEnemy)
        player->SetStamina(player->GetStamina() + inventory.GetHitRefund(combo, skill, spin) +
                           (bladeRank >= 5 && skill == 0 && !spin && combo == 3 ? 2 : 0));
}

void Battle::Charge()
{
    if (player && player->IsAlive() && cooldown <= 0 && !IsDodging() && !IsParrying())
    {
        if (player->RevExceed() && vigorRank >= 5)
            player->SetStamina(player->GetStamina() + 2);
    }
}
const Warrior *Battle::GetPlayer() const
{
    return player;
}
int Battle::GetEnemyCount() const
{
    return enemyCount;
}
int Battle::GetEnemyRank(int index) const
{
    return levelNumber < 4 && index >= 0 && index < enemyCount ? (index == enemyCount - 1   ? 2
                                                                  : index == enemyCount - 2 ? 1
                                                                                            : 0)
                                                               : 0;
}
void Battle::MigrateEncounters(int oldCount)
{
    if (oldCount == enemyCount)
        return;

    bool cleared = true;
    for (int i = 0; i < oldCount; ++i)
        if ((enemies + i)->enemy->IsAlive())
            cleared = false;
    if (cleared)
        for (int i = oldCount; i < enemyCount; ++i)
        {
            (enemies + i)->enemy->SetHealth(0);
            inventory.Grant(levelNumber, i);
        }
}
const Enemy *Battle::GetEnemy(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->enemy : nullptr;
}
float Battle::GetEnemyX(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->x : 0;
}
const Enemy *Battle::GetEnemy() const
{
    return GetEnemy(0);
}
float Battle::GetEnemyX() const
{
    return GetEnemyX(0);
}
int Battle::GetAliveCount() const
{
    int count = 0;
    for (int i = 0; i < enemyCount; ++i)
        if ((enemies + i)->enemy->IsAlive())
            ++count;
    return count;
}
bool Battle::IsAttacking() const
{
    return attackTime > 0;
}
bool Battle::IsAttackRight() const
{
    return attackRight;
}

float Battle::GetAttackProgress() const
{
    if (attackTime <= 0 || attackDuration <= 0)
        return 1.0f;
    const float progress = 1.0f - attackTime / attackDuration;
    return progress < 0 ? 0 : progress > 1 ? 1 : progress;
}
float Battle::GetHitTime(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->hitTime : 0.0f;
}

bool Battle::StartDodge(bool facingRight)
{
    if (!player || !player->IsAlive() || IsDodging() || IsParrying() || cooldown > 0 ||
        player->GetStamina() < GetDodgeCost())
        return false;
    ClearAttackBuffer();
    player->SetStamina(player->GetStamina() - GetDodgeCost());
    dodgeTime = 0.32f;
    dodgeRight = facingRight;
    cooldown = 0.5f;
    return true;
}
bool Battle::IsDodging() const
{
    return dodgeTime > 0;
}
float Battle::GetDodgeProgress() const
{
    return IsDodging() ? 1 - dodgeTime / 0.32f : 1;
}
bool Battle::IsDodgeRight() const
{
    return dodgeRight;
}
int Battle::GetCombo() const
{
    return combo;
}
bool Battle::IsSpinning() const
{
    return IsAttacking() && spinning;
}
float Battle::GetEnemyWindup(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->windup : 0;
}
float Battle::GetEnemyStrikeTime(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->strikeTime : 0;
}
float Battle::GetEnemyDeathTime(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->deathTime : 0;
}
bool Battle::IsEnemyMoving(int i) const
{
    return i >= 0 && i < enemyCount && (enemies + i)->moving;
}
bool Battle::HasProjectile(int i) const
{
    return i >= 0 && i < enemyCount && (enemies + i)->projectile;
}
float Battle::GetProjectileX(int i) const
{
    return HasProjectile(i) ? (enemies + i)->projectileX : 0;
}
float Battle::GetProjectileY(int i) const
{
    return HasProjectile(i) ? (enemies + i)->projectileY : 0;
}

const Inventory &Battle::GetInventory() const
{
    return inventory;
}
bool Battle::UseItem(int index)
{
    return player && player->IsAlive() && inventory.Use(index, *player);
}
bool Battle::UseElixir()
{
    return player && player->IsAlive() && inventory.Heal(*player);
}
bool Battle::IsPoisoned() const
{
    return poisonTime > 0;
}
bool Battle::DamagePlayer(int amount, DamageType type)
{
    if (IsParrying())
    {
        parryTime = 0;
        counterTime = 1.2f;
        cooldown = 0;
        impact = true;
        player->SetStamina(player->GetStamina() + inventory.GetParryRefund() +
                           (guardRank >= 5 ? 3 : 0));
        return false;
    }
    player->TakeDamage(inventory.ReduceDamage(
        amount * (difficulty == 0 ? 70 : (difficulty == 2 ? 130 : 100)) / 100, type));
    return true;
}
bool Battle::Parry()
{
    if (!player || !player->IsAlive() || cooldown > 0 || IsDodging() || parryCooldown > 0 ||
        player->GetStamina() < GetParryCost())
        return false;
    ClearAttackBuffer();
    player->SetStamina(player->GetStamina() - GetParryCost());
    parryTime = GetParryWindow();
    parryCooldown = .85f;
    return true;
}
bool Battle::Launch(PlayerMovement &movement, bool facingRight)
{
    if (!movement.IsGrounded() || !player || !player->IsAlive() || cooldown > 0 || IsDodging() ||
        IsParrying() || player->GetStamina() < 25 - GetSkillDiscount())
        return false;
    const float savedCounter = counterTime;
    counterTime = 0;
    PerformAttack(movement, facingRight, false);
    counterTime = savedCounter;
    if (!IsAttacking() || pendingDamage <= 0)
        return false;
    skill = 3;
    player->SetStamina(player->GetStamina() - 15 + GetSkillDiscount());
    attackDuration = .38f;
    attackTime = attackDuration;
    cooldown = .40f;
    return true;
}
float Battle::GetEnemyFeet(int index) const
{
    return WorldMap::EnemyFeet(levelNumber, index);
}
float Battle::GetEnemyLift(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->lift : 0;
}

void Battle::ResetBoss()
{
    bossAttack = bossSequence = 0;
    bossEffectTime = bossTransition = bossCastDuration = bossLeft = bossRight = 0;
    bossLastPhase = 1;
    bossRightFacing = true;
    bossAimX = bossAimY = 0;
    bossComboStage = 0;
    ClearBossBlades();
    for (int i = 0; i < 2; ++i)
        *(shadows + i) = ShadowState{};
}
int Battle::GetBossPhase() const
{
    if (levelNumber != 4 || enemyCount == 0 || !enemies->enemy->IsAlive())
        return 0;
    return enemies->enemy->GetHealth() * 5 <= enemies->maxHealth * 2 ? 2 : 1;
}
int Battle::GetBossAttack() const
{
    return bossAttack;
}
float Battle::GetBossEffectTime() const
{
    return bossEffectTime;
}
float Battle::GetBossRadius() const
{
    return GetBossPhase() == 2 ? 220.0f : 160.0f;
}
float Battle::GetBossCastProgress() const
{
    if (levelNumber != 4 || !enemies || bossCastDuration <= 0 || enemies->windup <= 0)
        return 0;
    return 1 - enemies->windup / bossCastDuration;
}
int Battle::GetShadowHealth(int i) const
{
    return i >= 0 && i < 2 ? (shadows + i)->health : 0;
}
int Battle::GetShadowMaxHealth(int i) const
{
    return i >= 0 && i < 2 ? (shadows + i)->maxHealth : 0;
}
float Battle::GetShadowWindup(int i) const
{
    return i >= 0 && i < 2 ? (shadows + i)->windup : 0;
}
float Battle::GetShadowX(int i) const
{
    return i >= 0 && i < 2 ? (shadows + i)->x : 0;
}
void Battle::ClearBossBlades()
{
    for (int i = 0; i < GetBossBladeCount(); ++i)
        *(bossBlades + i) = BladeState{};
}
bool Battle::HasBossBlade(int i) const
{
    return levelNumber == 4 && player && player->IsAlive() && enemyCount > 0 &&
           enemies->enemy->IsAlive() && i >= 0 && i < GetBossBladeCount() &&
           (bossBlades + i)->active && (bossBlades + i)->delay <= 0;
}
float Battle::GetBossBladeX(int i) const
{
    return HasBossBlade(i) ? (bossBlades + i)->x : 0;
}
float Battle::GetBossBladeY(int i) const
{
    return HasBossBlade(i) ? (bossBlades + i)->y : 0;
}
float Battle::GetBossBladeAngle(int i) const
{
    return HasBossBlade(i) ? std::atan2((bossBlades + i)->vy, (bossBlades + i)->vx) * 57.2957795f
                           : 0;
}
bool Battle::IsEnemyEvading(int i) const
{
    return i >= 0 && i < enemyCount && (enemies + i)->evadeTime > 0;
}
void Battle::SpawnBossBlades(bool second)
{
    ClearBossBlades();
    const int count = second ? 3 : 2;
    const float origin = enemies->x + 20;
    for (int i = 0; i < count; ++i)
    {
        BladeState &b = *(bossBlades + i);
        b.x = origin + (bossRightFacing ? 30 : -30);
        b.y = 390.0f + i * 23.0f;
        const float dx = bossAimX - b.x, dy = bossAimY - b.y;
        const float length = std::sqrt(dx * dx + dy * dy), speed = second ? 510.0f : 430.0f;
        b.vx = length > 1 ? dx / length * speed : (bossRightFacing ? speed : -speed);
        b.vy = length > 1 ? dy / length * speed : 0;
        b.life = 2.4f;
        b.delay = i * .20f;
        b.active = true;
    }
}
void Battle::UpdateBossBlades(float dt, const PlayerMovement &movement)
{
    for (int i = 0; i < GetBossBladeCount() && player->IsAlive(); ++i)
    {
        BladeState &b = *(bossBlades + i);
        if (!b.active)
            continue;
        if (b.delay > 0)
        {
            b.delay -= dt;
            if (b.delay > 0)
                continue;
        }
        b.x += b.vx * dt;
        b.y += b.vy * dt;
        b.life -= dt;
        if (b.life <= 0 || b.x < 0 || b.x > WorldMap::Width(4) || b.y < -300 || b.y > 500)
        {
            b.active = false;
            continue;
        }
        if (b.x + 12 > movement.GetX() && b.x - 12 < movement.GetX() + movement.GetWidth() &&
            b.y + 9 > movement.GetY() && b.y - 9 < movement.GetY() + movement.GetHeight())
        {
            if (!IsDodging() && !movement.IsAirDashing())
            {
                if (!DamagePlayer(GetBossPhase() == 2 ? 12 : 10, DAMAGE_MAGIC))
                {
                    ClearBossBlades();
                    enemies->cooldown = 1.25f;
                    return;
                }
            }
            b.active = false;
        }
    }
}
void Battle::UpdateBoss(float dt, const PlayerMovement &movement)
{
    EnemyState &state = *enemies;
    const bool second = GetBossPhase() == 2;
    const float center = movement.GetX() + movement.GetWidth() / 2;
    const float feet = movement.GetY() + movement.GetHeight();
    const float ground = movement.GetGroundY();
    const float distance = center - (state.x + 20);
    const float absolute = std::abs(distance);
    const float tempo = difficulty == 0 ? 0.85f : difficulty == 2 ? 1.15f : 1.0f;
    if (bossEffectTime > 0)
        bossEffectTime -= dt;

    if (second && bossLastPhase == 1)
    {
        bossLastPhase = 2;
        bossTransition = 1.1f;
        bossSequence = 0;
        bossAttack = 0;
        state.windup = state.strikeTime = bossEffectTime = 0;
        state.cooldown = .35f;
        bossComboStage = 0;
        ClearBossBlades();
    }
    if (bossTransition > 0)
    {
        bossTransition -= dt;
        return;
    }
    UpdateBossBlades(dt, movement);
    if (!player->IsAlive())
        return;
    state.cooldown -= dt * tempo;
    if (bossComboStage == 2 && state.windup <= 0 && state.strikeTime <= 0)
    {
        bossComboStage = 3;
        bossRightFacing = distance >= 0;
        const float origin = state.x + 20;
        bossLeft = origin - (bossRightFacing ? 36 : 178);
        bossRight = origin + (bossRightFacing ? 178 : 36);
        if (bossLeft < 0)
            bossLeft = 0;
        if (bossRight > WorldMap::Width(4))
            bossRight = WorldMap::Width(4);
        bossCastDuration = .54f;
        state.windup = bossCastDuration;
        bossEffectTime = 0;
    }
    if (state.windup > 0)
    {
        state.windup -= dt * tempo;
        if (state.windup <= 0)
        {
            bool blocked = false;
            bool inside =
                movement.GetX() < bossRight && movement.GetX() + movement.GetWidth() > bossLeft;
            if (inside && !IsDodging() && !movement.IsAirDashing())
            {
                if (bossAttack == 1 && feet > ground - 90)
                    blocked = !DamagePlayer(second ? 30 : 25, DAMAGE_PHYSICAL);
                if (bossAttack == 2 && feet > ground - 32)
                {
                    blocked = !DamagePlayer(second ? 22 : 16, DAMAGE_PSYCHIC);
                    if (!blocked)
                        player->AddMadness(8);
                }
                if (bossAttack == 4 && feet > ground - 210)
                    blocked = !DamagePlayer(second ? 26 : 20, DAMAGE_MAGIC);
                if (bossAttack == 5 && feet > ground - 75)
                    blocked = !DamagePlayer(34, DAMAGE_PHYSICAL);
                if (bossAttack == 7 && feet > ground - 85)
                    blocked = !DamagePlayer(bossComboStage == 1 ? 18 : 22, DAMAGE_PHYSICAL);
            }
            if (bossAttack == 3)
            {
                for (int i = 0; i < 2; ++i)
                {
                    ShadowState &s = *(shadows + i);
                    if (s.health <= 0)
                    {
                        s.x = state.x + (i == 0 ? -130 : 130);
                        if (s.x < 0)
                            s.x = 0;
                        if (s.x > 2960)
                            s.x = 2960;
                        s.health = s.maxHealth = second ? 30 : 20;
                        s.cooldown = .9f;
                        s.windup = 0;
                    }
                }
            }
            if (bossAttack == 6)
                SpawnBossBlades(second);
            if (bossAttack == 7)
            {
                bossComboStage = (!blocked && bossComboStage == 1) ? 2 : 0;
            }
            bossEffectTime = .42f;
            state.strikeTime = .38f;
            state.cooldown = blocked ? 1.25f : bossAttack == 6 ? 1.25f : second ? .48f : .72f;
        }
    }
    else if (state.strikeTime <= 0 && state.cooldown <= 0 && absolute <= 420)
    {

        static const int phaseOne[] = {1, 2, 4, 3, 6};
        static const int phaseTwo[] = {1, 5, 2, 4, 3, 6, 7};
        int next = second ? *(phaseTwo + bossSequence % 7) : *(phaseOne + bossSequence % 5);
        const float reach = next == 1   ? 100
                            : next == 5 ? 225
                            : next == 2 ? GetBossRadius() - 25
                            : next == 7 ? 125
                                        : 420;
        if (absolute <= reach)
        {
            bossAttack = next;
            ++bossSequence;
            bossRightFacing = distance >= 0;
            const float origin = state.x + 20;
            if (next == 1)
            {
                bossLeft = origin - (bossRightFacing ? 32 : 128);
                bossRight = origin + (bossRightFacing ? 128 : 32);
                bossCastDuration = second ? .50f : .65f;
            }
            else if (next == 2)
            {
                bossLeft = origin - GetBossRadius();
                bossRight = origin + GetBossRadius();
                bossCastDuration = second ? .60f : .76f;
            }
            else if (next == 3)
            {
                bossLeft = origin - 170;
                bossRight = origin + 170;
                bossCastDuration = .78f;
            }
            else if (next == 4)
            {
                bossLeft = center - (second ? 86 : 70);
                bossRight = center + (second ? 86 : 70);
                bossCastDuration = second ? .60f : .76f;
            }
            else if (next == 5)
            {
                bossLeft = origin - (bossRightFacing ? 28 : 265);
                bossRight = origin + (bossRightFacing ? 265 : 28);
                bossCastDuration = .56f;
            }
            else if (next == 6)
            {
                bossAimX = center;
                bossAimY = movement.GetY() + movement.GetHeight() * .5f;
                bossLeft = bossRight = origin;
                bossCastDuration = second ? .70f : .88f;
            }
            else
            {
                bossComboStage = 1;
                bossLeft = origin - (bossRightFacing ? 34 : 150);
                bossRight = origin + (bossRightFacing ? 150 : 34);
                bossCastDuration = .56f;
            }
            if (bossLeft < 0)
                bossLeft = 0;
            if (bossRight > WorldMap::Width(4))
                bossRight = WorldMap::Width(4);
            bossCastDuration += .10f;
            state.windup = bossCastDuration;
            bossEffectTime = 0;
        }
        else if (absolute > 65)
        {
            state.x += (distance > 0 ? 1 : -1) * (second ? 195.f : 145.f) * 0.88f * dt;
            state.moving = true;
            bossRightFacing = distance >= 0;
        }
    }
    else if (state.strikeTime <= 0 && absolute > 75 && (absolute > 420 || state.cooldown > 0.35f))
    {
        state.x += (distance > 0 ? 1 : -1) * (second ? 195.f : 145.f) * 0.88f * dt;
        state.moving = true;
        bossRightFacing = distance >= 0;
    }
    if (state.x < 0)
        state.x = 0;
    if (state.x > 2960)
        state.x = 2960;
    for (int i = 0; i < 2 && player->IsAlive(); ++i)
    {
        ShadowState &s = *(shadows + i);
        if (s.health <= 0)
            continue;
        s.moving = false;
        if (s.strike > 0)
            s.strike -= dt;
        const float d = center - (s.x + 20), a = std::abs(d);
        if (s.windup > 0)
        {
            s.windup -= dt;
            if (s.windup <= 0)
            {
                if (!IsDodging() && !movement.IsAirDashing() &&
                    Overlaps(movement, s.x - 15, s.x + 55))
                    DamagePlayer(10, DAMAGE_PHYSICAL);
                s.cooldown = .72f;
                s.strike = .24f;
            }
            continue;
        }
        s.cooldown -= dt;
        if (a > 35 && s.strike <= 0)
        {
            s.x += (d > 0 ? 1 : -1) * (second ? 180.0f : 140.0f) * 0.88f * dt;
            s.moving = true;
        }
        if (s.x < 0)
            s.x = 0;
        if (s.x > 2960)
            s.x = 2960;
        if (s.cooldown <= 0 && s.strike <= 0 && a < 48 && feet > ground - 65)
            s.windup = .42f;
    }
}

void Battle::AddLoot(float x, int kind, int reward)
{
    Loot *next = new Loot[lootCount + 1];
    for (int i = 0; i < lootCount; ++i)
        *(next + i) = *(loot + i);
    *(next + lootCount) = Loot{x, kind, reward, false};
    delete[] loot;
    loot = next;
    ++lootCount;
}
int Battle::GetLootCount() const
{
    return lootCount;
}
float Battle::GetLootX(int index) const
{
    return index >= 0 && index < lootCount ? (loot + index)->x : 0;
}
int Battle::GetLootKind(int index) const
{
    return index >= 0 && index < lootCount && !(loot + index)->taken ? (loot + index)->kind : -1;
}
void Battle::EnsureSecrets(int level)
{
    for (int k = 0; k < WorldMap::SecretCount(level); ++k)
    {
        bool exists = false;
        for (int i = 0; i < lootCount; ++i)
            if ((loot + i)->kind == 3 && (loot + i)->reward == k)
            {
                exists = true;
                (loot + i)->x = WorldMap::SecretX(level, k);
            }
        if (!exists)
            AddLoot(WorldMap::SecretX(level, k), 3, k);
    }
}
float Battle::GetLootFeet(int index) const
{
    return index >= 0 && index < lootCount && (loot + index)->kind == 3
               ? WorldMap::SecretFeet((loot + index)->reward)
               : 500;
}
int Battle::GetSecretsFound() const
{
    int n = 0;
    for (int i = 0; i < lootCount; ++i)
        if ((loot + i)->kind == 3 && (loot + i)->taken)
            ++n;
    return n;
}
int Battle::GetTotalSecretsFound() const
{
    int count = GetSecretsFound();
    for (int n = 1; n <= 4; ++n)
    {
        if (n == levelNumber)
            continue;
        const RegionState &region = *(regions + n - 1);
        for (int i = 0; i < region.lootCount; ++i)
        {
            const Loot &item = *(region.loot + i);
            if (item.kind == 3 && item.taken)
                ++count;
        }
    }
    return count;
}
int Battle::GetDefeatedCount() const
{
    int count = 0;
    for (int i = 0; i < enemyCount; ++i)
        if (!(enemies + i)->enemy->IsAlive())
            ++count;
    for (int n = 1; n <= 4; ++n)
    {
        if (n == levelNumber)
            continue;
        const RegionState &region = *(regions + n - 1);
        for (int i = 0; i < region.enemyCount; ++i)
            if (!(region.enemies + i)->enemy->IsAlive())
                ++count;
    }
    return count;
}
bool Battle::Interact(float x, float feet)
{
    restInteraction = false;
    if (!player || !player->IsAlive())
        return false;
    for (int i = 0; i < lootCount; ++i)
    {
        Loot &item = *(loot + i);
        float d = x - item.x;
        if (!item.taken && std::abs(d) < 65 &&
            std::abs(feet - GetLootFeet(i)) < (item.kind == 3 ? 22 : 90) && feet <= 520)
        {
            if (item.kind == 0)
                inventory.Grant(levelNumber, item.reward);
            else
            {
                inventory.AddPotion();
                if (item.kind == 3)
                    inventory.AddPotion();
            }
            item.taken = true;
            return true;
        }
    }
    if (feet < 410 || feet > 520)
        return false;
    for (int i = 0; i < 2; ++i)
    {
        float d = x - WorldMap::CheckpointX(levelNumber, i);
        if (d > -75 && d < 75)
        {
            restInteraction = true;
            checkpoint = i;
            if (!*(checkpointUsed + i))
            {
                player->Heal(player->GetMaxHealth());
                player->SetStamina(player->GetMaxStamina());
                *(checkpointUsed + i) = true;
            }
            poisonTime = poisonTick = 0;
            return true;
        }
    }
    return false;
}
bool Battle::HasCheckpoint() const
{
    return checkpoint >= 0;
}
float Battle::GetCheckpointX() const
{
    return HasCheckpoint() ? WorldMap::CheckpointX(levelNumber, checkpoint) : 100;
}
void Battle::Fall()
{
    ClearBossBlades();
    bossComboStage = 0;
    ClearAttackBuffer();
    pendingDamage = 0;
    attackTime = dodgeTime = parryTime = counterTime = 0;
    spinning = false;
    impact = false;
    if (player)
        player->SetHealth(0);
}
bool Battle::Respawn()
{
    if (!player || player->IsAlive())
        return false;
    player->SetHealth(player->GetMaxHealth());
    player->SetStamina(player->GetMaxStamina());
    poisonTime = poisonTick = 0;
    cooldown = regen = attackTime = dodgeTime = comboTime = 0;
    pendingDamage = 0;
    impact = false;
    ClearAttackBuffer();
    restInteraction = false;
    parryTime = counterTime = parryCooldown = 0;
    combo = 0;
    spinning = false;
    for (int i = 0; i < enemyCount; ++i)
    {
        EnemyState &s = *(enemies + i);
        s.x = WorldMap::EnemyX(levelNumber, i);
        s.projectile = false;
        s.windup = 0;
        s.cooldown = 0.8f;
        s.hitTime = s.strikeTime = s.deathTime = 0;
        s.lastDamage = 0;
        s.moving = false;
        s.lift = s.liftSpeed = s.stagger = 0;
        s.miniAttack = s.miniSequence = 0;
        s.projectileVY = 0;
        s.dangerLeft = s.dangerRight = 0;
        s.evadeTime = s.evadeCooldown = s.evadeDirection = 0;
        s.lastEvadeSequence = 0;
    }
    ResetBoss();
    return true;
}
bool Battle::CanExit(float x) const
{
    return levelNumber == 4 || x > WorldMap::Width(levelNumber) - 230;
}

bool Battle::ShouldReadStory(float center, float feet) const
{
    // Crossing the marker arms the scene even on the upper route. Wait for
    // the next safe footing if the player is fighting at the marker.
    if ((storyMask & (1 << (levelNumber - 1))) || center < Story::NoteX(levelNumber) - 55 ||
        IsAttacking() || HasBufferedAttack() || IsDodging() || IsParrying() || IsPoisoned() ||
        IsFinished())
        return false;
    if (levelNumber == 4)
        for (int i = 0; i < GetBossBladeCount(); ++i)
            if (HasBossBlade(i))
                return false;
    for (int i = 0; i < enemyCount; ++i)
    {
        if (HasProjectile(i))
            return false;
        if (!GetEnemy(i)->IsAlive())
            continue;
        const float distance = std::abs(GetEnemyX(i) + 20 - center);
        if (levelNumber == 4 || std::abs(GetEnemyFeet(i) - feet) < 100)
        {
            if (distance < (levelNumber == 4 ? 510 : 310) ||
                GetEnemyWindup(i) > 0 || GetEnemyStrikeTime(i) > 0)
                return false;
        }
    }
    return true;
}

void Battle::MarkStoryRead()
{
    storyMask |= 1 << (levelNumber - 1);
}

bool Battle::SaveProgress(const char *path, float x) const
{
    if (!path || !*path || !player || !player->IsAlive() || enemyCount <= 0)
        return false;

    if (!std::isfinite(x) || x < 0 || x > WorldMap::Width(levelNumber) - 40 ||
        WorldMap::IsGap(levelNumber, x + 20))
        x = HasCheckpoint() ? GetCheckpointX() - 20 : 100;
    char temp[512];
    if (std::snprintf(temp, sizeof(temp), "%s.tmp", path) >= static_cast<int>(sizeof(temp)))
        return false;
    std::ofstream out(temp);
    if (!out)
        return false;
    out.precision(9);
    out << "MYSTHEAVEN_SAVE_2\n"
        << difficulty << ' ' << levelNumber << ' ' << x << ' ' << player->GetHealth() << ' '
        << player->GetStamina() << ' ' << player->GetMadness() << ' ' << player->GetExceed()
        << '\n';
    out << checkpoint << ' ' << *checkpointUsed << ' ' << *(checkpointUsed + 1) << '\n';
    out << enemyCount << '\n';
    for (int i = 0; i < enemyCount; ++i)
    {
        const EnemyState &e = *(enemies + i);
        out << e.enemy->GetHealth() << ' ' << e.x << '\n';
    }
    out << lootCount << '\n';
    for (int i = 0; i < lootCount; ++i)
    {
        const Loot &l = *(loot + i);
        out << l.x << ' ' << l.kind << ' ' << l.reward << ' ' << l.taken << '\n';
    }
    inventory.WriteState(out);
    out << "END\n";
    WriteRegions(out);
    out << "PROGRESSION_1 " << experience << ' ' << bladeRank << ' ' << vigorRank << ' '
        << guardRank << '\n';
    out << "STORY_1 " << storyMask << '\n';
    out.close();
    if (!out)
    {
        std::remove(temp);
        return false;
    }
#ifdef _WIN32
    if (!MoveFileExA(temp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    {
        std::remove(temp);
        return false;
    }
#else
    if (std::rename(temp, path) != 0)
    {
        std::remove(temp);
        return false;
    }
#endif
    return true;
}
bool Battle::LoadProgress(const char *path, float &x)
{

    if (!path || !*path)
        return false;
    std::ifstream in(path);
    char magic[32];
    in.width(sizeof(magic));
    int d, l, hp, st, mad, ex, cp, c0, c1, n;
    float px;
    if (!(in >> magic))
        return false;
    const bool legacy = TextUtils::TextEquals(magic, "MYSTHEAVEN_SAVE_1");
    if (!legacy && !TextUtils::TextEquals(magic, "MYSTHEAVEN_SAVE_2"))
        return false;
    if (!(in >> d >> l >> px >> hp >> st >> mad >> ex) || d < 0 || d > 2 || l < 1 || l > 4 ||
        !std::isfinite(px) || px < 0 || px > WorldMap::Width(l) - 40 ||
        WorldMap::IsGap(l, px + 20) || hp < 1 || st < 0 || mad < 0 || ex < 0 ||
        ex > Warrior::GetMaxExceed())
        return false;
    SetDifficulty(d);
    if (!Load("data/mystheaven.txt") || (l != 1 && !PrepareLevel(l)))
        return false;
    if (!(in >> cp >> c0 >> c1) || cp < -1 || cp > 1 || c0 < 0 || c0 > 1 || c1 < 0 || c1 > 1 ||
        (cp == 0 && !c0) || (cp == 1 && !c1))
        return false;
    checkpoint = cp;
    *checkpointUsed = c0 != 0;
    *(checkpointUsed + 1) = c1 != 0;
    if (!(in >> n) || (n != enemyCount && !(l < 4 && n == enemyCount - 2)))
        return false;
    const int savedEnemyCount = n;
    for (int i = 0; i < n; ++i)
    {
        int eh;
        float eX;
        EnemyState &e = *(enemies + i);
        if (!(in >> eh >> eX) || eh < 0 || eh > e.maxHealth || !std::isfinite(eX) || eX < 0 ||
            eX > WorldMap::Width(l) - 40)
            return false;
        if (legacy && l == 4)
        {
            const int oldMax = 350 * (d == 0 ? 80 : d == 2 ? 125 : 100) / 100;
            if (eh > oldMax)
                return false;
            eh = (eh * e.maxHealth + oldMax - 1) / oldMax;
        }
        e.enemy->SetHealth(eh);
        e.x = WorldMap::ConstrainEnemyX(l, i, eX);
    }
    if (!(in >> n) || n < 0 || n > 32)
        return false;
    delete[] loot;
    loot = nullptr;
    lootCount = 0;
    for (int i = 0; i < n; ++i)
    {
        float lx;
        int k, r, t;
        if (!(in >> lx >> k >> r >> t) || !std::isfinite(lx) || lx < 0 || lx > WorldMap::Width(l) ||
            k < 0 || k > 3 || t < 0 || t > 1 || (k == 0 && (r < 0 || r > 3)) ||
            (k == 3 && (r < 0 || r >= 2)) || ((k == 1 || k == 2) && r != -1))
            return false;
        AddLoot(lx, k, r);
        (loot + i)->taken = t != 0;
    }
    EnsureSecrets(l);
    if (!inventory.ReadState(in, *player) || st > player->GetMaxStamina())
        return false;
    if (hp > player->GetMaxHealth())
    {
        if (!legacy || hp > (d == 0 ? 150 : 120))
            return false;
        hp = player->GetMaxHealth();
    }
    MigrateEncounters(savedEnemyCount);
    in.width(sizeof(magic));
    if (!(in >> magic) || !TextUtils::TextEquals(magic, "END"))
        return false;
    if (!ReadRegions(in, l, legacy))
        return false;
    in.clear();
    in.width(sizeof(magic));
    if (in >> magic)
    {
        if (!TextUtils::TextEquals(magic, "PROGRESSION_1") ||
            !(in >> experience >> bladeRank >> vigorRank >> guardRank) || experience < 0 ||
            experience > 1075 || bladeRank < 0 || bladeRank > 5 || vigorRank < 0 || vigorRank > 5 ||
            guardRank < 0 || guardRank > 5 || (guardRank > 0 && bladeRank == 0) ||
            GetSkillPoints() < 0)
            return false;
        // Saves made before automatic encounters end after PROGRESSION_1.
        in.width(sizeof(magic));
        if (in >> magic)
        {
            if (!TextUtils::TextEquals(magic, "STORY_1") || !(in >> storyMask) || storyMask < 0 ||
                storyMask > 15)
                return false;
        }
        else if (!in.eof())
            return false;
    }
    else if (in.eof())
    {
        experience = 0;
        for (int i = 0; i < enemyCount; ++i)
            if (!(enemies + i)->enemy->IsAlive())
                experience += l == 4 ? 100 : 25;
        for (int r = 1; r <= 4; ++r)
            if (r != l)
            {
                const RegionState &region = *(regions + r - 1);
                for (int i = 0; i < region.enemyCount; ++i)
                    if (!(region.enemies + i)->enemy->IsAlive())
                        experience += r == 4 ? 100 : 25;
            }
    }
    else
        return false;
    player->SetHealth(hp);
    player->SetStamina(st);
    player->SetMadness(mad);
    player->SetExceed(ex);
    x = px;
    return true;
}

int Battle::GetLastDamage(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->lastDamage : 0;
}
bool Battle::ConsumeImpact()
{
    bool result = impact;
    impact = false;
    return result;
}

bool Battle::WriteRegions(std::ostream &out) const
{
    int count = 0;
    for (int n = 1; n <= 4; ++n)
        if (n != levelNumber && HasVisited(n))
            ++count;
    out << "REGIONS_1 " << count << '\n';
    for (int n = 1; n <= 4; ++n)
    {
        if (n == levelNumber || !HasVisited(n))
            continue;
        const RegionState &r = *(regions + n - 1);
        out << n << ' ' << r.checkpoint << ' ' << r.checkpointFirst << ' ' << r.checkpointSecond
            << ' ' << r.enemyCount << '\n';
        for (int i = 0; i < r.enemyCount; ++i)
        {
            const EnemyState &e = *(r.enemies + i);
            out << e.enemy->GetHealth() << ' ' << e.x << '\n';
        }
        out << r.lootCount << '\n';
        for (int i = 0; i < r.lootCount; ++i)
        {
            const Loot &v = *(r.loot + i);
            out << v.x << ' ' << v.kind << ' ' << v.reward << ' ' << v.taken << '\n';
        }
    }
    out << "REGIONS_END\n";
    return !!out;
}
bool Battle::ReadRegions(std::istream &in, int activeLevel, bool legacy)
{
    char magic[32];
    in.width(sizeof(magic));
    if (!(in >> magic))
    {
        if (!in.eof())
            return false;

        ParkRegion();
        for (int n = 1; n < activeLevel; ++n)
        {
            if (!PrepareLevel(n))
                return false;
            for (int i = 0; i < enemyCount; ++i)
            {
                (enemies + i)->enemy->SetHealth(0);
                if (GetEnemyRank(i) > 0)
                    inventory.Grant(n, i);
            }
            for (int i = 0; i < lootCount; ++i)
                if ((loot + i)->kind != 3)
                    (loot + i)->taken = true;
            ParkRegion();
        }
        RestoreRegion(activeLevel);
        return true;
    }
    int count;
    if (!TextUtils::TextEquals(magic, "REGIONS_1") || !(in >> count) || count < 0 || count > 3)
        return false;
    ParkRegion();
    for (int j = 0; j < count; ++j)
    {
        int n, cp, c0, c1, ec;
        if (!(in >> n >> cp >> c0 >> c1 >> ec) || n < 1 || n > 4 || n == activeLevel ||
            (regions + n - 1)->enemyCount > 0 || cp < -1 || cp > 1 || c0 < 0 || c0 > 1 || c1 < 0 ||
            c1 > 1 || (cp == 0 && !c0) || (cp == 1 && !c1))
            return false;
        if (!PrepareLevel(n) || (ec != enemyCount && !(n < 4 && ec == enemyCount - 2)))
            return false;
        checkpoint = cp;
        *checkpointUsed = c0 != 0;
        *(checkpointUsed + 1) = c1 != 0;
        for (int i = 0; i < ec; ++i)
        {
            int hp;
            float x;
            EnemyState &e = *(enemies + i);
            if (!(in >> hp >> x) || hp < 0 || hp > e.maxHealth || !std::isfinite(x) || x < 0 ||
                x > WorldMap::Width(n) - 40)
                return false;
            if (legacy && n == 4)
            {
                const int oldMax = 350 * (difficulty == 0 ? 80 : difficulty == 2 ? 125 : 100) / 100;
                if (hp > oldMax)
                    return false;
                hp = (hp * e.maxHealth + oldMax - 1) / oldMax;
            }
            e.enemy->SetHealth(hp);
            e.x = WorldMap::ConstrainEnemyX(n, i, x);
        }
        int lc;
        if (!(in >> lc) || lc < 0 || lc > 32)
            return false;
        delete[] loot;
        loot = nullptr;
        lootCount = 0;
        for (int i = 0; i < lc; ++i)
        {
            float x;
            int k, r, t;
            if (!(in >> x >> k >> r >> t) || !std::isfinite(x) || x < 0 || x > WorldMap::Width(n) ||
                k < 0 || k > 3 || t < 0 || t > 1 || (k == 0 && (r < 0 || r > 3)) ||
                (k == 3 && (r < 0 || r >= 2)) || ((k == 1 || k == 2) && r != -1))
                return false;
            AddLoot(x, k, r);
            (loot + i)->taken = t != 0;
        }
        EnsureSecrets(n);
        MigrateEncounters(ec);
        ParkRegion();
    }
    in.width(sizeof(magic));
    if (!(in >> magic) || !TextUtils::TextEquals(magic, "REGIONS_END"))
        return false;
    RestoreRegion(activeLevel);
    return true;
}

int Battle::GetUpgradeRank(int branch) const
{
    return branch == 0 ? bladeRank : branch == 1 ? vigorRank : branch == 2 ? guardRank : 0;
}
bool Battle::Upgrade(int branch)
{
    if (!player || !player->IsAlive() || GetSkillPoints() <= 0 || branch < 0 || branch > 2 ||
        GetUpgradeRank(branch) >= 5 || (branch == 2 && bladeRank == 0))
        return false;
    int *rank = branch == 0 ? &bladeRank : branch == 1 ? &vigorRank : &guardRank;
    ++*rank;
    return true;
}
bool Battle::ResetUpgrades()
{
    if (!player || !player->IsAlive() || (!bladeRank && !vigorRank && !guardRank))
        return false;
    bladeRank = vigorRank = guardRank = 0;
    return true;
}

float Battle::GetEnemyStagger(int i) const
{
    return i >= 0 && i < enemyCount && (enemies + i)->stagger > 0 ? (enemies + i)->stagger : 0;
}

float Battle::GetEnemyWindupDuration(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->windupDuration : 0.32f;
}
float Battle::GetEnemyStrikeDuration(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->strikeDuration : 0.24f;
}
bool Battle::IsEnemyFacingRight(int i) const
{
    return i >= 0 && i < enemyCount && (enemies + i)->facingRight;
}
int Battle::GetMiniAttack(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->miniAttack : 0;
}
float Battle::GetMiniLeft(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->dangerLeft : 0;
}
float Battle::GetMiniRight(int i) const
{
    return i >= 0 && i < enemyCount ? (enemies + i)->dangerRight : 0;
}
float Battle::GetProjectileAngle(int i) const
{
    return HasProjectile(i)
               ? std::atan2((enemies + i)->projectileVY, (enemies + i)->projectileSpeed) *
                     57.2957795f
               : 0;
}
bool Battle::IsShadowMoving(int i) const
{
    return i >= 0 && i < 2 && (shadows + i)->moving;
}
float Battle::GetShadowStrike(int i) const
{
    return i >= 0 && i < 2 ? (shadows + i)->strike : 0;
}
