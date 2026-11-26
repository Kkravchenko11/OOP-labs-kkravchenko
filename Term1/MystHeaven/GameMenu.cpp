#include "GameMenu.h"
using namespace System;
using namespace System::Drawing;
namespace MystHeaven {
int GameMenu::Count(int page){return page==1?8:(page==2?6:(page==3?1:5));}
int GameMenu::Hit(int page,float x,float y){if(x<290||x>710)return -1; int top=page==1?150:220;for(int i=0;i<Count(page);++i)if(y>=top+i*48&&y<top+42+i*48)return i;return -1;}
void GameMenu::Draw(Graphics^ g,int page,int selected,bool hasSession,const GameSettings* settings)
{
    SolidBrush^ shade=gcnew SolidBrush(Color::FromArgb(195,10,9,15));
    Font^ title=gcnew Font("Georgia",34,FontStyle::Bold);
    Font^ body=gcnew Font("Segoe UI",15);
    StringFormat^ centered=gcnew StringFormat(); centered->Alignment=StringAlignment::Center; centered->LineAlignment=StringAlignment::Center;
    try {
        g->FillRectangle(shade,0,0,1000,600);
        g->DrawString(page==0?"MYSTHEAVEN":page==1?"SETTINGS":page==2?"PAUSED":"CONTROLS",title,Brushes::Wheat,RectangleF(0,55,1000,80),centered);
        array<String^>^ rows;
        if(page==0) rows=gcnew array<String^>{"New game","Continue","Settings","Controls","Exit"};
        else if(page==2) rows=gcnew array<String^>{"Resume","Settings","Controls","Main menu","Exit","Save progress"};
        else if(page==1) rows=gcnew array<String^>{(settings->GetDifficulty()==0?"New game difficulty: Easy":settings->GetDifficulty()==2?"New game difficulty: Hard":"New game difficulty: Normal"),String::Format("Window size: {0} x {1}",settings->GetWidth(),settings->GetHeight()),(settings->GetMode()?"Display: Borderless fullscreen":"Display: Windowed"),String::Format("FPS target: {0}",settings->GetFpsLimit()),(settings->ShowsFps()?"FPS counter: On":"FPS counter: Off"),(settings->ShowsEffects()?"Visual effects: On":"Visual effects: Off"),(settings->UsesShake()?"Screen shake: On":"Screen shake: Off"),"Apply and back"};
        else {g->DrawString("A / D  Move    Space  Jump    LMB / J  Attack\nQ  Spin    Shift  Dodge    E  Exceed\nI  Inventory    H  Heal    F  Interact    F11  Fullscreen\nEnter  Continue    Esc  Pause / Back",body,Brushes::Wheat,RectangleF(100,125,800,90),centered); rows=gcnew array<String^>{"Back"};}
        if(page==0)g->DrawString("THE LAST LIGHT OF THE DYING HEAVENS",body,Brushes::Wheat,RectangleF(0,145,1000,40),centered);
        for(int i=0;i<rows->Length;++i){Rectangle r(290,(page==1?150:220)+i*48,420,42);g->FillRectangle(i==selected?Brushes::DarkSlateGray:Brushes::Black,r);g->DrawRectangle(i==selected?Pens::Wheat:Pens::DarkGoldenrod,r);g->DrawString(rows[i],body,page==0&&i==1&&!hasSession?Brushes::Gray:Brushes::Wheat,RectangleF(r.X,r.Y,r.Width,r.Height),centered);}
        g->DrawString("Up / Down or mouse   |   Enter / Click   |   Esc: Back",SystemFonts::DefaultFont,Brushes::Wheat,RectangleF(0,555,1000,25),centered);
    } finally {delete centered;delete body;delete title;delete shade;}
}
}
