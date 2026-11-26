#include "CombatEffects.h"
using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
namespace MystHeaven
{
    void CombatEffects::DrawSwing(Graphics^ g, float x, float feetY, bool right, float progress,int style)
    {
        if (progress < 0 || progress >= 1) return;
        GraphicsState^ saved = g->Save();
        int alpha = static_cast<int>(230 * (1 - progress));
        Pen^ glow = gcnew Pen(Color::FromArgb(alpha / 3, 255, style==4?75:170, 65), style==4?16.0f:12.0f);
        Pen^ blade = gcnew Pen(Color::FromArgb(alpha, 255, 235, 195), 3.0f);
        try
        {
            g->SmoothingMode = SmoothingMode::AntiAlias;
            g->TranslateTransform(x, feetY - 38.0f);
            if (!right) g->ScaleTransform(-1.0f, 1.0f);
            float angle = style==2?25.0f-140.0f*progress:(style==3?-150.0f+170.0f*progress:(style==4?-180.0f+300.0f*progress:-110.0f+140.0f*progress));
            float width=style==4?170.0f:115.0f, height=style==3?120.0f:(style==4?70.0f:96.0f),left=style==4?-width/2:-35.0f;
            float sweep=style==2?-85.0f:(style==4?120.0f:85.0f);
            g->DrawArc(glow,left,-height/2,width,height,angle,sweep);
            g->DrawArc(blade,left,-height/2,width,height,angle,sweep);
        }
        finally { delete glow; delete blade; g->Restore(saved); }
    }
    void CombatEffects::DrawHit(Graphics^ g, float x, float y, float remaining)
    {
        if (remaining <= 0) return;
        float t = 1.0f - remaining / 0.22f;
        int alpha = static_cast<int>(220 * (1 - t));
        if (alpha < 0) alpha = 0;
        if (alpha > 220) alpha = 220;
        SolidBrush^ spark = gcnew SolidBrush(Color::FromArgb(alpha, 255, 175, 85));
        try
        {
            for (int i = 0; i < 8; ++i)
            {
                double angle = i * 0.785398;
                float radius = 8 + 35 * t;
                float px = x + static_cast<float>(Math::Cos(angle)) * radius;
                float py = y + static_cast<float>(Math::Sin(angle)) * radius;
                g->FillRectangle(spark, px, py, 4.0f, 3.0f);
            }
        }
        finally { delete spark; }
    }
    void CombatEffects::DrawAmbient(Graphics^ g,float time,int level)
    {
        Color c=level==2?Color::LightSkyBlue:(level==3?Color::IndianRed:Color::OrangeRed);
        SolidBrush^ b=gcnew SolidBrush(Color::FromArgb(75,c));
        try{for(int i=0;i<18;++i){float x=static_cast<float>(Math::Sin(i*12.345+time*0.24)*500+500);float y=500-static_cast<float>(Math::IEEERemainder(i*37+time*14,450)+225);g->FillRectangle(b,x,y,2.0f,2.0f);}}finally{delete b;}
    }
    void CombatEffects::DrawAura(Graphics^ g,float x,float y,float progress,int kind)
    {
        if(progress<0||progress>1)return;
        Color color=kind==10?Color::LimeGreen:(kind==11?Color::Gold:(kind==12?Color::Wheat:Color::Crimson));
        SolidBrush^ b=gcnew SolidBrush(Color::FromArgb(110,color));
        SolidBrush^ glow=gcnew SolidBrush(Color::FromArgb(20,color));
        try {g->FillEllipse(glow,x-40,y-40,80.0f,80.0f);g->FillEllipse(glow,x-24,y-24,48.0f,48.0f);for(int i=0;i<10;++i){double a=i*0.628318+progress*5;float r=18+progress*22;float xx=x+static_cast<float>(Math::Cos(a))*r, yy=y+static_cast<float>(Math::Sin(a))*r-progress*12;g->FillRectangle(b,xx,yy,3.0f,3.0f);}}finally{delete glow;delete b;}
    }
    void CombatEffects::DrawDust(Graphics^ g,float x,float y,float time,bool right)
    {
        SolidBrush^ b=gcnew SolidBrush(Color::FromArgb(100,150,130,110));
        try{for(int i=0;i<5;++i){float t=static_cast<float>(Math::Sin(time*9+i)*0.5+0.5);g->FillEllipse(b,x+(right?-1:1)*(12+i*5+t*8),y-3-t*12,3+t*3,2+t*2);}}finally{delete b;}
    }
    void CombatEffects::DrawProjectile(Graphics^ g,float x,float y,float time)
    {
        float r=12+static_cast<float>(Math::Sin(time*14))*2;
        SolidBrush^ glow=gcnew SolidBrush(Color::FromArgb(70,172,50,240));
        try{g->FillEllipse(glow,x-r-5,y-r-5,2*r+10,2*r+10);g->FillEllipse(Brushes::Indigo,x-r,y-r,2*r,2*r);g->FillEllipse(Brushes::Orchid,x-6,y-6,12.0f,12.0f);g->FillEllipse(Brushes::WhiteSmoke,x-2,y-2,4.0f,4.0f);}finally{delete glow;}
    }
    void CombatEffects::DrawPulse(Graphics^ g,float x,float feet,float progress,float radius,int kind)
    {
        if(progress<0||progress>1)return;
        float r=radius*(0.25f+0.75f*progress);int alpha=static_cast<int>(200*(1-progress));
        Pen^ p=gcnew Pen(Color::FromArgb(alpha,kind==2?Color::MediumPurple:Color::Crimson),3.0f);
        try{g->DrawEllipse(p,x-r,feet-22-progress*50,2*r,22+progress*50);}finally{delete p;}
    }
}
