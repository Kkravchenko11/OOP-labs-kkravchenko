#include "GameTypes.h"
#include <cstddef>

using namespace std;

const char *GameTypes::EntityTypeName(EntityType type)
{
    switch (type)
    {
    case ENTITY_PLAYER:
        return "Гравець";
    case ENTITY_ENEMY:
        return "Ворог";
    case ENTITY_LEVEL:
        return "Рівень";
    default:
        return "Гра";
    }
}

const char *GameTypes::DamageTypeName(DamageType type)
{
    switch (type)
    {
    case DAMAGE_MAGIC:
        return "Магічний";
    case DAMAGE_ENERGY:
        return "Енергетичний";
    case DAMAGE_PSYCHIC:
        return "Психологічний";
    default:
        return "Фізичний";
    }
}

const char *GameTypes::EnemyTypeName(EnemyType type)
{
    switch (type)
    {
    case ENEMY_HERETIC:
        return "Єретик";
    case ENEMY_BOSS:
        return "Бос";
    case ENEMY_CONSTRUCT:
        return "Конструкт";
    default:
        return "Монстр";
    }
}

const char *GameTypes::IntelligenceName(IntelligenceLevel level)
{
    switch (level)
    {
    case INTEL_TACTICAL:
        return "Тактичний";
    case INTEL_HIGH:
        return "Високий";
    default:
        return "Низький";
    }
}

const char *GameTypes::EquipmentKindName(EquipmentKind kind)
{
    switch (kind)
    {
    case EQUIP_ARMOR:
        return "Броня";
    case EQUIP_AMULET:
        return "Амулет";
    case EQUIP_ELIXIR:
        return "Еліксир";
    default:
        return "Зброя";
    }
}
