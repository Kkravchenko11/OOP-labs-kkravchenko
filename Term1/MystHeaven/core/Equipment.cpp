#include "Equipment.h"
#include <cstddef>

using namespace std;

Equipment::Equipment(EquipmentKind kind, const char *name, int power) : kind(kind), power(power)
{
    TextUtils::CopyText(this->name, name, NAME_SIZE);
}

EquipmentKind Equipment::GetKind() const
{
    return kind;
}
const char *Equipment::GetName() const
{
    return name;
}
int Equipment::GetPower() const
{
    return power;
}

void Equipment::SetKind(EquipmentKind newKind)
{
    kind = newKind;
}
void Equipment::SetName(const char *newName)
{
    TextUtils::CopyText(name, newName, NAME_SIZE);
}
void Equipment::SetPower(int newPower)
{
    power = newPower;
}

void Equipment::Describe(char *buffer, int size) const
{
    TextUtils::CopyText(buffer, GameTypes::EquipmentKindName(kind), size);
    TextUtils::AppendText(buffer, " «", size);
    TextUtils::AppendText(buffer, name, size);
    TextUtils::AppendText(buffer, "» (сила ", size);
    TextUtils::AppendNumber(buffer, power, size);
    TextUtils::AppendText(buffer, ")", size);
}

void Equipment::ToFileString(char *buffer, int size) const
{
    *buffer = '\0';
    TextUtils::AppendNumber(buffer, static_cast<int>(kind), size);
    TextUtils::AppendText(buffer, ":", size);
    TextUtils::AppendText(buffer, name, size);
    TextUtils::AppendText(buffer, ":", size);
    TextUtils::AppendNumber(buffer, power, size);
}

Equipment Equipment::FromFileString(const char *text)
{
    char parts[3 * PART_SIZE];
    int count = TextUtils::SplitText(text, ':', parts, 3);
    if (count < 3)
    {
        return Equipment();
    }
    return Equipment(static_cast<EquipmentKind>(TextUtils::ClampValue(TextUtils::TextToNumber(TextUtils::TextPart(parts, 0)), 0, 3)),
                     TextUtils::TextPart(parts, 1), TextUtils::TextToNumber(TextUtils::TextPart(parts, 2)));
}
