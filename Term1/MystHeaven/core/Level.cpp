#include "Level.h"

namespace
{
    const int MIN_DIFFICULTY = 1;
    const int MAX_DIFFICULTY = 5;
}

Level::Level(const char* title, const char* developer, int releaseYear, int number,
    const char* levelName, int difficulty, int timeLimitSeconds)
    : ComputerGame(ENTITY_LEVEL, title, developer, releaseYear), number(number),
    difficulty(ClampValue(difficulty, MIN_DIFFICULTY, MAX_DIFFICULTY)),
    timeLimitSeconds(timeLimitSeconds < 0 ? 0 : timeLimitSeconds)
{
    CopyText(this->levelName, levelName, NAME_SIZE);
}

void Level::SetLevelName(const char* newName) { CopyText(levelName, newName, NAME_SIZE); }
const char* Level::GetName() const { return levelName; }

int Level::GetNumber() const { return number; }
int Level::GetDifficulty() const { return difficulty; }
int Level::GetTimeLimitSeconds() const { return timeLimitSeconds; }

void Level::SetNumber(int newNumber) { number = newNumber; }

void Level::SetDifficulty(int newDifficulty)
{
    difficulty = ClampValue(newDifficulty, MIN_DIFFICULTY, MAX_DIFFICULTY);
}

void Level::SetTimeLimitSeconds(int newLimit) { timeLimitSeconds = newLimit < 0 ? 0 : newLimit; }

bool Level::HasDifficulty(int wanted) const
{
    return difficulty == wanted;
}

const char* Level::KindTag() const
{
    return "Level";
}

void Level::Describe(char* buffer, int size) const
{
    ComputerGame::Describe(buffer, size);
    AppendText(buffer, " Рівень ", size);
    AppendNumber(buffer, number, size);
    AppendText(buffer, " «", size);
    AppendText(buffer, levelName, size);
    AppendText(buffer, "», складність ", size);
    AppendNumber(buffer, difficulty, size);
    AppendText(buffer, "/", size);
    AppendNumber(buffer, MAX_DIFFICULTY, size);
    AppendText(buffer, ", ліміт часу ", size);
    AppendNumber(buffer, timeLimitSeconds, size);
    AppendText(buffer, " с", size);
}

void Level::ToFileString(char* buffer, int size) const
{
    ComputerGame::ToFileString(buffer, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, number, size);
    AppendText(buffer, "|", size);
    AppendText(buffer, levelName, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, difficulty, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, timeLimitSeconds, size);
}
