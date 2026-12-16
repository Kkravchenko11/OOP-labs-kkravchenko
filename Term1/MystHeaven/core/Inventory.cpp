#include "Inventory.h"
#include <fstream>

using namespace std;

Inventory::Inventory()
    : entries(nullptr), count(0), difficulty(1), weapon(0), armor(-1), amulet(-1), buffTime(0),
      baseMaxHealth(100)
{
}
void Inventory::SetDifficulty(int value)
{
    difficulty = value >= 0 && value <= 2 ? value : 1;
}
Inventory::~Inventory()
{
    delete[] entries;
}

bool Inventory::Add(const Entry &entry)
{
    if (FindId(entry.id) >= 0)
        return false;
    Entry *next = new Entry[count + 1];
    for (int i = 0; i < count; ++i)
        *(next + i) = *(entries + i);
    *(next + count) = entry;
    delete[] entries;
    entries = next;
    ++count;
    return true;
}
int Inventory::FindId(int id) const
{
    for (int i = 0; i < count; ++i)
        if ((entries + i)->id == id)
            return i;
    return -1;
}
bool Inventory::Load(const char *path, const Warrior &player)
{
    delete[] entries;
    entries = nullptr;
    count = 0;
    weapon = 0;
    armor = amulet = -1;
    buffTime = 0;
    baseMaxHealth = player.GetMaxHealth();
    Entry initial = {
        Equipment(EQUIP_WEAPON, "Old sword", player.GetWeaponPower()), 0, 0, 0, 0, 1, true};
    Add(initial);
    for (int i = 0; i < player.GetEquipmentCount(); ++i)
    {
        const Equipment &item = player.GetEquipment(i);
        if (item.GetKind() == EQUIP_ELIXIR)
        {
            Entry potion = {Equipment(EQUIP_ELIXIR, "Ash blood elixir", item.GetPower()),
                            -2 - i,
                            0,
                            0,
                            0,
                            1,
                            true};
            Add(potion);
        }
    }

    int wanted = 3 - difficulty;
    int potions = 0;
    for (int i = 0; i < count; ++i)
        if ((entries + i)->item.GetKind() == EQUIP_ELIXIR)
            ++potions;
    for (int i = potions; i < wanted; ++i)
    {
        Entry extra = {Equipment(EQUIP_ELIXIR, "Ash blood elixir", 35), -100 - i, 0, 0, 0, 1, true};
        Add(extra);
    }
    std::ifstream input(path);
    if (!input)
        return false;
    char line[LINE_SIZE];
    int loaded = 0;
    while (input.getline(line, LINE_SIZE))
    {
        if (*line == '#' || *line == '\0')
            continue;
        char parts[7 * PART_SIZE];
        if (TextUtils::SplitText(line, '|', parts, 7) != 7)
            continue;
        int id = TextUtils::TextToNumber(TextUtils::TextPart(parts, 0));
        int level = TextUtils::TextToNumber(TextUtils::TextPart(parts, 1));
        int enemyIndex = TextUtils::TextToNumber(TextUtils::TextPart(parts, 2));
        int kind = TextUtils::TextToNumber(TextUtils::TextPart(parts, 3));
        int power = TextUtils::TextToNumber(TextUtils::TextPart(parts, 5));
        int extra = TextUtils::TextToNumber(TextUtils::TextPart(parts, 6));
        if (id < 1 || id > 14 || level < 1 || level > 4 || enemyIndex < 0 || enemyIndex > 9 ||
            kind < 0 || kind > 3 || power < 0 || power > 100 || extra < 0 || extra > 100)
            continue;
        Entry entry = {Equipment(static_cast<EquipmentKind>(kind), TextUtils::TextPart(parts, 4), power),
                       id,
                       level,
                       enemyIndex,
                       extra,
                       0,
                       false};
        if (Add(entry))
            ++loaded;
    }
    return loaded == 14;
}
void Inventory::Grant(int level, int enemyIndex)
{
    for (int i = 0; i < count; ++i)
    {
        Entry *entry = entries + i;
        if (!entry->granted && entry->level == level && entry->enemyIndex == enemyIndex)
        {
            entry->granted = true;
            entry->quantity = 1;
        }
    }
}
int Inventory::GetCount() const
{
    int visible = 0;
    for (int i = 0; i < count; ++i)
        if ((entries + i)->quantity > 0)
            ++visible;
    return visible;
}
int Inventory::VisibleIndex(int index) const
{
    if (index < 0)
        return -1;
    for (int i = 0; i < count; ++i)
        if ((entries + i)->quantity > 0 && index-- == 0)
            return i;
    return -1;
}
bool Inventory::Describe(int index, char *text, int size) const
{
    if (size <= 0)
        return false;
    *text = '\0';
    int actual = VisibleIndex(index);
    if (actual < 0)
        return false;
    const Entry &e = *(entries + actual);
    TextUtils::CopyText(text, e.item.GetName(), size);
    TextUtils::AppendText(text, "  |  ", size);
    if (e.item.GetKind() == EQUIP_WEAPON)
        TextUtils::AppendText(text, "DMG ", size);
    else if (e.item.GetKind() == EQUIP_ELIXIR)
        TextUtils::AppendText(text, "Heal ", size);
    else if (e.id == 8 || e.id == 14)
        TextUtils::AppendText(text, "Max HP +", size);
    else if (e.item.GetKind() == EQUIP_ARMOR)
        TextUtils::AppendText(text, "Physical resist ", size);
    else
        TextUtils::AppendText(text, e.id == 11 ? "Magic/Psychic resist " : "Psychic resist ", size);
    TextUtils::AppendNumber(text,
                 e.item.GetKind() == EQUIP_ELIXIR
                     ? e.item.GetPower() * (difficulty == 0 ? 125 : (difficulty == 2 ? 80 : 100)) /
                           100
                     : e.item.GetPower(),
                 size);
    if (e.item.GetKind() == EQUIP_ARMOR || e.item.GetKind() == EQUIP_AMULET)
        TextUtils::AppendText(text, "%", size);
    if (e.id == 5 || e.id == 9 || e.id == 12)
    {
        TextUtils::AppendText(text, " | Poison resist ", size);
        TextUtils::AppendNumber(text, e.extra, size);
        TextUtils::AppendText(text, "%", size);
    }
    if (e.id == 6)
        TextUtils::AppendText(text, " | +5% DMG / 15s", size);
    if (e.id == 7 || e.id == 10 || e.id == 13)
    {
        TextUtils::AppendText(text, " | Finisher +", size);
        TextUtils::AppendNumber(text, e.extra, size);
    }
    if (e.id == 8 || e.id == 14)
    {
        TextUtils::AppendText(text, " | Low HP DMG +", size);
        TextUtils::AppendNumber(text, e.extra, size);
        TextUtils::AppendText(text, "%", size);
    }
    if (actual == weapon || actual == armor || actual == amulet)
        TextUtils::AppendText(text, "  [EQUIPPED]", size);
    return true;
}
bool Inventory::Use(int index, Warrior &player)
{
    int actual = VisibleIndex(index);
    if (actual < 0 || !player.IsAlive())
        return false;
    Entry &e = *(entries + actual);
    switch (e.item.GetKind())
    {
    case EQUIP_WEAPON:
        weapon = actual;
        player.EquipWeapon(e.item);
        break;
    case EQUIP_ARMOR:
        armor = actual;
        break;
    case EQUIP_AMULET:
        amulet = actual;
        player.SetMaxHealth(baseMaxHealth + ((e.id == 8 || e.id == 14)
                                                 ? baseMaxHealth * e.item.GetPower() / 100
                                                 : 0));
        break;
    case EQUIP_ELIXIR:
        if (player.GetHealth() == player.GetMaxHealth() && e.extra == 0)
            return false;
        player.Heal(e.item.GetPower() * (difficulty == 0 ? 125 : (difficulty == 2 ? 80 : 100)) /
                    100);
        if (e.extra > 0)
            buffTime = 15.0f;
        --e.quantity;
        break;
    }
    return true;
}
bool Inventory::Heal(Warrior &player)
{
    if (!player.IsAlive() || player.GetHealth() >= player.GetMaxHealth())
        return false;
    int visible = 0;
    for (int i = 0; i < count; ++i)
    {
        const Entry &e = *(entries + i);
        if (e.quantity <= 0)
            continue;
        if (e.item.GetKind() == EQUIP_ELIXIR)
            return Use(visible, player);
        ++visible;
    }
    return false;
}
void Inventory::Update(float dt)
{
    if (dt > 0 && buffTime > 0)
    {
        buffTime -= dt;
        if (buffTime < 0)
            buffTime = 0;
    }
}
int Inventory::ModifyDamage(int damage, int combo, const Warrior &player) const
{
    if (weapon >= 0 &&
        ((entries + weapon)->id == 7 || (entries + weapon)->id == 10 ||
         (entries + weapon)->id == 13) &&
        combo == 3)
        damage += (entries + weapon)->extra;
    if (buffTime > 0)
        damage = damage * 105 / 100;
    if (amulet >= 0 && ((entries + amulet)->id == 8 || (entries + amulet)->id == 14) &&
        player.GetHealth() * 5 < player.GetMaxHealth())
        damage = damage * (100 + (entries + amulet)->extra) / 100;
    return damage;
}
int Inventory::GetResistance(DamageType type) const
{
    int resist = 0;
    if (type == DAMAGE_PHYSICAL && armor >= 0)
        resist = (entries + armor)->item.GetPower();
    if (amulet >= 0 &&
        ((type == DAMAGE_PSYCHIC && (entries + amulet)->id == 4) ||
         ((type == DAMAGE_MAGIC || type == DAMAGE_PSYCHIC) && (entries + amulet)->id == 11)))
        resist = (entries + amulet)->item.GetPower();
    if (type == DAMAGE_ENERGY && amulet >= 0 && (entries + amulet)->id == 11)
        resist = 5;
    if (type == DAMAGE_MAGIC && armor >= 0 && (entries + armor)->id == 3)
        resist += 3;
    return resist;
}
int Inventory::ReduceDamage(int damage, DamageType type) const
{
    int result = damage * (100 - GetResistance(type)) / 100;
    return result < 1 && damage > 0 ? 1 : result;
}
int Inventory::GetPoisonResistance() const
{
    return armor >= 0 && ((entries + armor)->id == 5 || (entries + armor)->id == 9 ||
                          (entries + armor)->id == 12)
               ? (entries + armor)->extra
               : 0;
}

void Inventory::AddPotion()
{
    int id = -1000;
    while (FindId(id) >= 0)
        --id;
    Entry e = {Equipment(EQUIP_ELIXIR, "Ash blood elixir", 35), id, 0, 0, 0, 1, true};
    Add(e);
}

bool Inventory::WriteState(std::ostream &out) const
{
    out << count << ' ' << (entries + weapon)->id << ' '
        << (armor < 0 ? -999 : (entries + armor)->id) << ' '
        << (amulet < 0 ? -999 : (entries + amulet)->id) << '\n';
    for (int i = 0; i < count; ++i)
    {
        const Entry &e = *(entries + i);
        out << e.id << ' ' << e.quantity << ' ' << e.granted << '\n';
    }
    return !!out;
}
bool Inventory::ReadState(std::istream &in, Warrior &player)
{
    int n, w, a, m;
    if (!(in >> n >> w >> a >> m) || n < count - 6 || n > 128)
        return false;
    int original = count;
    bool seen[128] = {};
    for (int i = 0; i < n; ++i)
    {
        int id, q, g;
        if (!(in >> id >> q >> g) || q < 0 || q > 1 || g < 0 || g > 1 || q > g)
            return false;
        int actual = FindId(id);
        if (actual < 0)
        {
            if (id != -1000 - (count - original) || count >= 128)
                return false;
            AddPotion();
            actual = FindId(id);
        }
        if (actual < 0 || *(seen + actual))
            return false;
        *(seen + actual) = true;
        Entry &e = *(entries + actual);
        e.quantity = q;
        e.granted = g != 0;
        if (e.item.GetKind() != EQUIP_ELIXIR && g != q)
            return false;
    }
    for (int i = 0; i < original; ++i)
        if (!*(seen + i) && ((entries + i)->id < 9 || (entries + i)->id > 14))
            return false;
    weapon = FindId(w);
    armor = a == -999 ? -1 : FindId(a);
    amulet = m == -999 ? -1 : FindId(m);
    if (weapon < 0 || (entries + weapon)->item.GetKind() != EQUIP_WEAPON ||
        !(entries + weapon)->quantity)
        return false;
    if (a != -999 && (armor < 0 || (entries + armor)->item.GetKind() != EQUIP_ARMOR ||
                      !(entries + armor)->quantity))
        return false;
    if (m != -999 && (amulet < 0 || (entries + amulet)->item.GetKind() != EQUIP_AMULET ||
                      !(entries + amulet)->quantity))
        return false;
    player.EquipWeapon((entries + weapon)->item);
    player.SetMaxHealth(
        baseMaxHealth +
        (amulet >= 0 && ((entries + amulet)->id == 8 || (entries + amulet)->id == 14)
             ? baseMaxHealth * (entries + amulet)->item.GetPower() / 100
             : 0));
    buffTime = 0;
    return true;
}

int Inventory::GetWeaponId() const
{
    return weapon >= 0 && weapon < count ? (entries + weapon)->id : 0;
}
int Inventory::GetEquippedPower(EquipmentKind kind) const
{
    const int i = kind == EQUIP_WEAPON   ? weapon
                  : kind == EQUIP_ARMOR  ? armor
                  : kind == EQUIP_AMULET ? amulet
                                         : -1;
    return i >= 0 && i < count ? (entries + i)->item.GetPower() : 0;
}
const char *Inventory::GetEquippedName(EquipmentKind kind) const
{
    const int i = kind == EQUIP_WEAPON   ? weapon
                  : kind == EQUIP_ARMOR  ? armor
                  : kind == EQUIP_AMULET ? amulet
                                         : -1;
    return i >= 0 && i < count ? (entries + i)->item.GetName() : "None";
}
bool Inventory::Compare(int index, int &power, int &current, EquipmentKind &kind) const
{
    const int i = VisibleIndex(index);
    if (i < 0)
        return false;
    kind = (entries + i)->item.GetKind();
    power = (entries + i)->item.GetPower();
    current = GetEquippedPower(kind);
    return kind != EQUIP_ELIXIR;
}

int Inventory::GetEquippedId(EquipmentKind kind) const
{
    const int i = kind == EQUIP_WEAPON   ? weapon
                  : kind == EQUIP_ARMOR  ? armor
                  : kind == EQUIP_AMULET ? amulet
                                         : -1;
    return i >= 0 && i < count ? (entries + i)->id : -999;
}
int Inventory::GetHitRefund(int combo, int skill, bool spinning) const
{
    const int id = GetWeaponId();
    if (id == 0 && skill == 0 && !spinning)
        return 1;
    if (id == 10 && combo == 3 && skill == 0 && !spinning)
        return 3;
    if (id == 13 && (skill == 1 || skill == 2 || skill == 3 || spinning))
        return 2;
    if (id == 7 && skill == 4)
        return 4;
    return 0;
}
int Inventory::GetParryRefund() const
{
    return (GetWeaponId() == 1 ? 3 : 0) + (GetEquippedId(EQUIP_ARMOR) == 9 ? 2 : 0);
}
int Inventory::GetDodgeDiscount() const
{
    return GetEquippedId(EQUIP_ARMOR) == 5 ? 2 : 0;
}
int Inventory::GetParryDiscount() const
{
    return GetEquippedId(EQUIP_ARMOR) == 12 ? 2 : 0;
}
bool Inventory::GetItemInfo(int index, ItemInfo &info) const
{
    const int i = VisibleIndex(index);
    if (i < 0)
        return false;
    const Entry &e = *(entries + i);
    const int id = e.id;
    const char *passive = "";
    int rarity = 0;
    switch (id)
    {
    case 0:
        passive = "Worn edge: +1 stamina on basic hit.";
        break;
    case 1:
        rarity = 1;
        passive = "Survivor: +3 stamina on successful parry.";
        break;
    case 3:
        rarity = 1;
        passive = "Drowned ward: 3% magic resistance.";
        break;
    case 4:
        rarity = 1;
        passive = "Last prayer: psychic resistance.";
        break;
    case 5:
        rarity = 2;
        passive = "Hunter: dodge costs 2 less stamina.";
        break;
    case 6:
        rarity = 2;
        passive = "Crimson: +5% damage for 15 seconds.";
        break;
    case 7:
        rarity = 4;
        passive = "Royal oath: +4 stamina on counter hit.";
        break;
    case 8:
        rarity = 4;
        passive = "Fallen oath: damage bonus below 20% HP.";
        break;
    case 9:
        rarity = 2;
        passive = "Ashguard: +2 stamina on successful parry.";
        break;
    case 10:
        rarity = 2;
        passive = "Ember: +3 stamina on third basic hit.";
        break;
    case 11:
        rarity = 2;
        passive = "Sanctuary: 5% energy resistance.";
        break;
    case 12:
        rarity = 3;
        passive = "Abyssal guard: parry costs 2 less stamina.";
        break;
    case 13:
        rarity = 3;
        passive = "Bloodthorn: +2 stamina on skill hit.";
        break;
    case 14:
        rarity = 3;
        passive = "Thornheart: damage bonus below 20% HP.";
        break;
    default:
        passive = "Restores health when used.";
        break;
    }
    info = {id,
            e.item.GetKind() == EQUIP_ELIXIR ? e.item.GetPower() *
                                                   (difficulty == 0   ? 125
                                                    : difficulty == 2 ? 80
                                                                      : 100) /
                                                   100
                                             : e.item.GetPower(),
            e.extra,
            rarity,
            e.item.GetKind(),
            e.item.GetName(),
            passive,
            i == weapon || i == armor || i == amulet};
    return true;
}
