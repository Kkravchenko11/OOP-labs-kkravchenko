#include "EnemySprite.h"
#include "SpriteTexture.h"
using namespace System::Drawing;
namespace MystHeaven
{
    void EnemySprite::Pixel(Graphics^ g, Brush^ b, float x, float y, bool right,
        int px, int py, int w, int h)
    {
        if (!right) px = 32 - px - w;
        g->FillRectangle(b, x + px * 2.0f, y + py * 2.0f, w * 2.0f, h * 2.0f);
    }
    void EnemySprite::Draw(Graphics^ g, float x, float groundY, int kind,
        bool right, int frame, int health, int maxHealth, int state)
    {
        float ox = x - 12.0f, oy = groundY - 64.0f;
        Brush^ shadow = Brushes::Black;
        Brush^ cloth = kind == 3 ? Brushes::Indigo : (kind == 1 ? Brushes::DarkSlateGray : Brushes::DarkOliveGreen);
        Brush^ highlight = kind == 3 ? Brushes::MediumPurple : (kind == 1 ? Brushes::SlateGray : Brushes::DarkKhaki);
        g->FillEllipse(Brushes::Black, x - 5.0f, groundY - 4.0f, 50.0f, 7.0f);
        float visualHeight = kind == 2 || kind == 10 ? 43.0f : (kind == 12 ? 135.0f : (kind == 9 ? 100.0f : (kind == 3 ? 85.0f : 76.0f)));
        bool drawn = kind >= 0 && kind < 13 && (SpriteTexture::DrawFrame(g,kind+1,x+20.0f,groundY,visualHeight,right,state,frame) || SpriteTexture::Draw(g,kind+1,x+20.0f,groundY,visualHeight,right));
        if (!drawn)
        {
        if (kind == 2)
        {
            int step = frame % 2;
            Pixel(g, shadow, ox, oy, right, 3, 23, 22, 5);
            Pixel(g, Brushes::SaddleBrown, ox, oy, right, 5, 21, 19, 6);
            Pixel(g, Brushes::RosyBrown, ox, oy, right, 8, 21, 11, 2);
            Pixel(g, shadow, ox, oy, right, 22, 19, 8, 7);
            Pixel(g, Brushes::Sienna, ox, oy, right, 22, 20, 7, 5);
            Pixel(g, shadow, ox, oy, right, 23, 16, 3, 5);
            Pixel(g, Brushes::Red, ox, oy, right, 26, 21, 2, 1);
            Pixel(g, shadow, ox, oy, right, 7-step, 27, 3, 5);
            Pixel(g, shadow, ox, oy, right, 20+step, 26, 3, 6);
            Pixel(g, Brushes::Sienna, ox, oy, right, 2, 19, 3, 5);
        }
        else
        {
            int bob = frame % 2;
            Pixel(g, shadow, ox, oy, right, 9, 23, 5, 9);
            Pixel(g, shadow, ox, oy, right, 18, 23, 5, 9);
            Pixel(g, cloth, ox, oy, right, 10, 24, 3, 6);
            Pixel(g, cloth, ox, oy, right, 19, 24, 3, 6);
            Pixel(g, shadow, ox, oy, right, 8, 10+bob, 16, 15);
            Pixel(g, cloth, ox, oy, right, 9, 11+bob, 14, 13);
            Pixel(g, highlight, ox, oy, right, 11, 12+bob, 8, 3);
            Pixel(g, shadow, ox, oy, right, 11, 2+bob, 12, 10);
            Pixel(g, kind == 0 ? Brushes::Gray : cloth, ox, oy, right, 12, 3+bob, 10, 8);
            Pixel(g, shadow, ox, oy, right, 16, 6+bob, 7, 3);
            Pixel(g, Brushes::OrangeRed, ox, oy, right, 19, 7+bob, 2, 1);
            Pixel(g, cloth, ox, oy, right, 22, 13+bob, 4, 8);
            if (kind == 3)
            {
                Pixel(g, cloth, ox, oy, right, 7, 21, 18, 10);
                Pixel(g, Brushes::DarkGoldenrod, ox, oy, right, 27, 7, 2, 25);
                Pixel(g, Brushes::MediumOrchid, ox, oy, right, 25, 3, 6, 6);
                Pixel(g, Brushes::Plum, ox, oy, right, 27, 4, 2, 2);
            }
            else if (kind == 1)
            {
                Pixel(g, Brushes::DarkGoldenrod, ox, oy, right, 24, 16, 7, 2);
                Pixel(g, Brushes::Silver, ox, oy, right, 27, 3, 2, 13);
                Pixel(g, Brushes::LightSteelBlue, ox, oy, right, 10, 4+bob, 12, 2);
            }
            else
                Pixel(g, Brushes::Gray, ox, oy, right, 25, 19+bob, 5, 3);
        }
        }
        if(health<=0) return;
        float ratio = maxHealth > 0 ? static_cast<float>(health) / maxHealth : 0.0f;
        if (ratio > 1.0f) ratio = 1.0f;
        if (ratio < 0.0f) ratio = 0.0f;
        g->FillRectangle(Brushes::Black, x-5.0f, groundY-(drawn ? visualHeight+12.0f : 78.0f), 50.0f, 7.0f);
        g->FillRectangle(Brushes::Firebrick, x-4.0f, groundY-(drawn ? visualHeight+11.0f : 77.0f), 48.0f*ratio, 5.0f);
        g->DrawRectangle(Pens::DarkGoldenrod, x-5.0f, groundY-(drawn ? visualHeight+12.0f : 78.0f), 50.0f, 7.0f);
    }
}
