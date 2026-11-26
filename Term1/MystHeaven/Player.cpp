#include "Player.h"

namespace
{
    const int MAX_MADNESS = 100;
    const int MAX_GEAR_IN_FILE = 16;
}

Player::Player(const char* title, const char* developer, int releaseYear, const char* name,
    int maxHealth, int maxStamina)
    : ComputerGame(ENTITY_PLAYER, title, developer, releaseYear),
    health(maxHealth), maxHealth(maxHealth), stamina(maxStamina), maxStamina(maxStamina),
    madness(0), gear(nullptr), gearCount(0), gearCapacity(0)
{
    CopyText(this->name, name, NAME_SIZE);
}

Player::Player(const Player& other)
    : ComputerGame(other), gear(nullptr), gearCount(0), gearCapacity(0)
{
    CopyFrom(other);
}

Player& Player::operator=(const Player& other)
{
    if (this != &other)
    {
        ComputerGame::operator=(other);
        ClearEquipment();
        CopyFrom(other);
    }
    return *this;
}

Player::~Player()
{
    delete[] gear;
}

void Player::CopyFrom(const Player& other)
{
    CopyText(name, other.name, NAME_SIZE);
    health = other.health;
    maxHealth = other.maxHealth;
    stamina = other.stamina;
    maxStamina = other.maxStamina;
    madness = other.madness;
    for (int i = 0; i < other.gearCount; ++i)
    {
        AddEquipment(*(other.gear + i));
    }
}

void Player::SetName(const char* newName) { CopyText(name, newName, NAME_SIZE); }
const char* Player::GetName() const { return name; }

int Player::GetHealth() const { return health; }
int Player::GetMaxHealth() const { return maxHealth; }
int Player::GetStamina() const { return stamina; }
int Player::GetMaxStamina() const { return maxStamina; }
int Player::GetMadness() const { return madness; }

void Player::SetHealth(int newHealth) { health = ClampValue(newHealth, 0, maxHealth); }

void Player::SetMaxHealth(int newMax)
{
    maxHealth = newMax < 1 ? 1 : newMax;
    health = ClampValue(health, 0, maxHealth);
}

void Player::SetStamina(int newStamina) { stamina = ClampValue(newStamina, 0, maxStamina); }

void Player::SetMaxStamina(int newMax)
{
    maxStamina = newMax < 1 ? 1 : newMax;
    stamina = ClampValue(stamina, 0, maxStamina);
}

void Player::SetMadness(int newMadness) { madness = ClampValue(newMadness, 0, MAX_MADNESS); }

int Player::GetEquipmentCount() const { return gearCount; }

const Equipment& Player::GetEquipment(int index) const
{
    static const Equipment emptyItem;
    if (index < 0 || index >= gearCount)
    {
        return emptyItem;
    }
    return *(gear + index);
}

void Player::AddEquipment(const Equipment& item)
{
    if (gearCount == gearCapacity)
    {
        int newCapacity = gearCapacity == 0 ? 4 : gearCapacity * 2;
        Equipment* bigger = new Equipment[newCapacity];
        for (int i = 0; i < gearCount; ++i)
        {
            *(bigger + i) = *(gear + i);
        }
        delete[] gear;
        gear = bigger;
        gearCapacity = newCapacity;
    }
    *(gear + gearCount) = item;
    ++gearCount;
}

void Player::ClearEquipment()
{
    delete[] gear;
    gear = nullptr;
    gearCount = 0;
    gearCapacity = 0;
}

int Player::GetWeaponPower() const
{
    for (int i = 0; i < gearCount; ++i)
    {
        if ((gear + i)->GetKind() == EQUIP_WEAPON)
        {
            return (gear + i)->GetPower();
        }
    }
    return 0;
}

void Player::LoadGearFromString(const char* text)
{
    ClearEquipment();
    if (*text == '\0')
    {
        return;
    }
    char items[MAX_GEAR_IN_FILE * PART_SIZE];
    int count = SplitText(text, ';', items, MAX_GEAR_IN_FILE);
    for (int i = 0; i < count; ++i)
    {
        if (*TextPart(items, i) != '\0')
        {
            AddEquipment(Equipment::FromFileString(TextPart(items, i)));
        }
    }
}

void Player::LoadData(int newHealth, int newStamina, int newMadness, const Equipment* items, int count)
{
    SetHealth(newHealth);
    SetStamina(newStamina);
    SetMadness(newMadness);
    ClearEquipment();
    for (int i = 0; i < count; ++i)
    {
        AddEquipment(*(items + i));
    }
}

void Player::TakeDamage(int amount)
{
    if (amount > 0)
    {
        SetHealth(health - amount);
    }
}

void Player::Heal(int amount)
{
    if (amount > 0)
    {
        SetHealth(health + amount);
    }
}

void Player::AddMadness(int amount)
{
    SetMadness(madness + amount);
}

bool Player::IsAlive() const
{
    return health > 0;
}

void Player::AppendStats(char* buffer, int size) const
{
    AppendText(buffer, "«", size);
    AppendText(buffer, name, size);
    AppendText(buffer, "» ЗДР ", size);
    AppendNumber(buffer, health, size);
    AppendText(buffer, "/", size);
    AppendNumber(buffer, maxHealth, size);
    AppendText(buffer, ", ВИТР ", size);
    AppendNumber(buffer, stamina, size);
    AppendText(buffer, "/", size);
    AppendNumber(buffer, maxStamina, size);
    AppendText(buffer, ", БЕЗУМ ", size);
    AppendNumber(buffer, madness, size);
    AppendText(buffer, "/", size);
    AppendNumber(buffer, MAX_MADNESS, size);
    char itemText[LINE_SIZE];
    for (int i = 0; i < gearCount; ++i)
    {
        (gear + i)->Describe(itemText, LINE_SIZE);
        AppendText(buffer, "\n      - ", size);
        AppendText(buffer, itemText, size);
    }
}

void Player::Describe(char* buffer, int size) const
{
    ComputerGame::Describe(buffer, size);
    AppendText(buffer, " ", size);
    AppendStats(buffer, size);
}

void Player::AppendStatsToFile(char* buffer, int size) const
{
    AppendText(buffer, name, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, maxHealth, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, maxStamina, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, madness, size);
}

void Player::AppendGearToFile(char* buffer, int size) const
{
    char itemText[LINE_SIZE];
    for (int i = 0; i < gearCount; ++i)
    {
        if (i > 0)
        {
            AppendText(buffer, ";", size);
        }
        (gear + i)->ToFileString(itemText, LINE_SIZE);
        AppendText(buffer, itemText, size);
    }
}

void Player::EquipWeapon(const Equipment& item)
{
    if (item.GetKind() != EQUIP_WEAPON) return;
    for (int i=0; i<gearCount; ++i)
    {
        if ((gear+i)->GetKind()==EQUIP_WEAPON) { *(gear+i)=item; return; }
    }
    AddEquipment(item);
}
