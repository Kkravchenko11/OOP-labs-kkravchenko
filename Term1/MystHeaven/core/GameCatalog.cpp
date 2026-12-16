#include "GameCatalog.h"
#include "Level.h"
#include "Enemy.h"
#include <cstddef>

using namespace std;

GameCatalog::GameCatalog() : items(nullptr), count(0), capacity(0)
{
}

GameCatalog::~GameCatalog()
{
    Clear();
}

void GameCatalog::Add(ComputerGame *item)
{
    if (item == nullptr)
    {
        return;
    }
    if (count == capacity)
    {
        int newCapacity = capacity == 0 ? 8 : capacity * 2;
        ComputerGame **bigger = new ComputerGame *[newCapacity];
        for (int i = 0; i < count; ++i)
        {
            *(bigger + i) = *(items + i);
        }
        delete[] items;
        items = bigger;
        capacity = newCapacity;
    }
    *(items + count) = item;
    ++count;
}

bool GameCatalog::Replace(int index, ComputerGame *item)
{
    if (item == nullptr || index < 0 || index >= count)
    {
        return false;
    }
    delete *(items + index);
    *(items + index) = item;
    return true;
}

bool GameCatalog::Remove(int index)
{
    if (index < 0 || index >= count)
    {
        return false;
    }
    delete *(items + index);
    for (int i = index; i < count - 1; ++i)
    {
        *(items + i) = *(items + i + 1);
    }
    --count;
    return true;
}

void GameCatalog::Clear()
{
    for (int i = 0; i < count; ++i)
    {
        delete *(items + i);
    }
    delete[] items;
    items = nullptr;
    count = 0;
    capacity = 0;
}

int GameCatalog::GetCount() const
{
    return count;
}

const ComputerGame *GameCatalog::Get(int index) const
{
    if (index < 0 || index >= count)
    {
        return nullptr;
    }
    return *(items + index);
}

ComputerGame *GameCatalog::Get(int index)
{
    if (index < 0 || index >= count)
    {
        return nullptr;
    }
    return *(items + index);
}

void GameCatalog::DescribeAll(char *buffer, int size) const
{
    *buffer = '\0';
    char line[DESCRIBE_SIZE];
    for (int i = 0; i < count; ++i)
    {
        (*(items + i))->Describe(line, DESCRIBE_SIZE);
        TextUtils::AppendNumber(buffer, i + 1, size);
        TextUtils::AppendText(buffer, ". ", size);
        TextUtils::AppendText(buffer, line, size);
        TextUtils::AppendText(buffer, "\n", size);
    }
}

int GameCatalog::FindByName(const char *text, int *foundIndexes, int maxFound) const
{
    int found = 0;
    for (int i = 0; i < count && found < maxFound; ++i)
    {
        if (TextUtils::TextContains((*(items + i))->GetName(), text))
        {
            *(foundIndexes + found) = i;
            ++found;
        }
    }
    return found;
}

int GameCatalog::FindByEntityType(EntityType type, int *foundIndexes, int maxFound) const
{
    int found = 0;
    for (int i = 0; i < count && found < maxFound; ++i)
    {
        if ((*(items + i))->GetEntityType() == type)
        {
            *(foundIndexes + found) = i;
            ++found;
        }
    }
    return found;
}

int GameCatalog::FindLevelsByDifficulty(int difficulty, int *foundIndexes, int maxFound) const
{
    int found = 0;
    for (int i = 0; i < count && found < maxFound; ++i)
    {
        const Level *level = dynamic_cast<const Level *>(*(items + i));
        if (level != nullptr && level->HasDifficulty(difficulty))
        {
            *(foundIndexes + found) = i;
            ++found;
        }
    }
    return found;
}

int GameCatalog::FindEnemiesByLevel(int levelNumber, int *foundIndexes, int maxFound) const
{
    int found = 0;
    for (int i = 0; i < count && found < maxFound; ++i)
    {
        const Enemy *enemy = dynamic_cast<const Enemy *>(*(items + i));
        if (enemy != nullptr && enemy->GetLevelNumber() == levelNumber)
        {
            *(foundIndexes + found) = i;
            ++found;
        }
    }
    return found;
}
