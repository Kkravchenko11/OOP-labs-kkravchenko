#pragma once
#using <System.Drawing.dll>
#include "GameSettings.h"
namespace MystHeaven {
ref class GameMenu abstract sealed {
public:
    static int Count(int page);
    static int Hit(int page,float x,float y);
    static void Draw(System::Drawing::Graphics^ g,int page,int selected,bool hasSession,const GameSettings* settings);
}; }
