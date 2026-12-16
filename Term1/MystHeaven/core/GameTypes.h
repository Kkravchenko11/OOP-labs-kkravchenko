#ifndef MYSTHEAVEN_GAMETYPES_H_INCLUDED
#define MYSTHEAVEN_GAMETYPES_H_INCLUDED
#include <cstddef>

using namespace std;

enum EntityType
{
    ENTITY_GAME = 0,
    ENTITY_PLAYER = 1,
    ENTITY_ENEMY = 2,
    ENTITY_LEVEL = 3
};
enum DamageType
{
    DAMAGE_PHYSICAL = 0,
    DAMAGE_MAGIC = 1,
    DAMAGE_ENERGY = 2,
    DAMAGE_PSYCHIC = 3
};
enum EnemyType
{
    ENEMY_MONSTER = 0,
    ENEMY_HERETIC = 1,
    ENEMY_BOSS = 2,
    ENEMY_CONSTRUCT = 3
};
enum IntelligenceLevel
{
    INTEL_LOW = 0,
    INTEL_TACTICAL = 1,
    INTEL_HIGH = 2
};
enum EquipmentKind
{
    EQUIP_WEAPON = 0,
    EQUIP_ARMOR = 1,
    EQUIP_AMULET = 2,
    EQUIP_ELIXIR = 3
};

class GameTypes
{
  public:
    static const char *EntityTypeName(EntityType type);
    static const char *DamageTypeName(DamageType type);
    static const char *EnemyTypeName(EnemyType type);
    static const char *IntelligenceName(IntelligenceLevel level);
    static const char *EquipmentKindName(EquipmentKind kind);
};
#endif
