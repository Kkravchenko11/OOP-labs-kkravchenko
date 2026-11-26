#pragma once
#using <System.Drawing.dll>
namespace MystHeaven
{
    ref class EnemySprite abstract sealed
    {
    public:
        static void Draw(System::Drawing::Graphics^ graphics, float x, float groundY,
            int kind, bool facingRight, int frame, int health, int maxHealth, int state);
    private:
        static void Pixel(System::Drawing::Graphics^ graphics, System::Drawing::Brush^ brush,
            float x, float y, bool right, int px, int py, int w, int h);
    };
}
