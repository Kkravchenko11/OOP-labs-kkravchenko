#include "Equipment.h"

Equipment::Equipment(EquipmentKind kind, const char* name, int power)
    : kind(kind), power(power)
{
    CopyText(this->name, name, NAME_SIZE);
}

EquipmentKind Equipment::GetKind() const { return kind; }
const char* Equipment::GetName() const { return name; }
int Equipment::GetPower() const { return power; }

void Equipment::SetKind(EquipmentKind newKind) { kind = newKind; }
void Equipment::SetName(const char* newName) { CopyText(name, newName, NAME_SIZE); }
void Equipment::SetPower(int newPower) { power = newPower; }

void Equipment::Describe(char* buffer, int size) const
{
    CopyText(buffer, EquipmentKindName(kind), size);
    AppendText(buffer, " «", size);
    AppendText(buffer, name, size);
    AppendText(buffer, "» (сила ", size);
    AppendNumber(buffer, power, size);
    AppendText(buffer, ")", size);
}

void Equipment::ToFileString(char* buffer, int size) const
{
    *buffer = '\0';
    AppendNumber(buffer, static_cast<int>(kind), size);
    AppendText(buffer, ":", size);
    AppendText(buffer, name, size);
    AppendText(buffer, ":", size);
    AppendNumber(buffer, power, size);
}

Equipment Equipment::FromFileString(const char* text)
{
    char parts[3 * PART_SIZE];
    int count = SplitText(text, ':', parts, 3);
    if (count < 3)
    {
        return Equipment();
    }
    return Equipment(static_cast<EquipmentKind>(ClampValue(TextToNumber(TextPart(parts, 0)), 0, 3)),
        TextPart(parts, 1), TextToNumber(TextPart(parts, 2)));
}
