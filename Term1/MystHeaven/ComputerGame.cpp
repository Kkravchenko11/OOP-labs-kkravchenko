#include "ComputerGame.h"

ComputerGame::ComputerGame(EntityType entityType, const char* title, const char* developer,
    int releaseYear)
    : entityType(entityType), releaseYear(releaseYear)
{
    CopyText(this->title, title, NAME_SIZE);
    CopyText(this->developer, developer, NAME_SIZE);
}

ComputerGame::~ComputerGame()
{
}

EntityType ComputerGame::GetEntityType() const { return entityType; }
const char* ComputerGame::GetTitle() const { return title; }
const char* ComputerGame::GetDeveloper() const { return developer; }
int ComputerGame::GetReleaseYear() const { return releaseYear; }

void ComputerGame::SetEntityType(EntityType newType) { entityType = newType; }
void ComputerGame::SetTitle(const char* newTitle) { CopyText(title, newTitle, NAME_SIZE); }
void ComputerGame::SetDeveloper(const char* newDeveloper) { CopyText(developer, newDeveloper, NAME_SIZE); }
void ComputerGame::SetReleaseYear(int newYear) { releaseYear = newYear; }

const char* ComputerGame::GetName() const
{
    return title;
}

const char* ComputerGame::KindTag() const
{
    return "Game";
}

void ComputerGame::Describe(char* buffer, int size) const
{
    CopyText(buffer, "[", size);
    AppendText(buffer, EntityTypeName(entityType), size);
    AppendText(buffer, "] ", size);
    AppendText(buffer, title, size);
    AppendText(buffer, " (", size);
    AppendText(buffer, developer, size);
    AppendText(buffer, ", ", size);
    AppendNumber(buffer, releaseYear, size);
    AppendText(buffer, ")", size);
}

void ComputerGame::ToFileString(char* buffer, int size) const
{
    CopyText(buffer, KindTag(), size);
    AppendText(buffer, "|", size);
    AppendText(buffer, title, size);
    AppendText(buffer, "|", size);
    AppendText(buffer, developer, size);
    AppendText(buffer, "|", size);
    AppendNumber(buffer, releaseYear, size);
}
