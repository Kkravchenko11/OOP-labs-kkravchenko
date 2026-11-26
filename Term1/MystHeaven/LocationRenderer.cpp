#include "LocationRenderer.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;

namespace MystHeaven
{
    LocationRenderer::LocationRenderer()
    {
        backgroundImage = LoadTexture("outskirts_background.png");
        groundImage = LoadTexture("outskirts_ground.png");
        levelBackgrounds = gcnew array<Bitmap^>(3);
        levelGrounds = gcnew array<Bitmap^>(3);
        array<String^>^ names = gcnew array<String^> { "cathedral", "forest", "citadel" };
        for (int i = 0; i < 3; ++i)
        {
            levelBackgrounds[i] = LoadTexture(names[i] + "_background.png");
            levelGrounds[i] = LoadTexture(names[i] + "_ground.png");
        }
    }

    LocationRenderer::~LocationRenderer()
    {
        if (backgroundImage != nullptr) delete backgroundImage;
        if (groundImage != nullptr) delete groundImage;
        for (int i = 0; i < 3; ++i)
        {
            if (levelBackgrounds[i] != nullptr) delete levelBackgrounds[i];
            if (levelGrounds[i] != nullptr) delete levelGrounds[i];
        }
        backgroundImage = nullptr;
        groundImage = nullptr;
    }

    Bitmap^ LocationRenderer::LoadTexture(String^ fileName)
    {
        String^ path = System::IO::Path::Combine(
            System::IO::Path::Combine(Environment::CurrentDirectory, "assets"), fileName);
        if (!System::IO::File::Exists(path))
            path = System::IO::Path::Combine(
                System::IO::Path::Combine(AppDomain::CurrentDomain->BaseDirectory, "assets"), fileName);
        try
        {
            Bitmap^ source = gcnew Bitmap(path);
            try { return gcnew Bitmap(source); }
            finally { delete source; }
        }
        catch (System::Exception^) { return nullptr; }
    }

    void LocationRenderer::DrawImageLayer(Graphics^ graphics, Bitmap^ image,
        int width, int y, int height, float offset)
    {
        if (height <= 0 || width <= 0) return;
        int sourceX = static_cast<int>(offset) % image->Width;
        if (sourceX < 0) sourceX += image->Width;
        int screenX = 0;
        while (screenX < width)
        {
            int count = image->Width - sourceX;
            if (count > width - screenX) count = width - screenX;
            graphics->DrawImage(image, Rectangle(screenX, y, count, height),
                Rectangle(sourceX, 0, count, image->Height), GraphicsUnit::Pixel);
            screenX += count;
            sourceX = 0;
        }
    }

    void LocationRenderer::DrawLevel(int level, Graphics^ g, int w, int h,
        float cameraX, float worldWidth, float groundY)
    {
        if (level == 1) { DrawOutskirts(g, w, h, cameraX, worldWidth, groundY); return; }
        if (w <= 0 || h <= 0) return;
        int ground = static_cast<int>(groundY);
        if (ground < 0) ground = 0;
        if (ground > h) ground = h;
        if (level >= 2 && level <= 4 && levelBackgrounds[level-2] != nullptr && levelGrounds[level-2] != nullptr)
        {
            InterpolationMode previous = g->InterpolationMode;
            g->InterpolationMode = InterpolationMode::NearestNeighbor;
            try
            {
                DrawImageLayer(g, levelBackgrounds[level-2], w, 0, ground, cameraX * 0.65f);
                DrawImageLayer(g, levelGrounds[level-2], w, ground, h-ground, cameraX);
            }
            finally { g->InterpolationMode = previous; }
            return;
        }
        Color top = level == 2 ? Color::FromArgb(12, 26, 48) :
            (level == 3 ? Color::FromArgb(35, 13, 25) : Color::FromArgb(23, 16, 25));
        Color bottom = level == 2 ? Color::FromArgb(53, 83, 102) :
            (level == 3 ? Color::FromArgb(104, 35, 49) : Color::FromArgb(91, 26, 38));
        LinearGradientBrush^ sky = gcnew LinearGradientBrush(Rectangle(0,0,w,h), top, bottom, LinearGradientMode::Vertical);
        g->FillRectangle(sky, 0, 0, w, h);
        delete sky;
        if (level == 3)
        {
            DrawTrees(g, w, cameraX, groundY);
            for (int i = 0; i < w; i += 17)
                g->DrawLine(Pens::DarkRed, i, ground, i + 4, ground - 14);
        }
        else
        {
            int offset = static_cast<int>(cameraX * 0.55f) % 240;
            SolidBrush^ stone = gcnew SolidBrush(Color::FromArgb(38, 36, 48));
            Pen^ arch = gcnew Pen(level == 2 ? Color::SteelBlue : Color::Maroon, 9.0f);
            for (int i = -1; i < w / 240 + 2; ++i)
            {
                int x = i * 240 - offset;
                g->FillRectangle(stone, x, 0, 35, ground);
                g->DrawArc(arch, x + 35, 85, 205, 200, 180, 180);
                g->DrawLine(arch, x + 35, 185, x + 35, ground);
                g->DrawLine(arch, x + 240, 185, x + 240, ground);
                g->FillRectangle(Brushes::DarkGoldenrod, x + 105, ground - 85, 7, 35);
                g->FillEllipse(Brushes::Orange, x + 102, ground - 96, 13, 15);
            }
            delete arch;
            delete stone;
        }
        DrawGround(g, w, h, cameraX, groundY);
    }

    void LocationRenderer::DrawOutskirts(Graphics^ graphics, int viewWidth,
        int viewHeight, float cameraX, float worldWidth, float groundY)
    {
        if (viewWidth <= 0 || viewHeight <= 0) return;
        if (backgroundImage != nullptr && groundImage != nullptr)
        {
            int ground = static_cast<int>(groundY);
            if (ground < 0) ground = 0;
            if (ground > viewHeight) ground = viewHeight;
            InterpolationMode previous = graphics->InterpolationMode;
            graphics->InterpolationMode = InterpolationMode::NearestNeighbor;
            DrawImageLayer(graphics, backgroundImage, viewWidth, 0, ground, cameraX * 0.65f);
            DrawImageLayer(graphics, groundImage, viewWidth, ground, viewHeight - ground, cameraX);
            graphics->InterpolationMode = previous;
            return;
        }
        DrawSky(graphics, viewWidth, viewHeight);
        DrawRuins(graphics, viewWidth, cameraX, groundY);
        DrawTrees(graphics, viewWidth, cameraX, groundY);
        DrawVillage(graphics, viewWidth, cameraX, groundY);
        DrawGround(graphics, viewWidth, viewHeight, cameraX, groundY);
    }

    void LocationRenderer::DrawSky(Graphics^ g, int width, int height)
    {
        LinearGradientBrush^ sky = gcnew LinearGradientBrush(Rectangle(0, 0, width, height),
            Color::FromArgb(27, 29, 43), Color::FromArgb(112, 88, 94), LinearGradientMode::Vertical);
        g->FillRectangle(sky, 0, 0, width, height);
        delete sky;
        SolidBrush^ moon = gcnew SolidBrush(Color::FromArgb(218, 128, 115));
        g->FillEllipse(moon, width - 240, 65, 92, 92);
        delete moon;
        SolidBrush^ cloud = gcnew SolidBrush(Color::FromArgb(55, 42, 43, 58));
        for (int i = 0; i < 9; ++i)
            g->FillRectangle(cloud, (i * 173) % width - 80, 85 + (i * 37) % 180, 230, 12 + i % 3 * 7);
        delete cloud;
    }

    void LocationRenderer::DrawRuins(Graphics^ g, int width, float cameraX, float groundY)
    {
        int baseY = static_cast<int>(groundY) - 75;
        SolidBrush^ mountain = gcnew SolidBrush(Color::FromArgb(65, 66, 82));
        int offset = static_cast<int>(cameraX * 0.15f);
        for (int i = -1; i < 7; ++i)
        {
            int x = i * 340 - offset;
            array<Point>^ points = gcnew array<Point> { Point(x, baseY), Point(x + 85, baseY - 145),
                Point(x + 160, baseY - 190 - (i % 3) * 20), Point(x + 280, baseY - 65), Point(x + 420, baseY) };
            g->FillPolygon(mountain, points);
        }
        delete mountain;
        SolidBrush^ stone = gcnew SolidBrush(Color::FromArgb(51, 52, 65));
        Pen^ arch = gcnew Pen(Color::FromArgb(51, 52, 65), 13.0f);
        offset = static_cast<int>(cameraX * 0.35f);
        for (int i = -1; i < 12; ++i)
        {
            int x = i * 185 - offset;
            if (x < -200 || x > width + 100) continue;
            int top = baseY - 130 - (i % 3) * 18;
            g->FillRectangle(stone, x, top, 26, baseY - top);
            g->FillRectangle(stone, x + 130, top + 10, 26, baseY - top - 10);
            g->DrawArc(arch, x + 13, top - 40, 130, 95, 180, 180);
            if (i % 3 == 0) g->FillRectangle(stone, x - 12, top - 65, 50, 65);
        }
        delete arch;
        delete stone;
        SolidBrush^ mist = gcnew SolidBrush(Color::FromArgb(32, 179, 167, 183));
        for (int i = 0; i < 5; ++i) g->FillRectangle(mist, 0, baseY - 100 + i * 23, width, 13);
        delete mist;
    }

    void LocationRenderer::DrawTrees(Graphics^ g, int width, float cameraX, float groundY)
    {
        int offset = static_cast<int>(cameraX * 0.6f);
        Pen^ trunk = gcnew Pen(Color::FromArgb(37, 31, 40), 12.0f);
        Pen^ branch = gcnew Pen(Color::FromArgb(37, 31, 40), 5.0f);
        for (int i = 0; i < 12; ++i)
        {
            int x = i * 280 + 80 - offset;
            if (x < -150 || x > width + 150) continue;
            int y = static_cast<int>(groundY) - 15;
            int h = 130 + i % 3 * 35;
            g->DrawLine(trunk, x, y, x - 15, y - h);
            g->DrawLine(branch, x - 8, y - h / 2, x - 80, y - h + 20);
            g->DrawLine(branch, x - 80, y - h + 20, x - 105, y - h - 20);
            g->DrawLine(branch, x - 12, y - h + 30, x + 65, y - h - 25);
            g->DrawLine(branch, x + 30, y - h, x + 25, y - h - 55);
            g->DrawLine(branch, x - 15, y - h, x - 45, y - h - 45);
        }
        delete branch;
        delete trunk;
    }

    void LocationRenderer::DrawVillage(Graphics^ g, int width, float cameraX, float groundY)
    {
        int y = static_cast<int>(groundY) - 10;
        int offset = static_cast<int>(cameraX * 0.85f);
        SolidBrush^ wall = gcnew SolidBrush(Color::FromArgb(49, 44, 51));
        SolidBrush^ roof = gcnew SolidBrush(Color::FromArgb(31, 29, 37));
        SolidBrush^ window = gcnew SolidBrush(Color::FromArgb(19, 21, 29));
        SolidBrush^ fire = gcnew SolidBrush(Color::FromArgb(224, 102, 42));
        SolidBrush^ light = gcnew SolidBrush(Color::FromArgb(255, 186, 85));
        Pen^ timber = gcnew Pen(Color::FromArgb(81, 63, 61), 5.0f);
        for (int i = 0; i < 7; ++i)
        {
            int x = 260 + i * 510 - offset;
            if (x < -250 || x > width + 100) continue;
            int top = y - 158 - (i % 2) * 30;
            g->FillRectangle(wall, x, top, 175, y - top);
            array<Point>^ points = gcnew array<Point> { Point(x - 15, top + 6), Point(x + 80, top - 85), Point(x + 190, top + 6) };
            g->FillPolygon(roof, points);
            g->DrawLine(timber, x + 8, top, x + 8, y);
            g->DrawLine(timber, x + 165, top, x + 165, y);
            g->DrawLine(timber, x, top + 74, x + 175, top + 74);
            g->DrawLine(timber, x + 8, top + 74, x + 165, y);
            g->FillRectangle(window, x + 65, y - 62, 42, 62);
            for (int j = 0; j < 2; ++j)
            {
                int wx = x + 25 + j * 95;
                g->FillRectangle(window, wx, top + 24, 30, 42);
                if (i % 2 == 0)
                {
                    g->FillRectangle(fire, wx + 4, top + 30, 22, 32);
                    g->FillRectangle(light, wx + 10, top + 43, 9, 19);
                }
            }
            if (i % 2 == 0)
            {
                for (int j = 0; j < 9; ++j)
                {
                    int fx = x + 84 + j * 8;
                    int fy = top - 75 + j * 7;
                    g->FillRectangle(fire, fx, fy - 12 - j % 3 * 7, 10, 23 + j % 3 * 7);
                    g->FillRectangle(light, fx + 3, fy, 4, 10);
                }
            }
        }
        delete timber; delete light; delete fire; delete window; delete roof; delete wall;
        Pen^ fence = gcnew Pen(Color::FromArgb(61, 49, 49), 5.0f);
        offset = static_cast<int>(cameraX * 0.95f);
        for (int i = 0; i < 45; ++i)
        {
            int x = i * 85 - offset;
            if (x < -100 || x > width + 100) continue;
            g->DrawLine(fence, x, y, x + i % 3 * 3, y - 45);
            if (i % 5 != 0) g->DrawLine(fence, x, y - 28, x + 85, y - 34);
        }
        delete fence;
    }

    void LocationRenderer::DrawGround(Graphics^ g, int width, int height, float cameraX, float groundY)
    {
        int ground = static_cast<int>(groundY);
        if (ground >= height) return;
        SolidBrush^ base = gcnew SolidBrush(Color::FromArgb(34, 32, 39));
        g->FillRectangle(base, 0, ground, width, height - ground);
        delete base;
        SolidBrush^ brick = gcnew SolidBrush(Color::FromArgb(65, 61, 67));
        SolidBrush^ edge = gcnew SolidBrush(Color::FromArgb(117, 105, 101));
        SolidBrush^ grass = gcnew SolidBrush(Color::FromArgb(115, 65, 55));
        int offset = static_cast<int>(cameraX);
        for (int row = 0; ground + row * 22 < height; ++row)
        {
            int y = ground + row * 22;
            for (int x = -(offset % 48) - 48 - (row % 2) * 24; x < width; x += 48)
            {
                g->FillRectangle(brick, x + 1, y + 1, 45, 19);
                g->FillRectangle(edge, x + 2, y + 1, 43, 2);
            }
        }
        g->FillRectangle(edge, 0, ground, width, 3);
        for (int x = -(offset % 23); x < width; x += 23)
        {
            int h = 5 + ((x + offset + 23) % 9);
            g->FillRectangle(grass, x, ground - h, 2, h);
        }
        delete grass; delete edge; delete brick;
    }
}
