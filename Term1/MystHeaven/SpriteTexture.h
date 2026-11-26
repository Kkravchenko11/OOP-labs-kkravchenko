#pragma once
#using <System.dll>
#using <System.Drawing.dll>
namespace MystHeaven
{
    ref class SpriteTexture abstract sealed
    {
    public:
        static bool Draw(System::Drawing::Graphics^ graphics, int index,
            float centerX, float feetY, float height, bool facingRight);
        static bool DrawFrame(System::Drawing::Graphics^ graphics, int index,
            float centerX, float feetY, float height, bool facingRight, int row, int frame);
        static void Release();
    private:
        static array<System::Drawing::Bitmap^>^ textures;
        static array<bool>^ attempted;
        static array<System::Drawing::Bitmap^>^ atlases;
        static array<bool>^ atlasAttempted;
        static System::Drawing::Bitmap^ GetAtlas(int index);
        static System::String^ TextureName(int index);
        static SpriteTexture();
        static System::Drawing::Bitmap^ GetTexture(int index);
    };
}
