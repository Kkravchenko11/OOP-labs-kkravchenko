#include "Enemy.h"

Enemy::Enemy(const char* title, const char* developer, int releaseYear, const char* enemyName,
    EnemyType enemyType, IntelligenceLevel intelligence, DamageType damageType, int health,
    int damage, const char* dialogue, int levelNumber)
    : ComputerGame(ENTITY_ENEMY, title, developer, releaseYear), enemyType(enemyType),
    intelligence(intelligence), damageType(damageType), levelNumber(levelNumber < 1 ? 1 : levelNumber), health(health < 0 ? 0 : health),
    damage(damage < 0 ? 0 : damage)
{
    CopyText(this->enemyName, enemyName, NAME_SIZE);
    CopyText(this->dialogue, dialogue, TEXT_SIZE);
}

void Enemy::SetEnemyName(const char* newName) { CopyText(enemyName, newName, NAME_SIZE); }
const char* Enemy::GetName() const { return enemyName; }

EnemyType Enemy::GetEnemyType() const { return enemyType; }
IntelligenceLevel Enemy::GetIntelligence() const { return intelligence; }
DamageType Enemy::GetDamageType() const { return damageType; }
int Enemy::GetHealth() const { return health; }
int Enemy::GetDamage() const { return damage; }
const char* Enemy::GetDialogue() const { return dialogue; }

int Enemy::GetLevelNumber() const { return levelNumber; }
void Enemy::SetLevelNumber(int newNumber) { levelNumber = newNumber < 1 ? 1 : newNumber; }

void Enemy::SetEnemyType(EnemyType newType) { enemyType = newType; }
void Enemy::SetIntelligence(IntelligenceLevel newLevel) { intelligence = newLevel; }
void Enemy::SetDamageType(DamageType newType) { damageType = newType; }
void Enemy::SetHealth(int newHealth) { health = newHealth < 0 ? 0 : newHealth; }
void Enemy::SetDamage(int newDamage) { damage = newDamage < 0 ? 0 : newDamage; }
void Enemy::SetDialogue(const char* newDialogue) { CopyText(dialogue, newDialogue, TEXT_SIZE); }

void Enemy::LoadData(EnemyType newType, IntelligenceLevel newLevel, DamageType newDamageType,
    int newHealth, int newDamage)
{
    SetEnemyType(newType);
    SetIntelligence(newLevel);
    SetDamageType(newDamageType);
    SetHealth(newHealth);
    SetDamage(newDamage);
}

void Enemy::TakeDamage(int amount)
{
    if (amount > 0)
    {
        SetHealth(health - amount);
    }
}

bool Enemy::IsAlive() const
{
    return health > 0;
}

const char* Enemy::KindTag() const
{
    return "Enemy";
}

void Enemy::Describe(char* buffer, int size) const
{
    ComputerGame::Describe(buffer, size);
    AppendText(buffer, " «", size);
    AppendText(buffer, enemyName, size);
    AppendText(buffer, "» ", size);
    AppendText(buffer, EnemyTypeName(enemyType), size);
    AppendText(buffer, ", інтелект: ", size);
    AppendText(buffer, IntelligenceName(intelligence), size);
    AppendText(buffer, ", шкода: ", size);
    AppendText(buffer, DamageTypeName(damageType), size);
    AppendText(buffer, " ", size);
    AppendNumber(buffer, damage, size);
    AppendText(buffer, ", ЗДР ", size);
    AppendNumber(buffer, health, size);
    AppendText(buffer, ", рівень ", size);
    AppendNumber(buffer, levelNumber, size);
}

void Enemy::ToFileString(char* buffer, int size) const
{
    ComputerGame::ToFileString(buffer, size);
    AppendText(buffer, "|", size);
    AppendText(buffer, enemyName, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, static_cast<int>(enemyType), size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, static_cast<int>(intelligence), size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, static_cast<int>(damageType), size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, health, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, damage, size);
    AppendText(buffer, "|", size);
    AppendText(buffer, dialogue, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, levelNumber, size);
}
