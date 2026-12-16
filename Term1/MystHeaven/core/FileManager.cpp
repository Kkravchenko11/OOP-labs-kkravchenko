#include "FileManager.h"
#include <fstream>
#include "Warrior.h"
#include "Enemy.h"
#include "Level.h"

using namespace std;

namespace
{
const int MAX_PARTS = 16;
}

bool FileManager::Save(const GameCatalog &catalog, const char *path)
{
    std::ofstream output(path);
    if (!output)
    {
        return false;
    }
    char line[LINE_SIZE];
    for (int i = 0; i < catalog.GetCount(); ++i)
    {
        catalog.Get(i)->ToFileString(line, LINE_SIZE);
        output << line << '\n';
    }
    return output.good();
}

int FileManager::Load(GameCatalog &catalog, const char *path)
{
    std::ifstream input(path);
    if (!input)
    {
        return -1;
    }
    int loaded = 0;
    char line[LINE_SIZE];
    while (input.getline(line, LINE_SIZE))
    {
        int length = TextUtils::TextLength(line);
        if (length > 0 && *(line + length - 1) == '\r')
        {
            *(line + length - 1) = '\0';
        }
        if (*line != '\0' && *line != '#')
        {
            ComputerGame *item = ParseLine(line);
            if (item != nullptr)
            {
                catalog.Add(item);
                ++loaded;
            }
        }
    }
    return loaded;
}

ComputerGame *FileManager::ParseLine(const char *line)
{
    char parts[MAX_PARTS * PART_SIZE];
    int count = TextUtils::SplitText(line, '|', parts, MAX_PARTS);
    if (count < 4)
    {
        return nullptr;
    }
    const char *kind = TextUtils::TextPart(parts, 0);
    const char *title = TextUtils::TextPart(parts, 1);
    const char *developer = TextUtils::TextPart(parts, 2);
    int year = TextUtils::TextToNumber(TextUtils::TextPart(parts, 3));

    if (TextUtils::TextEquals(kind, "Warrior") && (count == 10 || count == 12))
    {
        Warrior *warrior =
            new Warrior(title, developer, year, TextUtils::TextPart(parts, 4),
                        TextUtils::TextToNumber(TextUtils::TextPart(parts, 5)), TextUtils::TextToNumber(TextUtils::TextPart(parts, 6)));
        warrior->SetMadness(TextUtils::TextToNumber(TextUtils::TextPart(parts, 7)));
        warrior->SetExceed(TextUtils::TextToNumber(TextUtils::TextPart(parts, 8)));
        warrior->LoadGearFromString(TextUtils::TextPart(parts, 9));
        if (count == 12)
        {
            warrior->SetHealth(TextUtils::TextToNumber(TextUtils::TextPart(parts, 10)));
            warrior->SetStamina(TextUtils::TextToNumber(TextUtils::TextPart(parts, 11)));
        }
        return warrior;
    }
    if (TextUtils::TextEquals(kind, "Enemy") && (count == 11 || count == 12))
    {
        return new Enemy(
            title, developer, year, TextUtils::TextPart(parts, 4),
            static_cast<EnemyType>(TextUtils::ClampValue(TextUtils::TextToNumber(TextUtils::TextPart(parts, 5)), 0, 3)),
            static_cast<IntelligenceLevel>(TextUtils::ClampValue(TextUtils::TextToNumber(TextUtils::TextPart(parts, 6)), 0, 2)),
            static_cast<DamageType>(TextUtils::ClampValue(TextUtils::TextToNumber(TextUtils::TextPart(parts, 7)), 0, 3)),
            TextUtils::TextToNumber(TextUtils::TextPart(parts, 8)), TextUtils::TextToNumber(TextUtils::TextPart(parts, 9)), TextUtils::TextPart(parts, 10),
            count == 12 ? TextUtils::TextToNumber(TextUtils::TextPart(parts, 11)) : 1);
    }
    if (TextUtils::TextEquals(kind, "Level") && count == 8)
    {
        return new Level(title, developer, year, TextUtils::TextToNumber(TextUtils::TextPart(parts, 4)),
                         TextUtils::TextPart(parts, 5), TextUtils::TextToNumber(TextUtils::TextPart(parts, 6)),
                         TextUtils::TextToNumber(TextUtils::TextPart(parts, 7)));
    }
    return nullptr;
}
