#pragma once
#include "GameCatalog.h"

class FileManager
{
public:
    static bool Save(const GameCatalog& catalog, const char* path);
    static int Load(GameCatalog& catalog, const char* path);

private:
    static ComputerGame* ParseLine(const char* line);
};
