#include "ComputerGame.h"
#include <cstddef>

using namespace std;

ComputerGame::ComputerGame(EntityType entityType, const char *title, const char *developer,
                           int releaseYear)
    : entityType(entityType), releaseYear(releaseYear)
{
    TextUtils::CopyText(this->title, title, NAME_SIZE);
    TextUtils::CopyText(this->developer, developer, NAME_SIZE);
}

ComputerGame::~ComputerGame()
{
}

EntityType ComputerGame::GetEntityType() const
{
    return entityType;
}
const char *ComputerGame::GetTitle() const
{
    return title;
}
const char *ComputerGame::GetDeveloper() const
{
    return developer;
}
int ComputerGame::GetReleaseYear() const
{
    return releaseYear;
}

void ComputerGame::SetEntityType(EntityType newType)
{
    entityType = newType;
}
void ComputerGame::SetTitle(const char *newTitle)
{
    TextUtils::CopyText(title, newTitle, NAME_SIZE);
}
void ComputerGame::SetDeveloper(const char *newDeveloper)
{
    TextUtils::CopyText(developer, newDeveloper, NAME_SIZE);
}
void ComputerGame::SetReleaseYear(int newYear)
{
    releaseYear = newYear;
}

const char *ComputerGame::GetName() const
{
    return title;
}

const char *ComputerGame::KindTag() const
{
    return "Game";
}

void ComputerGame::Describe(char *buffer, int size) const
{
    TextUtils::CopyText(buffer, "[", size);
    TextUtils::AppendText(buffer, GameTypes::EntityTypeName(entityType), size);
    TextUtils::AppendText(buffer, "] ", size);
    TextUtils::AppendText(buffer, title, size);
    TextUtils::AppendText(buffer, " (", size);
    TextUtils::AppendText(buffer, developer, size);
    TextUtils::AppendText(buffer, ", ", size);
    TextUtils::AppendNumber(buffer, releaseYear, size);
    TextUtils::AppendText(buffer, ")", size);
}

void ComputerGame::ToFileString(char *buffer, int size) const
{
    TextUtils::CopyText(buffer, KindTag(), size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendText(buffer, title, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendText(buffer, developer, size);
    TextUtils::AppendText(buffer, "|", size);
    TextUtils::AppendNumber(buffer, releaseYear, size);
}
