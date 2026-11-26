#include "WarriorSprite.h"
#include "SpriteTexture.h"

using namespace System::Drawing;

namespace MystHeaven
{
    void WarriorSprite::PixelRect(Graphics^ graphics, Brush^ brush,
        float originX, float originY, bool facingRight,
        int x, int y, int width, int height)
    {
        const int scale = 2;
        if (!facingRight) x = 32 - x - width;
        graphics->FillRectangle(brush, originX + x * scale,
            originY + y * scale, static_cast<float>(width * scale),
            static_cast<float>(height * scale));
    }

    void WarriorSprite::Draw(Graphics^ graphics, float centerX, float feetY,
        int frame, int state, bool facingRight)
    {
        // Keep the existing 40 x 60 collision box; only visual size changes.
        float height = 78.0f;
        if (state == ANIM_RUN) height += frame % 2 ? 2.0f : 0.0f;
        if (state == ANIM_IDLE) height += frame % 2 ? 1.0f : 0.0f;
        if (SpriteTexture::Draw(graphics, 0, centerX, feetY, height, facingRight)) return;
        const float originX = static_cast<float>(static_cast<int>(centerX + 0.5f)) - 32.0f;
        const float originY = static_cast<float>(static_cast<int>(feetY + 0.5f)) - 64.0f;
        int bob = state == ANIM_IDLE ? frame : (state == ANIM_RUN ? frame % 2 : 0);
        int front = 0;
        int back = 0;
        int frontLift = 0;
        int backLift = 0;
        if (state == ANIM_RUN)
        {
            const int stride[4] = {-4, 0, 4, 0};
            front = *(stride + frame);
            back = -front;
            frontLift = frame == 1 ? 3 : 0;
            backLift = frame == 3 ? 3 : 0;
        }
        else if (state == ANIM_JUMP)
        {
            front = 3; back = -3; frontLift = 3; backLift = 5;
        }
        // Palette uses shared framework brushes; no per-frame allocations.
        Brush^ outline = Brushes::MidnightBlue;
        Brush^ dark = Brushes::DarkSlateGray;
        Brush^ steel = Brushes::SlateGray;
        Brush^ light = Brushes::LightSteelBlue;
        Brush^ cape = Brushes::Maroon;
        Brush^ trim = Brushes::DarkGoldenrod;
        // Cape, back leg, front leg, torso, helmet, arm, sword.
        PixelRect(graphics, outline, originX, originY, facingRight, 7, 10+bob, 7, 17);
        PixelRect(graphics, cape, originX, originY, facingRight, 5-(state==ANIM_RUN?1:0), 15+bob, 7, 12);
        PixelRect(graphics, dark, originX, originY, facingRight, 12, 21, 4, 5);
        PixelRect(graphics, outline, originX, originY, facingRight, 12+back, 25-backLift, 4, 6);
        PixelRect(graphics, steel, originX, originY, facingRight, 13+back, 25-backLift, 2, 4);
        PixelRect(graphics, dark, originX, originY, facingRight, 11+back, 30-backLift, 6, 2);
        PixelRect(graphics, outline, originX, originY, facingRight, 17, 21, 4, 5);
        PixelRect(graphics, steel, originX, originY, facingRight, 17+front, 25-frontLift, 4, 6);
        PixelRect(graphics, light, originX, originY, facingRight, 18+front, 25-frontLift, 2, 4);
        PixelRect(graphics, dark, originX, originY, facingRight, 17+front, 30-frontLift, 6, 2);
        PixelRect(graphics, outline, originX, originY, facingRight, 10, 10+bob, 12, 12);
        PixelRect(graphics, steel, originX, originY, facingRight, 12, 11+bob, 8, 10);
        PixelRect(graphics, light, originX, originY, facingRight, 13, 12+bob, 5, 2);
        PixelRect(graphics, dark, originX, originY, facingRight, 11, 18+bob, 10, 3);
        PixelRect(graphics, trim, originX, originY, facingRight, 16, 19+bob, 3, 2);
        PixelRect(graphics, outline, originX, originY, facingRight, 12, 2+bob, 10, 9);
        PixelRect(graphics, steel, originX, originY, facingRight, 13, 3+bob, 8, 7);
        PixelRect(graphics, light, originX, originY, facingRight, 14, 3+bob, 5, 2);
        PixelRect(graphics, Brushes::Black, originX, originY, facingRight, 16, 6+bob, 6, 2);
        PixelRect(graphics, Brushes::Firebrick, originX, originY, facingRight, 19, 6+bob, 2, 1);
        PixelRect(graphics, steel, originX, originY, facingRight, 20, 12+bob, 5, 4);
        PixelRect(graphics, dark, originX, originY, facingRight, 22, 16+bob, 4, 5);
        PixelRect(graphics, trim, originX, originY, facingRight, 23, 19+bob, 5, 2);
        PixelRect(graphics, dark, originX, originY, facingRight, 25, 16+bob, 2, 5);
        PixelRect(graphics, trim, originX, originY, facingRight, 23, 15+bob, 7, 2);
        PixelRect(graphics, steel, originX, originY, facingRight, 26, 4+bob, 3, 11);
        PixelRect(graphics, light, originX, originY, facingRight, 27, 3+bob, 1, 12);
    }
}
