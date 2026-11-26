#include "GameHud.h"
using namespace System;
using namespace System::Drawing;
namespace MystHeaven
{
    void GameHud::Bar(Graphics^ g, float x, float y, int value, int maximum, Brush^ fill)
    {
        float ratio = maximum > 0 ? static_cast<float>(value) / maximum : 0.0f;
        if (ratio < 0.0f) ratio = 0.0f;
        if (ratio > 1.0f) ratio = 1.0f;
        g->FillRectangle(Brushes::Black, x, y, 224.0f, 14.0f);
        g->FillRectangle(fill, x+2, y+2, 220.0f*ratio, 10.0f);
        g->DrawRectangle(Pens::DarkGoldenrod, x, y, 224.0f, 14.0f);
    }
    void GameHud::Draw(Graphics^ g, bool hasPlayer, int hp, int maxHp, int stamina, int maxStamina, int exceed, int alive, int total, int w, int h, int level)
    {
        Font^ titleFont = gcnew Font("Georgia", 15.0f, FontStyle::Bold);
        Font^ smallFont = gcnew Font("Segoe UI", 9.0f);
        SolidBrush^ panel = gcnew SolidBrush(Color::FromArgb(205, 13, 13, 18));
        try
        {
            g->FillRectangle(panel, 15, 15, 310, 152);
            g->DrawRectangle(Pens::DarkGoldenrod, 15, 15, 310, 152);
            g->DrawString("MYSTHEAVEN", titleFont, Brushes::Wheat, 25.0f, 22.0f);
            if (hasPlayer)
            {
                g->DrawString(String::Format("HP  {0}/{1}", hp, maxHp), smallFont, Brushes::WhiteSmoke, 25.0f, 51.0f);
                Bar(g, 25, 70, hp, maxHp, Brushes::Firebrick);
                g->DrawString(String::Format("STAMINA  {0}/{1}", stamina, maxStamina), smallFont, Brushes::WhiteSmoke, 25.0f, 87.0f);
                Bar(g, 25, 105, stamina, maxStamina, Brushes::ForestGreen);
                g->DrawString("EXCEED", smallFont, Brushes::Wheat, 25.0f, 132.0f);
                for (int i = 0; i < 3; ++i)
                {
                    int x = 105 + i * 28;
                    array<Point>^ diamond = gcnew array<Point>(4) {Point(x,132), Point(x+10,142), Point(x,152), Point(x-10,142)};
                    g->FillPolygon(i < exceed ? Brushes::Goldenrod : Brushes::DarkSlateGray, diamond);
                    g->DrawPolygon(Pens::Wheat, diamond);
                }
                if (hp <= 0 || (total > 0 && alive == 0))
                {
                    String^ message = hp <= 0 ? "YOU DIED - R: Respawn / Restart" : (level == 4 ? "VICTORY - R: Restart" : "CLEARED - Reach exit, then Enter");
                    if(hp>0 && level!=4){g->FillRectangle(panel,w/2-230,105,460,45);g->DrawString(message,smallFont,Brushes::Wheat,w/2-210.0f,115.0f);}
                    else{g->FillRectangle(panel,w/2-265,h/2-45,530,90);g->DrawString(message,titleFont,hp<=0?Brushes::IndianRed:Brushes::Wheat,w/2-245.0f,h/2-15.0f);}
                }
            }
            g->FillRectangle(panel, w-250, 15, 235, 67);
            g->DrawString(level == 1 ? "I - ASHEN OUTSKIRTS" : (level == 2 ? "II - SUNKEN CATHEDRAL" : (level == 3 ? "III - BLOODTHORN FOREST" : "IV - CITADEL OF THE FALLEN")), smallFont, Brushes::Wheat, w-238.0f, 25.0f);
            g->DrawString(String::Format("Enemies remaining: {0}/{1}", alive, total), smallFont, Brushes::WhiteSmoke, w-238.0f, 49.0f);
            g->FillRectangle(panel, 15, h-33, w-30, 22);
            g->DrawString("A/D Move   SPACE Jump   LMB/J Combo   Q Spin   SHIFT Dodge   E Exceed   I Inventory   H Heal   F Interact   F11   ESC Pause", smallFont, Brushes::Wheat, 25.0f, h-32.0f);
        }
        finally { delete panel; delete smallFont; delete titleFont; }
    }
    void GameHud::DrawBoss(Graphics^ g,int hp,int maximum,int phase)
    {
        float ratio=maximum>0?static_cast<float>(hp)/maximum:0;
        if(ratio<0)ratio=0; if(ratio>1)ratio=1;
        g->FillRectangle(Brushes::Black,180,513,640,42);
        g->DrawRectangle(Pens::DarkGoldenrod,180,513,640,42);
        g->DrawString(String::Format("FALLEN KING  |  PHASE {0}  |  {1}/{2}",phase,hp,maximum),SystemFonts::DefaultFont,Brushes::Wheat,195.0f,516.0f);
        g->FillRectangle(phase==2?Brushes::Crimson:Brushes::Firebrick,190.0f,536.0f,620.0f*ratio,12.0f);
        g->DrawRectangle(Pens::DarkGoldenrod,190,536,620,12);
    }
    void GameHud::DrawInventory(Graphics^ g, array<String^>^ rows, int selected)
    {
        SolidBrush^ panel = gcnew SolidBrush(Color::FromArgb(244, 14, 14, 22));
        Font^ title = gcnew Font("Georgia", 21.0f, FontStyle::Bold);
        Font^ body = gcnew Font("Segoe UI", 12.0f);
        try
        {
            g->FillRectangle(panel, 125, 65, 750, 470);
            g->DrawRectangle(Pens::DarkGoldenrod,125,65,750,470);
            g->DrawString("INVENTORY",title,Brushes::Wheat,145.0f,80.0f);
            g->DrawString("Wheel / Up / Down: select   Enter: equip or use   I: close",body,Brushes::Wheat,145.0f,123.0f);
            int first=selected>9?selected-9:0;
            for (int i=first;i<rows->Length && i<first+10;++i)
            {
                float y=160.0f+(i-first)*32.0f;
                if (i==selected) g->FillRectangle(Brushes::DarkSlateGray,140.0f,y,720.0f,30.0f);
                g->DrawString(rows[i],body,Brushes::WhiteSmoke,150.0f,y+4);
            }
            g->DrawString("H: quick heal outside inventory. Game paused.",body,Brushes::Wheat,145.0f,503.0f);
        }
        finally { delete panel; delete title; delete body; }
    }
}
