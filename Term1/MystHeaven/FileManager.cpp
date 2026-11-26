
#include "FileManager.h"
#include <fstream>
#include <iostream>
#include "Warrior.h"
#include "Enemy.h"
#include "Level.h"

namespace
{
    const int MAX_PARTS = 16;
}

bool FileManager::Save(const GameCatalog& catalog, const char* path)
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

int FileManager::Load(GameCatalog& catalog, const char* path)
{
    std::ifstream input(path);

    if (!input)
    {
        std::cout << "Не вдалося відкрити файл: "
            << path << '\n';

        return -1;
    }

    int loaded = 0;
    int lineNumber = 0;
    char line[LINE_SIZE];

    while (input.getline(line, LINE_SIZE))
    {
        ++lineNumber;

        int length = TextLength(line);

        if (length > 0 && *(line + length - 1) == '\r')
        {
            *(line + length - 1) = '\0';
        }

        if (*line != '\0' && *line != '#')
        {
            ComputerGame* item = ParseLine(line);

            if (item != nullptr)
            {
                catalog.Add(item);
                ++loaded;

                std::cout << "[OK] " << lineNumber
                    << ": " << item->GetName() << '\n';
            }
            else
            {
                std::cout << "[ERROR] " << lineNumber
                    << ": " << line << '\n';
            }
        }
    }

    if (input.fail() && !input.eof())
    {
        std::cout << "Помилка читання файлу\n";
    }

    std::cout << "Всього завантажено: "
        << loaded << '\n';

    return loaded;
}

ComputerGame* FileManager::ParseLine(const char* line)
{
    char parts[MAX_PARTS * PART_SIZE];

    int count = SplitText(line, '|', parts, MAX_PARTS);

    if (count < 4)
    {
        return nullptr;
    }

    const char* kind = TextPart(parts, 0);
    const char* title = TextPart(parts, 1);
    const char* developer = TextPart(parts, 2);

    int year = TextToNumber(TextPart(parts, 3));

    if (TextEquals(kind, "Warrior") &&
        (count == 10 || count == 12))
    {
        Warrior* warrior = new Warrior(
            title, developer, year,
            TextPart(parts, 4),
            TextToNumber(TextPart(parts, 5)),
            TextToNumber(TextPart(parts, 6)));

        warrior->SetMadness(
            TextToNumber(TextPart(parts, 7)));

        warrior->SetExceed(
            TextToNumber(TextPart(parts, 8)));

        warrior->LoadGearFromString(TextPart(parts, 9));

        if (count == 12)
        {
            warrior->SetHealth(
                TextToNumber(TextPart(parts, 10)));

            warrior->SetStamina(
                TextToNumber(TextPart(parts, 11)));
        }

        return warrior;
    }

    if (TextEquals(kind, "Enemy") &&
        (count == 11 || count == 12))
    {
        return new Enemy(
            title, developer, year,
            TextPart(parts, 4),
            static_cast<EnemyType>(
                ClampValue(TextToNumber(TextPart(parts, 5)), 0, 3)),
            static_cast<IntelligenceLevel>(
                ClampValue(TextToNumber(TextPart(parts, 6)), 0, 2)),
            static_cast<DamageType>(
                ClampValue(TextToNumber(TextPart(parts, 7)), 0, 3)),
            TextToNumber(TextPart(parts, 8)),
            TextToNumber(TextPart(parts, 9)),
            TextPart(parts, 10),
            count == 12 ? TextToNumber(TextPart(parts, 11)) : 1);
    }

    if (TextEquals(kind, "Level") && count == 8)
    {
        return new Level(
            title, developer, year,
            TextToNumber(TextPart(parts, 4)),
            TextPart(parts, 5),
            TextToNumber(TextPart(parts, 6)),
            TextToNumber(TextPart(parts, 7)));
    }

    return nullptr;
}
