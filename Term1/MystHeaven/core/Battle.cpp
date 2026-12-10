#include "Battle.h"
#include "FileManager.h"
#include "WorldMap.h"
#include <fstream>
#include <cstdio>
#include <cmath>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

Battle::Battle() : loot(nullptr), lootCount(0), checkpoint(-1), checkpointUsed{false,false}, difficulty(1), poisonTime(0), poisonTick(0), player(nullptr), enemies(nullptr), enemyCount(0), levelNumber(1),
    cooldown(0), regen(0), attackTime(0), attackRight(true), dodgeTime(0), comboTime(0), attackDuration(0.2f), dodgeRight(true), spinning(false), combo(0) { ResetBoss(); }

void Battle::SetDifficulty(int value) { difficulty = value>=0 && value<=2 ? value : 1; }

Battle::~Battle() { ClearEnemies(); delete[] loot; ClearRegions(); delete[] regions; }
void Battle::ClearEnemies(){for(int i=0;i<enemyCount;++i)delete (enemies+i)->enemy;delete[] enemies;enemies=nullptr;enemyCount=0;}

bool Battle::Load(const char* path)
{
    ClearEnemies();
    ClearRegions();
    delete[] loot;loot=nullptr;lootCount=0;checkpoint=-1;
    enemies = nullptr;
    enemyCount = 0;
    player = nullptr;
    levelNumber = 1;
    catalog.Clear();
    cooldown = regen = attackTime = dodgeTime = comboTime = 0; pendingDamage=0; impact=false; parryTime=counterTime=parryCooldown=0;
    combo = 0; spinning = false;
    attackRight = true;
    if (FileManager::Load(catalog, path) < 0) return false;
    for (int i = 0; i < catalog.GetCount(); ++i)
    {
        if (!player) player = dynamic_cast<Warrior*>(catalog.Get(i));
    }
    poisonTime = poisonTick = 0;
    if (player) { if (difficulty==0) { player->SetMaxHealth(125); player->SetHealth(125); } }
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
        Enemy* candidate = dynamic_cast<Enemy*>(catalog.Get(i));
        if (candidate && candidate->GetLevelNumber() == number) ++count;
    }
    if (count == 0) return false;
    int originalCount=count;
    if(number!=4)count*=2;
    EnemyState* next = new EnemyState[count];
    int index = 0;
    for (int i = 0; i < catalog.GetCount(); ++i)
    {
        Enemy* candidate = dynamic_cast<Enemy*>(catalog.Get(i));
        if (candidate && candidate->GetLevelNumber() == number)
        {
            EnemyState* state = next + index;
            state->enemy = new Enemy(*candidate);
            state->x = WorldMap::EnemyX(number,index);
            state->cooldown = 0;
            state->hitTime = 0; state->lastDamage=0;
            state->strikeTime=state->deathTime=0; state->moving=false;
            state->windup = 0; state->projectile = false;
            state->projectileX = state->projectileY = state->projectileSpeed = state->projectileLife = 0;
            state->enemy->SetHealth(candidate->GetHealth() * (difficulty==0?80:(difficulty==2?125:100))/100);
            state->maxHealth = state->enemy->GetHealth();
            ++index;
        }
    }
    if(number!=4)for(int i=0;i<originalCount;++i){EnemyState* dest=next+originalCount+i;*dest=*(next+i);dest->enemy=new Enemy(*(next+i)->enemy);dest->x=WorldMap::EnemyX(number,originalCount+i);}
    ClearEnemies();
    enemies = next;
    delete[] loot;loot=nullptr;lootCount=0;checkpoint=-1;*checkpointUsed=false;*(checkpointUsed+1)=false;
    if(number!=4){AddLoot(320,1,-1);AddLoot(WorldMap::Width(number)*0.5f-180,2,-1);AddLoot(WorldMap::Width(number)-400,1,-1);}
    EnsureSecrets(number);
    enemyCount = count;
    levelNumber = number;
    ResetBoss();
    poisonTime = poisonTick = 0;
    cooldown = regen = attackTime = dodgeTime = comboTime = 0; pendingDamage=0; impact=false; parryTime=counterTime=parryCooldown=0;
    combo = 0; spinning = false;
    return true;
}

void Battle::ClearRegions()
{
    for(int n=0;n<4;++n){RegionState& r=*(regions+n);for(int i=0;i<r.enemyCount;++i)delete (r.enemies+i)->enemy;delete[] r.enemies;delete[] r.loot;r=RegionState{};}
}
void Battle::ParkRegion()
{
    RegionState& r=*(regions+levelNumber-1);
    r.enemies=enemies;r.enemyCount=enemyCount;r.loot=loot;r.lootCount=lootCount;
    r.checkpoint=checkpoint;r.checkpointFirst=*checkpointUsed;r.checkpointSecond=*(checkpointUsed+1);
    enemies=nullptr;enemyCount=0;loot=nullptr;lootCount=0;
}
void Battle::RestoreRegion(int number)
{
    RegionState& r=*(regions+number-1);
    enemies=r.enemies;enemyCount=r.enemyCount;loot=r.loot;lootCount=r.lootCount;
    checkpoint=r.checkpoint;*checkpointUsed=r.checkpointFirst;*(checkpointUsed+1)=r.checkpointSecond;
    r=RegionState{};levelNumber=number;
    for(int i=0;i<enemyCount;++i){EnemyState& e=*(enemies+i);e.cooldown=0.8f;e.windup=e.hitTime=e.strikeTime=e.deathTime=0;e.projectile=false;e.moving=false;e.lastDamage=0;e.lift=e.liftSpeed=0;}
    ResetBoss();cooldown=regen=attackTime=dodgeTime=comboTime=0;pendingDamage=0;impact=false;parryTime=counterTime=parryCooldown=0;combo=0;spinning=false;
}
bool Battle::HasVisited(int number) const
{
    return number>=1&&number<=4&&((number==levelNumber&&enemyCount>0)||(regions+number-1)->enemyCount>0);
}
bool Battle::IsRegionCleared(int number) const
{
    if(!HasVisited(number))return false;
    if(number==levelNumber)return GetAliveCount()==0;
    const RegionState& r=*(regions+number-1);
    for(int i=0;i<r.enemyCount;++i)if((r.enemies+i)->enemy->IsAlive())return false;
    return true;
}
bool Battle::CanTravelTo(int number) const
{
    if(!player||!player->IsAlive()||number==levelNumber||number<1||number>4)return false;
    if(number==1)return levelNumber==2||levelNumber==3;
    if(number==2)return (levelNumber==1&&IsRegionCleared(1))||levelNumber==3;
    if(number==3)return (levelNumber==1&&IsRegionCleared(1))||levelNumber==2||levelNumber==4;
    return levelNumber==3&&IsRegionCleared(1)&&IsRegionCleared(2)&&IsRegionCleared(3);
}
bool Battle::TravelTo(int number)
{
    if(!CanTravelTo(number))return false;
    int previous=levelNumber;float oldPoison=poisonTime,oldTick=poisonTick;
    ParkRegion();
    if(HasVisited(number))RestoreRegion(number);
    else if(!PrepareLevel(number)){RestoreRegion(previous);return false;}
    poisonTime=oldPoison;poisonTick=oldTick;
    return true;
}
bool Battle::NextLevel()
{
    return GetAliveCount()==0&&TravelTo(levelNumber+1);
}
int Battle::GetLevelNumber() const { return levelNumber; }
int Battle::GetEnemyMaxHealth(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->maxHealth : 0;
}
bool Battle::IsFinished() const
{
    return player && player->IsAlive() && levelNumber == 4 && enemyCount > 0 && GetAliveCount() == 0;
}

bool Battle::Overlaps(const PlayerMovement& movement, float left, float right) const
{
    return movement.GetX() < right && movement.GetX() + movement.GetWidth() > left
        && movement.GetY() < movement.GetGroundY()
        && movement.GetY() + movement.GetHeight() > movement.GetGroundY() - 60;
}

void Battle::UpdateVisualTimers(float dt)
{
    if(dt<=0)return;
    attackTime-=dt;
    for(int i=0;i<enemyCount;++i){EnemyState& state=*(enemies+i);state.moving=false;if(state.hitTime>0)state.hitTime-=dt;if(state.strikeTime>0)state.strikeTime-=dt;if(state.deathTime>0)state.deathTime-=dt;}
}

void Battle::Update(float dt, const PlayerMovement& movement)
{
    if (!player || !player->IsAlive() || dt <= 0) return;
    if (dt > 0.05f) dt = 0.05f;
    UpdateVisualTimers(dt);
    if(pendingDamage>0 && GetAttackProgress()>=0.46f){int damage=pendingDamage;pendingDamage=0;ResolveAttack(movement,attackRight,spinning,damage);}
    inventory.Update(dt);
    if (poisonTime > 0)
    {
        poisonTime -= dt; poisonTick += dt;
        if (poisonTick >= 1.0f)
        {
            poisonTick -= 1.0f;
            player->TakeDamage(4 * (100 - inventory.GetPoisonResistance()) / 100);
            if (!player->IsAlive()) return;
        }
    }
    cooldown -= dt; comboTime -= dt; parryTime-=dt; counterTime-=dt; parryCooldown-=dt;
    if (comboTime <= 0) combo = 0;
    // Dodge remains active during this tick's collision checks.
    regen += dt * (difficulty==0?22:(difficulty==2?14:18));
    if (regen >= 1)
    {
        int amount = static_cast<int>(regen);
        player->SetStamina(player->GetStamina() + amount);
        regen -= amount;
    }
    for (int i = 0; i < enemyCount && player->IsAlive(); ++i)
    {
        EnemyState& state = *(enemies + i);
        Enemy* enemy = state.enemy;
        if (state.projectile)
        {
            state.projectileX += state.projectileSpeed * dt;
            state.projectileLife -= dt;
            if (state.projectileLife <= 0 || state.projectileX < 0 || state.projectileX > WorldMap::Width(levelNumber))
                state.projectile = false;
            else if (state.projectileX + 10 > movement.GetX() && state.projectileX - 10 < movement.GetX() + movement.GetWidth()
                && state.projectileY + 10 > movement.GetY() && state.projectileY - 10 < movement.GetY() + movement.GetHeight())
            {
                if (!IsDodging()) DamagePlayer(enemy->GetDamage(), enemy->GetDamageType());
                state.projectile = false;
            }
        }
        if(state.lift>0 || state.liftSpeed>0){
            state.liftSpeed-=900*dt; state.lift+=state.liftSpeed*dt;
            if(state.lift<=0){state.lift=state.liftSpeed=0;}
            else {state.windup=0;state.moving=false;continue;}
        }
        if (!enemy->IsAlive()) { state.projectile = false; continue; }
        if (levelNumber == 4) { UpdateBoss(dt, movement); continue; }
        state.cooldown -= dt * (difficulty==0?0.85f:(difficulty==2?1.15f:1.0f));
        bool magic = enemy->GetDamageType() == DAMAGE_MAGIC || enemy->GetDamageType() == DAMAGE_ENERGY;
        bool tactical = enemy->GetIntelligence() != INTEL_LOW;
        bool high = enemy->GetIntelligence() == INTEL_HIGH;
        const bool reachable = movement.GetY()+movement.GetHeight() > movement.GetGroundY()-100;
        float reach = magic ? 150.0f : 40.0f;
        float detection = high ? 520.0f : tactical ? 420.0f : 300.0f;
        float speed = levelNumber == 1 && i % 4 == 2 ? 155.0f : (tactical ? 100.0f : 85.0f);
        float distance = movement.GetX() + movement.GetWidth()/2 - (state.x + 20);
        float absolute = distance < 0 ? -distance : distance;
        if (state.windup > 0)
        {
            state.moving=false;
            state.windup -= dt * (difficulty==0?0.85f:(difficulty==2?1.15f:1.0f));
            if (state.windup <= 0)
            {
                if (magic && !state.projectile && reachable && absolute <= 340.0f)
                {
                    state.projectile = true;
                    state.projectileX = state.x + 20;
                    state.projectileY = movement.GetGroundY() - 35;
                    state.projectileSpeed = distance >= 0 ? 310.0f : -310.0f;
                    state.projectileLife = 2.5f;
                }
                else if (!magic && !IsDodging() && Overlaps(movement, state.x - 15, state.x + 55))
                {
                    bool damaged=DamagePlayer(enemy->GetDamage(), enemy->GetDamageType());
                    if(damaged && enemy->GetDamageType() == DAMAGE_PSYCHIC) player->AddMadness(8);
                    if (damaged && levelNumber==3 && i%4==2) { poisonTime=3.0f; poisonTick=0; }
                }
                state.strikeTime=0.32f;
                state.cooldown = magic ? (high ? 1.15f : 1.4f) : (tactical ? 1.0f : 0.8f);
            }
            continue;
        }
        float previousX=state.x;
        if (state.strikeTime <= 0 && reachable && absolute < detection){
            // Casters keep a safe firing distance; tactical melee retreats during recovery.
            if (magic && absolute < (high ? 145.0f : 95.0f))
                state.x += (distance > 0 ? -speed : speed)*dt;
            else if (!magic && tactical && state.cooldown > 0.35f && absolute < 65.0f)
                state.x += (distance > 0 ? -speed : speed)*dt*0.65f;
            else if (absolute > (magic ? 220.0f : reach))
                state.x += (distance > 0 ? speed : -speed)*dt;
        }
        if (state.x < 0) state.x = 0;
        if (state.x > WorldMap::Width(levelNumber)-40) state.x = WorldMap::Width(levelNumber)-40;
        if(WorldMap::IsGap(levelNumber,state.x+20))state.x=previousX;
        state.moving=state.x!=previousX;
        if (reachable && state.strikeTime <= 0 && state.cooldown <= 0 && (!magic || !state.projectile) && absolute <= (magic ? 260.0f : 48.0f)
            && (magic || Overlaps(movement, state.x - 15, state.x + 55)))
            state.windup = magic ? (high ? 0.48f : 0.55f) : 0.32f;
    }
    if (dodgeTime > 0) dodgeTime -= dt;
}

void Battle::Attack(const PlayerMovement& movement, bool facingRight)
{
    PerformAttack(movement, facingRight, false);
}
void Battle::Spin(const PlayerMovement& movement, bool facingRight)
{
    PerformAttack(movement, facingRight, true);
}
void Battle::PerformAttack(const PlayerMovement& movement, bool facingRight, bool spin)
{
    if (!player || !player->IsAlive() || cooldown > 0 || IsDodging() || IsParrying()) return;
    if (spin && player->GetStamina() < 25) return;
    int damage = player->Strike();
    if (damage < 0) return;
    skill = 0;
    if(!spin && counterTime>0){skill=4;counterTime=0;damage=damage*2;}
    spinning = spin;
    if (spin) { player->SetStamina(player->GetStamina()-15); damage = damage*3/2; combo = 0; }
    else { combo = combo % 3 + 1; damage = damage * (100 + (combo-1)*20)/100; }
    damage = inventory.ModifyDamage(damage, combo, *player);
    comboTime = 0.9f;
    attackDuration = spin ? 0.48f : 0.26f;
    cooldown = spin ? 0.75f : (combo == 3 ? 0.48f : 0.30f);
    attackTime = attackDuration; attackRight = facingRight;
    pendingDamage=damage;
}
bool Battle::Skill(const PlayerMovement& movement, bool facingRight, int kind)
{
    if(kind!=1 && kind!=2) return false;
    const int cost=kind==1?30:40;
    if(!player || !player->IsAlive() || cooldown>0 || IsDodging() || IsParrying() || player->GetStamina()<cost) return false;
    const float savedCounter=counterTime;counterTime=0;
    PerformAttack(movement,facingRight,false);counterTime=savedCounter;
    if(!IsAttacking() || pendingDamage<=0) return false;
    skill=kind;
    player->SetStamina(player->GetStamina()-(cost-10));
    pendingDamage=pendingDamage*(kind==1?150:180)/100;
    attackDuration=kind==1?0.42f:0.55f;
    attackTime=attackDuration; cooldown=kind==1?0.85f:1.1f;
    return true;
}
void Battle::ResolveAttack(const PlayerMovement& movement, bool facingRight, bool spin, int damage)
{
    float center = movement.GetX() + movement.GetWidth()/2;
    float reach = skill==1?130.0f:skill==2?190.0f:skill==4?115.0f:80.0f;
    float left = spin ? center-110 : (facingRight ? center : center-reach);
    float right = spin ? center+110 : (facingRight ? center+reach : center);
    if (levelNumber == 4)
    {
        for (int i = 0; i < 2; ++i)
        {
            ShadowState& shadow = *(shadows+i);
            if (shadow.health > 0 && left < shadow.x+40 && right > shadow.x &&
                movement.GetY()+movement.GetHeight() > movement.GetGroundY()-75)
                shadow.health = shadow.health > damage ? shadow.health-damage : 0;
        }
    }
    for (int i = 0; i < enemyCount; ++i)
    {
        EnemyState& state = *(enemies + i);
        if (state.enemy->IsAlive() && left < state.x + 40 && right > state.x
            && movement.GetY() < movement.GetGroundY()-state.lift
            && movement.GetY() + movement.GetHeight() > movement.GetGroundY()-state.lift-90)
        {
            int oldHp=state.enemy->GetHealth();
            state.enemy->TakeDamage(damage);
            state.lastDamage=oldHp-state.enemy->GetHealth(); impact=true;
            if(levelNumber!=4 && state.enemy->IsAlive()){float nx=state.x+(state.x+20>=center?1:-1)*(spin?28.0f:15.0f);if(nx>=0 && nx<=WorldMap::Width(levelNumber)-40 && !WorldMap::IsGap(levelNumber,nx+20))state.x=nx;}
            if (!state.enemy->IsAlive())
            {
                state.deathTime=0.65f;
                if(levelNumber==4)inventory.Grant(levelNumber,i);
                else if((levelNumber==1&&(i==0||i==2))||(levelNumber==2&&(i==1||i==3))||(levelNumber==3&&(i==0||i==1))){float drop=state.x+20;while(WorldMap::IsGap(levelNumber,drop))drop+=5;AddLoot(drop,0,i);}
                if (levelNumber == 4) ResetBoss();
            }
            if(levelNumber!=4 && state.enemy->IsAlive()){
                if(skill==3){state.lift=1;state.liftSpeed=440;state.windup=0;}
                else if(!movement.IsGrounded() && state.lift>0){state.liftSpeed=150;state.windup=0;}
            }
            state.hitTime = 0.22f;
        }
    }
}

void Battle::Charge() { if (player && player->IsAlive() && cooldown <= 0 && !IsDodging()) player->RevExceed(); }
const Warrior* Battle::GetPlayer() const { return player; }
int Battle::GetEnemyCount() const { return enemyCount; }
const Enemy* Battle::GetEnemy(int index) const { return index >= 0 && index < enemyCount ? (enemies + index)->enemy : nullptr; }
float Battle::GetEnemyX(int index) const { return index >= 0 && index < enemyCount ? (enemies + index)->x : 0; }
const Enemy* Battle::GetEnemy() const { return GetEnemy(0); }
float Battle::GetEnemyX() const { return GetEnemyX(0); }
int Battle::GetAliveCount() const
{
    int count = 0;
    for (int i = 0; i < enemyCount; ++i) if ((enemies + i)->enemy->IsAlive()) ++count;
    return count;
}
bool Battle::IsAttacking() const { return attackTime > 0; }
bool Battle::IsAttackRight() const { return attackRight; }

float Battle::GetAttackProgress() const
{
    if (attackTime <= 0) return 1.0f;
    return 1.0f - attackTime / attackDuration;
}
float Battle::GetHitTime(int index) const
{
    return index >= 0 && index < enemyCount ? (enemies + index)->hitTime : 0.0f;
}

bool Battle::StartDodge(bool facingRight)
{
    if (!player || !player->IsAlive() || IsDodging() || IsParrying() || cooldown > 0 || player->GetStamina() < 20) return false;
    player->SetStamina(player->GetStamina()-20);
    dodgeTime = 0.32f; dodgeRight = facingRight; cooldown = 0.5f; return true;
}
bool Battle::IsDodging() const { return dodgeTime > 0; }
float Battle::GetDodgeProgress() const { return IsDodging() ? 1-dodgeTime/0.32f : 1; }
bool Battle::IsDodgeRight() const { return dodgeRight; }
int Battle::GetCombo() const { return combo; }
bool Battle::IsSpinning() const { return IsAttacking() && spinning; }
float Battle::GetEnemyWindup(int i) const { return i>=0 && i<enemyCount ? (enemies+i)->windup : 0; }
float Battle::GetEnemyStrikeTime(int i) const { return i>=0&&i<enemyCount?(enemies+i)->strikeTime:0; }
float Battle::GetEnemyDeathTime(int i) const { return i>=0&&i<enemyCount?(enemies+i)->deathTime:0; }
bool Battle::IsEnemyMoving(int i) const {return i>=0&&i<enemyCount&&(enemies+i)->moving;}
bool Battle::HasProjectile(int i) const { return i>=0 && i<enemyCount && (enemies+i)->projectile; }
float Battle::GetProjectileX(int i) const { return HasProjectile(i) ? (enemies+i)->projectileX : 0; }
float Battle::GetProjectileY(int i) const { return HasProjectile(i) ? (enemies+i)->projectileY : 0; }

const Inventory& Battle::GetInventory() const { return inventory; }
bool Battle::UseItem(int index) { return player && player->IsAlive() && inventory.Use(index,*player); }
bool Battle::UseElixir() { return player && player->IsAlive() && inventory.Heal(*player); }
bool Battle::IsPoisoned() const { return poisonTime>0; }
bool Battle::DamagePlayer(int amount,DamageType type) {
    if(IsParrying()){parryTime=0;counterTime=1.2f;cooldown=0;impact=true;return false;}
    player->TakeDamage(inventory.ReduceDamage(amount*(difficulty==0?70:(difficulty==2?130:100))/100,type));return true;
}
bool Battle::Parry(){if(!player||!player->IsAlive()||cooldown>0||IsDodging()||parryCooldown>0||player->GetStamina()<15)return false;player->SetStamina(player->GetStamina()-15);parryTime=.24f;parryCooldown=.85f;return true;}
bool Battle::Launch(PlayerMovement& movement,bool facingRight){if(!movement.IsGrounded()||!player||!player->IsAlive()||cooldown>0||IsDodging()||IsParrying()||player->GetStamina()<25)return false;const float savedCounter=counterTime;counterTime=0;PerformAttack(movement,facingRight,false);counterTime=savedCounter;if(!IsAttacking()||pendingDamage<=0)return false;skill=3;player->SetStamina(player->GetStamina()-15);attackDuration=.26f;attackTime=attackDuration;cooldown=.34f;return true;}
float Battle::GetEnemyLift(int index) const{return index>=0&&index<enemyCount?(enemies+index)->lift:0;}

void Battle::ResetBoss()
{
    bossAttack = bossSequence = 0;
    bossEffectTime = 0;
    for (int i=0;i<2;++i) { ShadowState& s=*(shadows+i); s.x=0; s.cooldown=0; s.health=0; }
}
int Battle::GetBossPhase() const
{
    if (levelNumber!=4 || enemyCount==0 || !enemies->enemy->IsAlive()) return 0;
    return enemies->enemy->GetHealth()*5 <= enemies->maxHealth*2 ? 2 : 1;
}
int Battle::GetBossAttack() const { return bossAttack; }
float Battle::GetBossEffectTime() const { return bossEffectTime; }
float Battle::GetBossRadius() const { return GetBossPhase()==2 ? 220.0f : 160.0f; }
int Battle::GetShadowHealth(int i) const { return i>=0 && i<2 ? (shadows+i)->health : 0; }
float Battle::GetShadowX(int i) const { return i>=0 && i<2 ? (shadows+i)->x : 0; }
void Battle::UpdateBoss(float dt, const PlayerMovement& movement)
{
    EnemyState& state = *enemies;
    const bool second = GetBossPhase()==2;
    const float center = movement.GetX()+movement.GetWidth()/2;
    float distance = center-(state.x+20);
    float absolute = distance<0?-distance:distance;
    if (bossEffectTime>0) bossEffectTime-=dt;
    state.cooldown-=dt*(difficulty==0?0.85f:(difficulty==2?1.15f:1.0f));
    if (state.windup>0)
    {
        state.windup-=dt*(difficulty==0?0.85f:(difficulty==2?1.15f:1.0f));
        if (state.windup<=0)
        {
            if (bossAttack==1 && !IsDodging() && Overlaps(movement,state.x-(second?90:65),state.x+(second?130:105)))
                DamagePlayer(second?30:25,DAMAGE_PHYSICAL);
            if (bossAttack==2 && !IsDodging() && absolute<=GetBossRadius())
            { if(DamagePlayer(second?20:15,DAMAGE_PSYCHIC)) player->AddMadness(8); }
            if (bossAttack==3)
            {
                for (int i=0;i<2;++i)
                {
                    ShadowState& s=*(shadows+i);
                    if (s.health<=0) { s.x=state.x+(i==0?-130:130); if(s.x<0)s.x=0; if(s.x>2960)s.x=2960; s.health=second?30:20; s.cooldown=0.7f; }
                }
            }
            bossEffectTime=0.3f;state.strikeTime=0.32f;
            state.cooldown=second?0.65f:1.15f;
        }
    }
    else if (absolute<600 && absolute>65)
    {
        state.x+=(distance>0?1:-1)*(second?115.0f:75.0f)*dt;state.moving=true;
        if(state.x<0)state.x=0;
        if(state.x>2960)state.x=2960;
    }
    if (state.windup<=0 && state.cooldown<=0 && absolute< (second?100:80))
    {
        bossAttack=bossSequence%3+1; ++bossSequence;
        state.windup=second?0.48f:0.85f;
    }
    for(int i=0;i<2 && player->IsAlive();++i)
    {
        ShadowState& s=*(shadows+i); if(s.health<=0)continue;
        float d=center-(s.x+20); float a=d<0?-d:d;
        s.cooldown-=dt;
        if(a>35)s.x+=(d>0?1:-1)*(second?125.0f:90.0f)*dt;
        if(s.x<0)s.x=0;
        if(s.x>2960)s.x=2960;
        if(s.cooldown<=0 && a<45 && Overlaps(movement,s.x-10,s.x+50))
        { if(!IsDodging())DamagePlayer(10,DAMAGE_PHYSICAL); s.cooldown=1.1f; }
    }
}

void Battle::AddLoot(float x,int kind,int reward){Loot* next=new Loot[lootCount+1];for(int i=0;i<lootCount;++i)*(next+i)=*(loot+i);*(next+lootCount)=Loot{x,kind,reward,false};delete[] loot;loot=next;++lootCount;}
int Battle::GetLootCount() const{return lootCount;}
float Battle::GetLootX(int index) const{return index>=0&&index<lootCount?(loot+index)->x:0;}
int Battle::GetLootKind(int index) const{return index>=0&&index<lootCount&&!(loot+index)->taken?(loot+index)->kind:-1;}
void Battle::EnsureSecrets(int level){
    for(int k=0;k<WorldMap::SecretCount(level);++k){
        bool exists=false;for(int i=0;i<lootCount;++i)if((loot+i)->kind==3&&(loot+i)->reward==k)exists=true;
        if(!exists)AddLoot(WorldMap::SecretX(level,k),3,k);
    }
}
float Battle::GetLootFeet(int index) const {return index>=0&&index<lootCount&&(loot+index)->kind==3?WorldMap::SecretFeet((loot+index)->reward):500;}
int Battle::GetSecretsFound() const {int n=0;for(int i=0;i<lootCount;++i)if((loot+i)->kind==3&&(loot+i)->taken)++n;return n;}
bool Battle::Interact(float x,float feet){
    if(!player||!player->IsAlive())return false;
    for(int i=0;i<lootCount;++i){Loot& item=*(loot+i);float d=x-item.x;
        if(!item.taken&&std::abs(d)<65&&std::abs(feet-GetLootFeet(i))<(item.kind==3?22:90)&&feet<=520){
            if(item.kind==0)inventory.Grant(levelNumber,item.reward);
            else {inventory.AddPotion();if(item.kind==3)inventory.AddPotion();}
            item.taken=true;return true;
        }
    }
    if(feet<410||feet>520)return false;
    for(int i=0;i<2;++i){float d=x-WorldMap::CheckpointX(levelNumber,i);if(d>-75&&d<75){checkpoint=i;if(!*(checkpointUsed+i)){player->Heal(player->GetMaxHealth());player->SetStamina(player->GetMaxStamina());*(checkpointUsed+i)=true;}poisonTime=poisonTick=0;return true;}}return false;
}
bool Battle::HasCheckpoint() const{return checkpoint>=0;}
float Battle::GetCheckpointX() const{return HasCheckpoint()?WorldMap::CheckpointX(levelNumber,checkpoint):100;}
void Battle::Fall(){if(player)player->SetHealth(0);}
bool Battle::Respawn(){if(!player||player->IsAlive())return false;player->SetHealth(player->GetMaxHealth());player->SetStamina(player->GetMaxStamina());poisonTime=poisonTick=0;cooldown=regen=attackTime=dodgeTime=comboTime=0;pendingDamage=0;impact=false;parryTime=counterTime=parryCooldown=0;combo=0;spinning=false;for(int i=0;i<enemyCount;++i){EnemyState& s=*(enemies+i);s.x=WorldMap::EnemyX(levelNumber,i);s.projectile=false;s.windup=0;s.cooldown=0.8f;s.hitTime=s.strikeTime=s.deathTime=0;s.lastDamage=0;s.moving=false;s.lift=s.liftSpeed=0;}ResetBoss();return true;}
bool Battle::CanExit(float x) const{return levelNumber==4||x>WorldMap::Width(levelNumber)-230;}

bool Battle::SaveProgress(const char* path,float x) const
{
    if(!path||!*path||!player||!player->IsAlive()||enemyCount<=0)return false;
    // Restore on solid ground, not in the middle of a jump or a gap.
    if(!std::isfinite(x)||x<0||x>WorldMap::Width(levelNumber)-40||WorldMap::IsGap(levelNumber,x+20))x=HasCheckpoint()?GetCheckpointX()-20:100;
    char temp[512];if(std::snprintf(temp,sizeof(temp),"%s.tmp",path)>=static_cast<int>(sizeof(temp)))return false;
    std::ofstream out(temp);if(!out)return false;
    out.precision(9);
    out<<"MYSTHEAVEN_SAVE_1\n"<<difficulty<<' '<<levelNumber<<' '<<x<<' '<<player->GetHealth()<<' '<<player->GetStamina()<<' '<<player->GetMadness()<<' '<<player->GetExceed()<<'\n';
    out<<checkpoint<<' '<<*checkpointUsed<<' '<<*(checkpointUsed+1)<<'\n';
    out<<enemyCount<<'\n';for(int i=0;i<enemyCount;++i){const EnemyState& e=*(enemies+i);out<<e.enemy->GetHealth()<<' '<<e.x<<'\n';}
    out<<lootCount<<'\n';for(int i=0;i<lootCount;++i){const Loot& l=*(loot+i);out<<l.x<<' '<<l.kind<<' '<<l.reward<<' '<<l.taken<<'\n';}
    inventory.WriteState(out);out<<"END\n";WriteRegions(out);out.close();if(!out){std::remove(temp);return false;}
#ifdef _WIN32
    if(!MoveFileExA(temp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){std::remove(temp);return false;}
#else
    if(std::rename(temp,path)!=0){std::remove(temp);return false;}
#endif
    return true;
}
bool Battle::LoadProgress(const char* path,float& x)
{
    // Call on a fresh Battle; discard it on any failure.
    std::ifstream in(path);char magic[32];in.width(sizeof(magic));
    int d,l,hp,st,mad,ex,cp,c0,c1,n;float px;
    if(!(in>>magic)||!TextEquals(magic,"MYSTHEAVEN_SAVE_1"))return false;
    if(!(in>>d>>l>>px>>hp>>st>>mad>>ex)||d<0||d>2||l<1||l>4||!std::isfinite(px)||px<0||px>WorldMap::Width(l)-40||WorldMap::IsGap(l,px+20)||hp<1||st<0||mad<0||ex<0||ex>Warrior::GetMaxExceed())return false;
    SetDifficulty(d);if(!Load("data/mystheaven.txt")||(l!=1&&!PrepareLevel(l)))return false;
    if(!(in>>cp>>c0>>c1)||cp< -1||cp>1||c0<0||c0>1||c1<0||c1>1||(cp==0&&!c0)||(cp==1&&!c1))return false;
    checkpoint=cp;*checkpointUsed=c0!=0;*(checkpointUsed+1)=c1!=0;
    if(!(in>>n)||n!=enemyCount)return false;
    for(int i=0;i<n;++i){int eh;float eX;EnemyState& e=*(enemies+i);if(!(in>>eh>>eX)||eh<0||eh>e.maxHealth||!std::isfinite(eX)||eX<0||eX>WorldMap::Width(l)-40)return false;e.enemy->SetHealth(eh);e.x=eX;}
    if(!(in>>n)||n<0||n>32)return false;
    delete[] loot;loot=nullptr;lootCount=0;
    for(int i=0;i<n;++i){float lx;int k,r,t;if(!(in>>lx>>k>>r>>t)||!std::isfinite(lx)||lx<0||lx>WorldMap::Width(l)||k<0||k>3||t<0||t>1||(k==0&&(r<0||r>3))||(k==3&&(r<0||r>=2))||((k==1||k==2)&&r!=-1))return false;AddLoot(lx,k,r);(loot+i)->taken=t!=0;}
    EnsureSecrets(l);
    if(!inventory.ReadState(in,*player)||hp>player->GetMaxHealth()||st>player->GetMaxStamina())return false;
    in.width(sizeof(magic));if(!(in>>magic)||!TextEquals(magic,"END"))return false;
    if(!ReadRegions(in,l))return false;
    player->SetHealth(hp);player->SetStamina(st);player->SetMadness(mad);player->SetExceed(ex);x=px;return true;
}

int Battle::GetLastDamage(int index) const {return index>=0 && index<enemyCount?(enemies+index)->lastDamage:0;}
bool Battle::ConsumeImpact(){bool result=impact;impact=false;return result;}

// Optional extension after END keeps old single-region saves readable.
bool Battle::WriteRegions(std::ostream& out) const
{
    int count=0;for(int n=1;n<=4;++n)if(n!=levelNumber&&HasVisited(n))++count;
    out<<"REGIONS_1 "<<count<<'\n';
    for(int n=1;n<=4;++n){if(n==levelNumber||!HasVisited(n))continue;const RegionState& r=*(regions+n-1);
        out<<n<<' '<<r.checkpoint<<' '<<r.checkpointFirst<<' '<<r.checkpointSecond<<' '<<r.enemyCount<<'\n';
        for(int i=0;i<r.enemyCount;++i){const EnemyState& e=*(r.enemies+i);out<<e.enemy->GetHealth()<<' '<<e.x<<'\n';}
        out<<r.lootCount<<'\n';for(int i=0;i<r.lootCount;++i){const Loot& v=*(r.loot+i);out<<v.x<<' '<<v.kind<<' '<<v.reward<<' '<<v.taken<<'\n';}
    }
    out<<"REGIONS_END\n";return !!out;
}
bool Battle::ReadRegions(std::istream& in,int activeLevel)
{
    char magic[32];in.width(sizeof(magic));
    if(!(in>>magic)){
        if(!in.eof())return false;
        // Legacy saves only recorded the active level. Earlier levels were required to be cleared.
        ParkRegion();
        for(int n=1;n<activeLevel;++n){if(!PrepareLevel(n))return false;for(int i=0;i<enemyCount;++i)(enemies+i)->enemy->SetHealth(0);for(int i=0;i<lootCount;++i)if((loot+i)->kind!=3)(loot+i)->taken=true;ParkRegion();}
        RestoreRegion(activeLevel);return true;
    }
    int count;if(!TextEquals(magic,"REGIONS_1")||!(in>>count)||count<0||count>3)return false;
    ParkRegion();
    for(int j=0;j<count;++j){int n,cp,c0,c1,ec;
        if(!(in>>n>>cp>>c0>>c1>>ec)||n<1||n>4||n==activeLevel||(regions+n-1)->enemyCount>0||cp< -1||cp>1||c0<0||c0>1||c1<0||c1>1||(cp==0&&!c0)||(cp==1&&!c1))return false;
        if(!PrepareLevel(n)||ec!=enemyCount)return false;
        checkpoint=cp;*checkpointUsed=c0!=0;*(checkpointUsed+1)=c1!=0;
        for(int i=0;i<ec;++i){int hp;float x;EnemyState& e=*(enemies+i);if(!(in>>hp>>x)||hp<0||hp>e.maxHealth||!std::isfinite(x)||x<0||x>WorldMap::Width(n)-40)return false;e.enemy->SetHealth(hp);e.x=x;}
        int lc;if(!(in>>lc)||lc<0||lc>32)return false;
        delete[] loot;loot=nullptr;lootCount=0;
        for(int i=0;i<lc;++i){float x;int k,r,t;if(!(in>>x>>k>>r>>t)||!std::isfinite(x)||x<0||x>WorldMap::Width(n)||k<0||k>3||t<0||t>1||(k==0&&(r<0||r>3))||(k==3&&(r<0||r>=2))||((k==1||k==2)&&r!=-1))return false;AddLoot(x,k,r);(loot+i)->taken=t!=0;}
        EnsureSecrets(n);
        ParkRegion();
    }
    in.width(sizeof(magic));if(!(in>>magic)||!TextEquals(magic,"REGIONS_END"))return false;
    RestoreRegion(activeLevel);return true;
}
