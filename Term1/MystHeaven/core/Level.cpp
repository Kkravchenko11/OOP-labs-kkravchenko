#include "Level.h"
#include <cstddef>

using namespace std;

namespace
{
const int MIN_DIFFICULTY = 1;
const int MAX_DIFFICULTY = 5;
} // namespace

Level::Level(const char *title, const char *developer, int releaseYear, int number,
             const char *levelName, int difficulty, int timeLimitSeconds)
    : ComputerGame(ENTITY_LEVEL, title, developer, releaseYear), number(number),
      difficulty(TextUtils::ClampValue(difficulty, MIN_DIFFICULTY, MAX_DIFFICULTY)),
      timeLimitSeconds(timeLimitSeconds < 0 ? 0 : timeLimitSeconds)
{
    TextUtils::CopyText(this->levelName, levelName, NAME_SIZE);
}

void Level::SetLevelName(const char *newName)
{
    TextUtils::CopyText(levelName, newName, NAME_SIZE);
}
const char *Level::GetName() const
{
    return levelName;
}

int Level::GetNumber() const
{
    return number;
}
int Level::GetDifficulty() const
{
    return difficulty;
}
int Level::GetTimeLimitSeconds() const
{
    return timeLimitSeconds;
}

void Level::SetNumber(int newNumber)
{
    number = newNumber;
}

void Level::SetDifficulty(int newDifficulty)
{
    difficulty = TextUtils::ClampValue(newDifficulty, MIN_DIFFICULTY, MAX_DIFFICULTY);
}

void Level::SetTimeLimitSeconds(int newLimit)
{
    timeLimitSeconds = newLimit < 0 ? 0 : newLimit;
}

bool Level::HasDifficulty(int wanted) const
{
    return difficulty == wanted;
}

const char *Level::KindTag() const
{
    return "Level";
}

void Level::Describe(char *buffer, int size) const
{
    ComputerGame::Describe(buffer, size);
    TextUtils::AppendText(buffer, " Рівень ", size);
    TextUtils::AppendNumber(buffer, number, size);
    TextUtils::AppendText(buffer, " «", size);
    TextUtils::AppendText(buffer, levelName, size);
    TextUtils::AppendText(buffer, "», складність ", size);
    TextUtils::AppendNumber(buffer, difficulty, size);
    TextUtils::AppendText(buffer, "/", size);
    TextUtils::AppendNumber(buffer, MAX_DIFFICULTY, size);
    TextUtils::AppendText(buffer, ", ліміт часу ", size);
    TextUtils::AppendNumber(buffer, timeLimitSeconds, size);
    TextUtils::AppendText(buffer, " с", size);
}

void Level::ToFileString(char *buffer, int size) const
{
    ComputerGame::ToFileString(buffer, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendNumber(buffer, number, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendText(buffer, levelName, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendNumber(buffer, difficulty, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendNumber(buffer, timeLimitSeconds, size);
}
