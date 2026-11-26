#pragma once
#using <System.dll>
#using <System.Drawing.dll>
namespace MystHeaven
{
    ref class CombatEffects abstract sealed
    {
    public:
        static void DrawSwing(System::Drawing::Graphics^ g, float x, float feetY, bool right, float progress, int style);
        static void DrawAmbient(System::Drawing::Graphics^ g,float time,int level);
        static void DrawAura(System::Drawing::Graphics^ g,float x,float y,float progress,int kind);
        static void DrawDust(System::Drawing::Graphics^ g,float x,float y,float time,bool right);
        static void DrawProjectile(System::Drawing::Graphics^ g,float x,float y,float time);
        static void DrawPulse(System::Drawing::Graphics^ g,float x,float feet,float progress,float radius,int kind);
        static void DrawHit(System::Drawing::Graphics^ g, float x, float y, float remaining);
    };
}
