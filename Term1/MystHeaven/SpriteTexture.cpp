#include "SpriteTexture.h"
using namespace System;
using namespace System::IO;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
namespace MystHeaven
{
    SpriteTexture::SpriteTexture()
    {
        textures = gcnew array<Bitmap^>(14);
        attempted = gcnew array<bool>(14);
        atlases = gcnew array<Bitmap^>(14);
        atlasAttempted = gcnew array<bool>(14);
    }
    Bitmap^ SpriteTexture::GetTexture(int index)
    {
        if (index < 0 || index >= 14) return nullptr;
        if (attempted[index]) return textures[index];
        attempted[index] = true;
        String^ name = TextureName(index);
        try
        {
            String^ path = Path::Combine("assets/sprites", name);
            if (File::Exists(path))
                textures[index] = gcnew Bitmap(path);
        }
        catch (Exception^) { textures[index] = nullptr; }
        return textures[index];
    }
    String^ SpriteTexture::TextureName(int index)
    {
        String^ name;
        switch (index)
        {
        case 0: name = "warrior.png"; break;
        case 1: name = "wanderer.png"; break;
        case 2: name = "soldier.png"; break;
        case 3: name = "hound.png"; break;
        case 4: name = "priest.png"; break;
        case 5: name = "faceless_monk.png"; break;
        case 6: name = "drowned_knight.png"; break;
        case 7: name = "weeping_maiden.png"; break;
        case 8: name = "altar_fanatic.png"; break;
        case 9: name = "blood_hunter.png"; break;
        case 10: name = "root_eater.png"; break;
        case 11: name = "scarlet_spider.png"; break;
        case 12: name = "forest_apostate.png"; break;
        default: name = "fallen_king.png"; break;
        }
        return name;
    }
    Bitmap^ SpriteTexture::GetAtlas(int index)
    {
        if(index<0 || index>=14) return nullptr;
        if(atlasAttempted[index]) return atlases[index];
        atlasAttempted[index]=true;
        try {
            String^ path=Path::Combine("assets/animations",TextureName(index));
            if(File::Exists(path)) {
                Bitmap^ image=gcnew Bitmap(path);
                if(image->Width==1536 && image->Height==(index==0?2496:1920)) atlases[index]=image;
                else delete image;
            }
        } catch(Exception^) { atlases[index]=nullptr; }
        return atlases[index];
    }
    bool SpriteTexture::DrawFrame(Graphics^ g,int index,float x,float feet,float height,bool right,int row,int frame)
    {
        Bitmap^ image=GetAtlas(index);
        if(image==nullptr) return false;
        if(row<0 || row>=image->Height/192) row=0;
        if(frame<0) frame=0; if(frame>7) frame=7;
        float scale=height/108.0f;
        GraphicsState^ saved=g->Save();
        try {
            g->InterpolationMode=InterpolationMode::NearestNeighbor;
            g->PixelOffsetMode=PixelOffsetMode::Half;
            g->TranslateTransform(x,feet);
            if(!right)g->ScaleTransform(-1.0f,1.0f);
            g->DrawImage(image,RectangleF(-96*scale,-156*scale,192*scale,192*scale),RectangleF(frame*192.0f,row*192.0f,192,192),GraphicsUnit::Pixel);
        } finally {g->Restore(saved);}
        return true;
    }
    bool SpriteTexture::Draw(Graphics^ graphics, int index, float centerX,
        float feetY, float height, bool facingRight)
    {
        Bitmap^ image = GetTexture(index);
        if (image == nullptr) return false;
        float width = height * image->Width / image->Height;
        GraphicsState^ state = graphics->Save();
        try
        {
            graphics->InterpolationMode = InterpolationMode::NearestNeighbor;
            graphics->PixelOffsetMode = PixelOffsetMode::Half;
            graphics->TranslateTransform(centerX, feetY);
            if (!facingRight) graphics->ScaleTransform(-1.0f, 1.0f);
            graphics->DrawImage(image, RectangleF(-width/2, -height, width, height));
        }
        finally { graphics->Restore(state); }
        return true;
    }
    void SpriteTexture::Release()
    {
        for (int i = 0; i < 14; ++i)
        {
            if (textures[i] != nullptr) delete textures[i];
            textures[i] = nullptr;
            attempted[i] = false;
            if(atlases[i]!=nullptr) delete atlases[i];
            atlases[i]=nullptr; atlasAttempted[i]=false;
        }
    }
}
