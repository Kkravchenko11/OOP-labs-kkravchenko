#ifndef MYSTHEAVEN_FILEMANAGER_H_INCLUDED
#define MYSTHEAVEN_FILEMANAGER_H_INCLUDED
#include "GameCatalog.h"
#include <cstddef>

using namespace std;

class FileManager
{
  public:
    static bool Save(const GameCatalog &catalog, const char *path);
    static int Load(GameCatalog &catalog, const char *path);

    static ComputerGame *ParseLine(const char *line);
};

#endif
