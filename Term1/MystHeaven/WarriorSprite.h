#pragma once
#using <System.Drawing.dll>
#include "PlayerAnimation.h"

namespace MystHeaven
{
    ref class WarriorSprite abstract sealed
    {
    public:
        static void Draw(System::Drawing::Graphics^ graphics, float centerX,
            float feetY, int frame, int state, bool facingRight);
    private:
        static void PixelRect(System::Drawing::Graphics^ graphics,
            System::Drawing::Brush^ brush, float originX, float originY,
            bool facingRight, int x, int y, int width, int height);
    };
}
