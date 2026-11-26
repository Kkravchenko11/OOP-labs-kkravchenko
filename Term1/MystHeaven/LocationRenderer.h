#pragma once
#using <System.dll>
#using <System.Drawing.dll>

namespace MystHeaven
{
    ref class LocationRenderer
    {
    public:
        LocationRenderer();
        ~LocationRenderer();
        void DrawLevel(int level, System::Drawing::Graphics^ graphics,
            int viewWidth, int viewHeight, float cameraX, float worldWidth, float groundY);
        void DrawOutskirts(System::Drawing::Graphics^ graphics,
            int viewWidth, int viewHeight, float cameraX, float worldWidth, float groundY);
    private:
        System::Drawing::Bitmap^ backgroundImage;
        System::Drawing::Bitmap^ groundImage;
        array<System::Drawing::Bitmap^>^ levelBackgrounds;
        array<System::Drawing::Bitmap^>^ levelGrounds;
        System::Drawing::Bitmap^ LoadTexture(System::String^ fileName);
        void DrawImageLayer(System::Drawing::Graphics^ graphics, System::Drawing::Bitmap^ image,
            int width, int y, int height, float offset);
        void DrawSky(System::Drawing::Graphics^ graphics, int width, int height);
        void DrawRuins(System::Drawing::Graphics^ graphics, int width, float cameraX, float groundY);
        void DrawTrees(System::Drawing::Graphics^ graphics, int width, float cameraX, float groundY);
        void DrawVillage(System::Drawing::Graphics^ graphics, int width, float cameraX, float groundY);
        void DrawGround(System::Drawing::Graphics^ graphics, int width, int height, float cameraX, float groundY);
    };
}
