#include "Warrior.h"
#include <cstddef>

using namespace std;

namespace
{
const int MAX_EXCEED = 3;
const int STRIKE_STAMINA_COST = 10;
const int REV_STAMINA_COST = 5;
const int BARE_HANDS_POWER = 5;
} // namespace

Warrior::Warrior(const char *title, const char *developer, int releaseYear, const char *name,
                 int maxHealth, int maxStamina)
    : Player(title, developer, releaseYear, name, maxHealth, maxStamina), exceed(0)
{
}

int Warrior::GetExceed() const
{
    return exceed;
}

void Warrior::SetExceed(int newExceed)
{
    exceed = TextUtils::ClampValue(newExceed, 0, MAX_EXCEED);
}

int Warrior::GetMaxExceed()
{
    return MAX_EXCEED;
}

bool Warrior::RevExceed()
{
    if (exceed >= MAX_EXCEED || GetStamina() < REV_STAMINA_COST)
    {
        return false;
    }
    SetStamina(GetStamina() - REV_STAMINA_COST);
    ++exceed;
    return true;
}

int Warrior::Strike()
{
    if (GetStamina() < STRIKE_STAMINA_COST)
    {
        return -1;
    }
    int power = GetWeaponPower();
    if (power <= 0)
    {
        power = BARE_HANDS_POWER;
    }
    int damage = power * (100 + 25 * exceed) / 100;
    SetStamina(GetStamina() - STRIKE_STAMINA_COST);
    exceed = 0;
    return damage;
}

const char *Warrior::KindTag() const
{
    return "Warrior";
}

void Warrior::Describe(char *buffer, int size) const
{
    ComputerGame::Describe(buffer, size);
    TextUtils::AppendText(buffer, " Воїн ", size);
    AppendStats(buffer, size);
    TextUtils::AppendText(buffer, "\n      Заряд клинка: ", size);
    TextUtils::AppendNumber(buffer, exceed, size);
    TextUtils::AppendText(buffer, "/", size);
    TextUtils::AppendNumber(buffer, MAX_EXCEED, size);
}

void Warrior::ToFileString(char *buffer, int size) const
{
    ComputerGame::ToFileString(buffer, size);
    TextUtils::AppendText(buffer, "|", size);
    AppendStatsToFile(buffer, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendNumber(buffer, exceed, size);
    TextUtils::AppendText(buffer, "|", size);
    AppendGearToFile(buffer, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendNumber(buffer, GetHealth(), size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendNumber(buffer, GetStamina(), size);
}
