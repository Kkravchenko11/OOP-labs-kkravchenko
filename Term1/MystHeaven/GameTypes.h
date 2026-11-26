#pragma once

enum EntityType { ENTITY_GAME = 0, ENTITY_PLAYER = 1, ENTITY_ENEMY = 2, ENTITY_LEVEL = 3 };
enum DamageType { DAMAGE_PHYSICAL = 0, DAMAGE_MAGIC = 1, DAMAGE_ENERGY = 2, DAMAGE_PSYCHIC = 3 };
enum EnemyType { ENEMY_MONSTER = 0, ENEMY_HERETIC = 1, ENEMY_BOSS = 2, ENEMY_CONSTRUCT = 3 };
enum IntelligenceLevel { INTEL_LOW = 0, INTEL_TACTICAL = 1, INTEL_HIGH = 2 };
enum EquipmentKind { EQUIP_WEAPON = 0, EQUIP_ARMOR = 1, EQUIP_AMULET = 2, EQUIP_ELIXIR = 3 };

const char* EntityTypeName(EntityType type);
const char* DamageTypeName(DamageType type);
const char* EnemyTypeName(EnemyType type);
const char* IntelligenceName(IntelligenceLevel level);
const char* EquipmentKindName(EquipmentKind kind);
