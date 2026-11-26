#pragma once
#using <System.Drawing.dll>
namespace MystHeaven
{
    ref class GameHud abstract sealed
    {
    public:
        static void Draw(System::Drawing::Graphics^ graphics, bool hasPlayer, int hp, int maxHp, int stamina, int maxStamina, int exceed,
            int alive, int total, int viewWidth, int viewHeight, int level);
        static void DrawBoss(System::Drawing::Graphics^ graphics, int hp, int maximum, int phase);
        static void DrawInventory(System::Drawing::Graphics^ graphics, array<System::String^>^ rows, int selected);
    private:
        static void Bar(System::Drawing::Graphics^ graphics, float x, float y,
            int value, int maximum, System::Drawing::Brush^ fill);
    };
}
