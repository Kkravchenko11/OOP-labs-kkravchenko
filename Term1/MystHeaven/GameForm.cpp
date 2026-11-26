#include "GameForm.h"
#include "GameMenu.h"
#include "WorldMap.h"
#include "Story.h"
#include "WarriorSprite.h"
#include "EnemySprite.h"
#include "GameHud.h"
#include "SpriteTexture.h"
#include "CombatEffects.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace MystHeaven
{
    GameForm::GameForm()
    {
        settings = new GameSettings();
        settings->Load("data/settings.txt");
        menuPage=0; menuSelection=returnPage=0; hasSession=escapePressed=menuEnterPressed=false;
        frameTime=fpsTime=simulationTime=0; frameCount=measuredFps=0;
        movement = nullptr;
        battle = nullptr;
        camera = nullptr;
        animation = nullptr;
        gameTimer = nullptr;
        locationRenderer = gcnew LocationRenderer();
        Text = "MystHeaven";
        ClientSize = System::Drawing::Size(1000, 600);
        StartPosition = FormStartPosition::CenterScreen;
        FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
        MaximizeBox = false;
        BackColor = Color::FromArgb(30, 32, 40);
        DoubleBuffered = true;
        KeyPreview = true;
        fullscreen = fullscreenPressed = false;
        nextPressed = restartPressed = false;
        leftPressed = false;
        rightPressed = false;
        jumpPressed = false;
        attackPressed = chargePressed = spinPressed = dodgePressed = false;
        visualTime = 0;
        actionTime=actionDuration=deathVisual=jumpVisual=endingDelay=0;actionRow=0;
        inventoryOpen = inventoryPressed = healPressed = false;
        inventorySelection = 0;
        wheelRemainder = 0;
        interactPressed=false;
        interactionNotice=0;
        movement = new PlayerMovement(100.0f, 500.0f, 40.0f, 60.0f);
        animation = new PlayerAnimation();
        camera = new GameCamera(3000.0f, 1000.0f);
        camera->Follow(movement->GetX(), movement->GetWidth());
        battle = new Battle();
        storyScene=0;endingShown=false;
        // Restore the last saved session, but stay in the main menu.
        clock = System::Diagnostics::Stopwatch::StartNew();
        gameTimer = gcnew Timer();
        gameTimer->Interval = 8;
        fpsClock=System::Diagnostics::Stopwatch::StartNew();
        ApplySettings();
        RestoreSession();
        gameTimer->Tick += gcnew EventHandler(this, &GameForm::OnGameTick);
        gameTimer->Start();
    }

    GameForm::~GameForm()
    {
        if (gameTimer != nullptr)
        {
            gameTimer->Stop();
            delete gameTimer;
            gameTimer = nullptr;
        }
        if (locationRenderer != nullptr)
        {
            delete locationRenderer;
            locationRenderer = nullptr;
        }
        SpriteTexture::Release();
        this->!GameForm();
    }

    GameForm::!GameForm()
    {
        delete settings; settings=nullptr;
        delete battle;
        battle = nullptr;
        delete animation;
        animation = nullptr;
        delete camera;
        camera = nullptr;
        delete movement;
        movement = nullptr;
    }

    void GameForm::OnGameTick(Object^ sender, EventArgs^ e)
    {
        float deltaTime = static_cast<float>(clock->Elapsed.TotalSeconds);
        clock->Restart();
        frameTime += deltaTime;
        double interval=1.0/settings->GetFpsLimit();
        if(frameTime>=interval){frameTime=System::Math::Min(frameTime-interval,interval);Invalidate();}
        if(storyScene>0 || menuPage>=0 || inventoryOpen || !battle->GetPlayer()) { simulationTime=0; return; }
        if(!battle->GetPlayer()->IsAlive()){deathVisual+=deltaTime;if(deathVisual>0.8f)deathVisual=0.8f;simulationTime=0;return;}
        if(battle->IsFinished()&&!endingShown){endingDelay+=deltaTime;if(endingDelay>=0.75f){endingShown=true;SaveSession(false);ShowStory(5);}else battle->UpdateVisualTimers(deltaTime);simulationTime=0;return;}
        simulationTime+=deltaTime; if(simulationTime>0.10)simulationTime=0.10;
        while(simulationTime>=1.0/60.0){
        deltaTime=1.0f/60.0f; simulationTime-=1.0/60.0;
        visualTime += deltaTime;
        if(actionTime>0)actionTime-=deltaTime;
        int previousHp=battle->GetPlayer()->GetHealth();
        if(interactionNotice>0)interactionNotice-=deltaTime;
        if (jumpPressed && !battle->IsDodging()) movement->Jump();
        const float oldX = movement->GetX();
        if (battle->IsDodging())
        {
            movement->Dash((battle->IsDodgeRight() ? 1 : -1)*520*deltaTime, camera->GetWorldWidth());
            movement->Update(deltaTime, false, false, camera->GetWorldWidth());
        }
        else movement->Update(deltaTime, leftPressed, rightPressed, camera->GetWorldWidth());
        if(movement->HasFallen()){battle->Fall();break;}
        const int direction = (rightPressed ? 1 : 0) - (leftPressed ? 1 : 0);
        animation->Update(deltaTime, movement->GetX() != oldX,
            movement->IsGrounded(), direction);
        camera->Follow(movement->GetX(), movement->GetWidth());
        battle->Update(deltaTime, *movement);
        if(movement->IsGrounded())jumpVisual=0;else jumpVisual+=deltaTime;
        if(battle->GetPlayer()->GetHealth()<previousHp)StartVisualAction(8,0.30f);
        if((battle->IsFinished()&&!endingShown)||!battle->GetPlayer()->IsAlive())break;
        }
    }

    void GameForm::ResetPosition()
    {
        *movement = PlayerMovement(100.0f, 500.0f, 40.0f, 60.0f);
        movement->SetLevel(battle->GetLevelNumber());
        *camera = GameCamera(WorldMap::Width(battle->GetLevelNumber()),1000.0f);
        *animation = PlayerAnimation();
        camera->Follow(movement->GetX(), movement->GetWidth());
        leftPressed = rightPressed = jumpPressed = false;
        attackPressed = chargePressed = spinPressed = dodgePressed = false;
        visualTime = 0;
        actionTime=actionDuration=deathVisual=jumpVisual=endingDelay=0;actionRow=0;
        inventoryOpen = inventoryPressed = healPressed = false;
        inventorySelection = 0;
        clock->Restart();
        Invalidate();
    }

    void GameForm::OnKeyDown(KeyEventArgs^ e)
    {
        Form::OnKeyDown(e);
        if (e->KeyCode == Keys::F11 && !fullscreenPressed)
        {
            fullscreenPressed = true;
            SetFullscreen(!fullscreen);
            return;
        }
        if(storyScene>0){if((e->KeyCode==Keys::Enter&&!menuEnterPressed)||(e->KeyCode==Keys::Escape&&!escapePressed)){menuEnterPressed=e->KeyCode==Keys::Enter;escapePressed=e->KeyCode==Keys::Escape;DismissStory();}return;}
        if(e->KeyCode==Keys::Escape){
            if(escapePressed)return; escapePressed=true;
            if(menuPage==1){ApplySettings();if(!settings->Save("data/settings.txt"))MessageBox::Show("Cannot save settings");OpenMenu(returnPage);}
            else if(menuPage==3)OpenMenu(returnPage);
            else if(menuPage==2)OpenMenu(-1);
            else if(menuPage<0){if(inventoryOpen){inventoryOpen=false;Invalidate();}else OpenMenu(2);}
            return;
        }
        if(menuPage>=0){
            int count=GameMenu::Count(menuPage);
            if(e->KeyCode==Keys::Up)menuSelection=(menuSelection+count-1)%count;
            if(e->KeyCode==Keys::Down)menuSelection=(menuSelection+1)%count;
            if(e->KeyCode==Keys::Left && menuPage==1 && menuSelection<7)MenuAction(-1);
            if(e->KeyCode==Keys::Right && menuPage==1 && menuSelection<7)MenuAction(1);
            if(e->KeyCode==Keys::Enter && !menuEnterPressed){menuEnterPressed=true;MenuAction(1);}
            Invalidate();return;
        }
        if(menuEnterPressed && e->KeyCode==Keys::Enter)return;
        if (e->KeyCode == Keys::I && !inventoryPressed)
        {
            inventoryPressed = true;
            inventoryOpen = !inventoryOpen;
            inventorySelection = 0;
            wheelRemainder = 0;
        interactPressed=false;
        interactionNotice=0;
            leftPressed = rightPressed = jumpPressed = false;
            Invalidate();
            return;
        }
        if (inventoryOpen)
        {
            int count = battle->GetInventory().GetCount();
            if (e->KeyCode == Keys::Up) ScrollInventory(-1);
            if (e->KeyCode == Keys::Down) ScrollInventory(1);
            if (e->KeyCode == Keys::Enter && !nextPressed)
            {
                nextPressed = true;
                battle->UseItem(inventorySelection);
                count = battle->GetInventory().GetCount();
                if (inventorySelection >= count) inventorySelection = count > 0 ? count-1 : 0;
            }
            Invalidate();
            return;
        }
        if(e->KeyCode==Keys::F && !interactPressed){interactPressed=true;if(battle->Interact(movement->GetX()+movement->GetWidth()/2,movement->GetY()+movement->GetHeight())){interactionNotice=2.0f;StartVisualAction(12,0.35f);SaveSession(false);}else if(System::Math::Abs(movement->GetX()+20-Story::NoteX(battle->GetLevelNumber()))<75&&movement->GetY()+movement->GetHeight()>410)ShowStory(battle->GetLevelNumber()+5);Invalidate();return;}
        if (e->KeyCode == Keys::H && !healPressed)
        {
            healPressed = true;
            if(battle->UseElixir())StartVisualAction(10,0.65f);
            Invalidate();
            return;
        }
        if (e->KeyCode == Keys::Enter && !nextPressed)
        {
            nextPressed = true;
            if (battle->CanExit(movement->GetX()) && battle->NextLevel()){ResetPosition();SaveSession(false);ShowStory(battle->GetLevelNumber());}
            return;
        }
        if (e->KeyCode == Keys::R && !restartPressed)
        {
            restartPressed = true;
            if (!battle->GetPlayer() || !battle->GetPlayer()->IsAlive() || battle->IsFinished())
            {
                if(battle->Respawn()){ResetPosition();*movement=PlayerMovement(battle->GetCheckpointX()-20,500,40,60);movement->SetLevel(battle->GetLevelNumber());camera->Follow(movement->GetX(),movement->GetWidth());}else StartNewGame();
            }
            return;
        }
        if (e->KeyCode == Keys::A) leftPressed = true;
        if (e->KeyCode == Keys::D) rightPressed = true;
        if (e->KeyCode == Keys::Space) jumpPressed = true;
        if (e->KeyCode == Keys::J && !attackPressed)
        {
            attackPressed = true;
            battle->Attack(*movement, animation->IsFacingRight());
        }
        if (e->KeyCode == Keys::Q && !spinPressed)
        {
            spinPressed = true;
            battle->Spin(*movement, animation->IsFacingRight());
        }
        if (e->KeyCode == Keys::ShiftKey && !dodgePressed)
        {
            dodgePressed = true;
            if (movement->IsGrounded()) battle->StartDodge(animation->IsFacingRight());
        }
        if (e->KeyCode == Keys::E && !chargePressed)
        {
            chargePressed = true;
            int oldExceed=battle->GetPlayer()?battle->GetPlayer()->GetExceed():0;
            battle->Charge();
            if(battle->GetPlayer()&&battle->GetPlayer()->GetExceed()>oldExceed)StartVisualAction(11,0.55f);
        }
    }

    void GameForm::ScrollInventory(int direction)
    {
        int count = battle->GetInventory().GetCount();
        if (count <= 0) inventorySelection = 0;
        else inventorySelection = (inventorySelection + direction + count) % count;
        Invalidate();
    }

    void GameForm::OnMouseWheel(MouseEventArgs^ e)
    {
        Form::OnMouseWheel(e);
        if (storyScene>0 || menuPage>=0 || !inventoryOpen || !battle) return;
        wheelRemainder += e->Delta;
        while (wheelRemainder >= 120) { ScrollInventory(-1); wheelRemainder -= 120; }
        while (wheelRemainder <= -120) { ScrollInventory(1); wheelRemainder += 120; }
    }

    void GameForm::OnMouseDown(MouseEventArgs^ e)
    {
        Form::OnMouseDown(e);
        if(storyScene>0){if(e->Button==System::Windows::Forms::MouseButtons::Left)DismissStory();return;}
        if(menuPage>=0){
            if(e->Button==System::Windows::Forms::MouseButtons::Left){
                float sx=ClientSize.Width/1000.0f,sy=ClientSize.Height/600.0f,scale=sx<sy?sx:sy;
                if(scale>0){int hit=GameMenu::Hit(menuPage,(e->X-(ClientSize.Width-1000*scale)/2)/scale,(e->Y-(ClientSize.Height-600*scale)/2)/scale);if(hit>=0){menuSelection=hit;MenuAction(1);}}
            } return;
        }
        if (e->Button == System::Windows::Forms::MouseButtons::Left && battle != nullptr && !inventoryOpen)
        {
            battle->Attack(*movement, animation->IsFacingRight());
            Invalidate();
        }
    }

    void GameForm::OnKeyUp(KeyEventArgs^ e)
    {
        Form::OnKeyUp(e);
        if(e->KeyCode==Keys::Escape)escapePressed=false;
        if(e->KeyCode==Keys::Enter)menuEnterPressed=false;
        if (e->KeyCode == Keys::I) inventoryPressed = false;
        if (e->KeyCode == Keys::H) healPressed = false;
        if(e->KeyCode==Keys::F)interactPressed=false;
        if (e->KeyCode == Keys::F11) fullscreenPressed = false;
        if (e->KeyCode == Keys::Enter) nextPressed = false;
        if (e->KeyCode == Keys::R) restartPressed = false;
        if (e->KeyCode == Keys::A) leftPressed = false;
        if (e->KeyCode == Keys::D) rightPressed = false;
        if (e->KeyCode == Keys::Space) jumpPressed = false;
        if (e->KeyCode == Keys::J) attackPressed = false;
        if (e->KeyCode == Keys::E) chargePressed = false;
        if (e->KeyCode == Keys::Q) spinPressed = false;
        if (e->KeyCode == Keys::ShiftKey) dodgePressed = false;
    }

    void GameForm::OnFormClosing(FormClosingEventArgs^ e)
    {
        Form::OnFormClosing(e);
        if(!e->Cancel && hasSession && battle && battle->GetPlayer() && battle->GetPlayer()->IsAlive())SaveSession(false);
    }

    void GameForm::OnDeactivate(EventArgs^ e)
    {
        leftPressed = false;
        rightPressed = false;
        jumpPressed = false;
        attackPressed = chargePressed = spinPressed = dodgePressed = false;
        inventoryPressed = healPressed = false;
        fullscreenPressed = false;
        nextPressed = restartPressed = false;
        escapePressed=menuEnterPressed=false;
        if(menuPage<0 && hasSession && storyScene==0)OpenMenu(2);
        Form::OnDeactivate(e);
    }

    void GameForm::SetFullscreen(bool enabled)
    {
        if (fullscreen == enabled) return;
        if (enabled)
        {
            windowBounds = Bounds;
            System::Drawing::Rectangle screenBounds = Screen::FromControl(this)->Bounds;
            FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
            Bounds = screenBounds;
        }
        else
        {
            FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            Bounds = windowBounds;
        }
        fullscreen = enabled;
        Invalidate();
    }

    void GameForm::OnPaint(PaintEventArgs^ e)
    {
        Form::OnPaint(e);
        if (movement == nullptr || camera == nullptr || animation == nullptr || settings==nullptr || battle==nullptr) return;
        ++frameCount; if(fpsClock!=nullptr && fpsClock->Elapsed.TotalSeconds>=1.0){measuredFps=static_cast<int>(frameCount/fpsClock->Elapsed.TotalSeconds+0.5);frameCount=0;fpsClock->Restart();}
        Graphics^ graphics = e->Graphics;
        const int viewWidth = 1000, viewHeight = 600;
        float scaleX = ClientSize.Width / 1000.0f;
        float scaleY = ClientSize.Height / 600.0f;
        float scale = scaleX < scaleY ? scaleX : scaleY;
        if (scale <= 0) return;
        graphics->Clear(Color::Black);
        System::Drawing::Drawing2D::GraphicsState^ scene = graphics->Save();
        try
        {
        graphics->TranslateTransform((ClientSize.Width - viewWidth * scale)/2,
            (ClientSize.Height - viewHeight * scale)/2);
        graphics->ScaleTransform(scale, scale);
        graphics->SetClip(Rectangle(0, 0, viewWidth, viewHeight));
        float ground = movement->GetGroundY();
        locationRenderer->DrawLevel(battle ? battle->GetLevelNumber() : 1, graphics, viewWidth, viewHeight,
            camera->GetX(), camera->GetWorldWidth(), ground);
        if(menuPage==0 || !hasSession){GameMenu::Draw(graphics,menuPage<0?0:menuPage,menuSelection,hasSession,settings);DrawFps(graphics);return;}
        float shake=0;
        if(settings->UsesShake()&&actionRow==8&&actionTime>0)shake=actionTime/actionDuration*3.0f*static_cast<float>(System::Math::Sin(visualTime*85));
        if(settings->UsesShake()&&battle->IsSpinning()&&battle->IsAttacking())shake=(1-battle->GetAttackProgress())*2.0f*static_cast<float>(System::Math::Sin(visualTime*75));
        graphics->TranslateTransform(shake,0);
        DrawWorldObjects(graphics);
        bool effects=settings->ShowsEffects();
        if(effects)CombatEffects::DrawAmbient(graphics,visualTime,battle->GetLevelNumber());
        float px = camera->ToScreenX(movement->GetX()+movement->GetWidth()/2);
        float py = movement->GetY()+movement->GetHeight();
        int row=0,frame=static_cast<int>(visualTime*6)%8;
        bool facing=animation->IsFacingRight();
        if(!battle->GetPlayer() || !battle->GetPlayer()->IsAlive()){row=9;frame=static_cast<int>(deathVisual/0.8f*8);}
        else if(battle->IsDodging()){row=7;frame=static_cast<int>(battle->GetDodgeProgress()*8);facing=battle->IsDodgeRight();}
        else if(battle->IsAttacking()){row=battle->IsSpinning()?6:2+battle->GetCombo();frame=static_cast<int>(battle->GetAttackProgress()*8);facing=battle->IsAttackRight();}
        else if(actionTime>0){row=actionRow;frame=static_cast<int>((1-actionTime/actionDuration)*8);}
        else if(!movement->IsGrounded()){row=2;frame=static_cast<int>(jumpVisual*9);}
        else if(animation->GetState()==ANIM_RUN){row=1;frame=static_cast<int>(visualTime*14)%8;}
        if(!SpriteTexture::DrawFrame(graphics,0,px,py,78.0f,facing,row,frame))
            WarriorSprite::Draw(graphics,px,py,animation->GetFrame(),animation->GetState(),facing);
        if(row==10){float hx=px+(facing?14.0f:-14.0f),hy=py-48.0f;graphics->FillRectangle(Brushes::Wheat,hx-2,hy-5,4.0f,5.0f);graphics->FillEllipse(Brushes::Crimson,hx-5,hy,10.0f,10.0f);}
        if(effects&&(row==10||row==11||row==12))CombatEffects::DrawAura(graphics,px,py-36,1-actionTime/actionDuration,row);
        if(effects&&(row==1||row==7))CombatEffects::DrawDust(graphics,px,py,visualTime,facing);
        const Warrior* player = battle ? battle->GetPlayer() : nullptr;
        for (int i = 0; battle && i < battle->GetEnemyCount(); ++i)
        {
            const Enemy* enemy = battle->GetEnemy(i);
            if (!enemy) continue;
            float ex = camera->ToScreenX(battle->GetEnemyX(i));
            if (battle->HasProjectile(i))
            {
                float bx = camera->ToScreenX(battle->GetProjectileX(i)), by = battle->GetProjectileY(i);
                if(effects)CombatEffects::DrawProjectile(graphics,bx,by,visualTime);
                else {graphics->FillEllipse(Brushes::Indigo,bx-11,by-11,22.0f,22.0f);graphics->FillEllipse(Brushes::Orchid,bx-6,by-6,12.0f,12.0f);}
            }
            if (ex < -100 || ex > viewWidth + 100) continue;
            const int maxHp = battle->GetEnemyMaxHealth(i);
            const int kind = (battle->GetLevelNumber() - 1) * 4 + i%4;
            if (enemy->IsAlive() || battle->GetEnemyDeathTime(i)>0)
            {
                float windup=battle->GetEnemyWindup(i),strike=battle->GetEnemyStrikeTime(i);
                bool enemyRight=movement->GetX()>battle->GetEnemyX(i);
                int erow=0,eframe=static_cast<int>(visualTime*6+i)%8;
                if(!enemy->IsAlive()){erow=9;eframe=static_cast<int>((1-battle->GetEnemyDeathTime(i)/0.65f)*8);}
                else if(windup>0){erow=2;float total=battle->GetLevelNumber()==4?(battle->GetBossPhase()==2?0.48f:0.85f):((enemy->GetDamageType()==DAMAGE_MAGIC||enemy->GetDamageType()==DAMAGE_ENERGY)?0.55f:0.32f);eframe=static_cast<int>((1-windup/total)*8);}
                else if(strike>0){erow=battle->GetLevelNumber()==4?2+battle->GetBossAttack():3;eframe=static_cast<int>((1-strike/0.32f)*8);}
                else if(battle->GetHitTime(i)>0){erow=8;eframe=static_cast<int>((1-battle->GetHitTime(i)/0.22f)*8);}
                else if(battle->IsEnemyMoving(i)){erow=1;eframe=static_cast<int>(visualTime*12+i)%8;}
                EnemySprite::Draw(graphics,ex,ground,kind,enemyRight,eframe,enemy->GetHealth(),maxHp,erow);
                if(windup>0){graphics->FillEllipse(Brushes::OrangeRed,ex+15,ground-(kind==12?155.0f:100.0f),10.0f,10.0f);if(effects)CombatEffects::DrawAura(graphics,ex+20,ground-38,0.5f,11);}
            }
            if(effects)CombatEffects::DrawHit(graphics, ex + 20, ground - 35, battle->GetHitTime(i));
        }
        if (effects && battle && battle->IsAttacking())
        {
            float cx = camera->ToScreenX(movement->GetX() + movement->GetWidth()/2);
            CombatEffects::DrawSwing(graphics, cx, movement->GetY() + movement->GetHeight(),
                battle->IsAttackRight(), battle->GetAttackProgress(),battle->IsSpinning()?4:battle->GetCombo());
            if (battle->IsSpinning()) CombatEffects::DrawSwing(graphics, cx, py, !battle->IsAttackRight(), battle->GetAttackProgress(),battle->IsSpinning()?4:battle->GetCombo());
        }
        graphics->TranslateTransform(-shake,0);
        GameHud::Draw(graphics, player != nullptr, player ? player->GetHealth() : 0,
            player ? player->GetMaxHealth() : 0, player ? player->GetStamina() : 0,
            player ? player->GetMaxStamina() : 0, player ? player->GetExceed() : 0, battle ? battle->GetAliveCount() : 0,
            battle ? battle->GetEnemyCount() : 0, viewWidth, viewHeight,
            battle ? battle->GetLevelNumber() : 1);
        if (battle->IsPoisoned()) graphics->DrawString("POISONED", SystemFonts::DefaultFont, Brushes::LightGreen, 30.0f, 177.0f);
        if (battle->GetBossPhase()>0)
        {
            float bx = camera->ToScreenX(battle->GetEnemyX(0))+20+shake;
            int attack = battle->GetBossAttack();
            if(effects&&battle->GetBossPhase()==2)CombatEffects::DrawAura(graphics,bx,ground-70,static_cast<float>(System::Math::Sin(visualTime*4)*0.25+0.5),8);
            if(effects&&battle->GetBossEffectTime()>0)CombatEffects::DrawPulse(graphics,bx,ground,1-battle->GetBossEffectTime()/0.3f,battle->GetBossRadius(),attack);
            if (battle->GetEnemyWindup(0)>0 || battle->GetBossEffectTime()>0)
            {
                float radius = attack==2 ? battle->GetBossRadius() : (battle->GetBossPhase()==2 ? 110.0f : 85.0f);
                SolidBrush^ warning=gcnew SolidBrush(Color::FromArgb(65,attack==2?Color::MediumPurple:Color::Crimson));
                try { graphics->FillEllipse(warning,bx-radius,ground-100,2*radius,100.0f); }
                finally { delete warning; }
                graphics->DrawString(attack==1?"ROYAL STRIKE":(attack==2?"WAVE OF MADNESS":"SUMMON SHADOWS"),SystemFonts::DefaultFont,Brushes::OrangeRed,bx-55,ground-165);
            }
            for(int i=0;i<2;++i)
            {
                int hp=battle->GetShadowHealth(i);
                if(hp>0)
                {
                    float sx=camera->ToScreenX(battle->GetShadowX(i))+shake;
                    EnemySprite::Draw(graphics,sx,ground,1,movement->GetX()>battle->GetShadowX(i),static_cast<int>(visualTime*8)%8,hp,battle->GetBossPhase()==2?30:20,1);
                    graphics->DrawString("SHADOW",SystemFonts::DefaultFont,Brushes::MediumPurple,sx-8,ground-100);
                }
            }
            GameHud::DrawBoss(graphics,battle->GetEnemy(0)->GetHealth(),battle->GetEnemyMaxHealth(0),battle->GetBossPhase());
        }
        if(interactionNotice>0)graphics->DrawString("ITEM COLLECTED / CHECKPOINT USED",SystemFonts::DefaultFont,Brushes::Gold,370.0f,190.0f);
        if (inventoryOpen) DrawInventory(graphics);
        if(menuPage>=0)GameMenu::Draw(graphics,menuPage,menuSelection,hasSession,settings);
        if(storyScene>0)DrawStory(graphics);
        DrawFps(graphics);
        }
        finally { graphics->Restore(scene); }
    }
    void GameForm::ApplySettings()
    {
        if(fullscreen)SetFullscreen(false);
        System::Drawing::Rectangle area=Screen::FromControl(this)->WorkingArea;
        int w=settings->GetWidth(),h=settings->GetHeight();
        float scale=1.0f;
        if(w>area.Width-32)scale=(area.Width-32.0f)/w;
        if(h*scale>area.Height-64)scale=(area.Height-64.0f)/h;
        if(scale<=0)scale=1;
        ClientSize=System::Drawing::Size(static_cast<int>(w*scale),static_cast<int>(h*scale));
        Location=Point(area.X+(area.Width-Width)/2,area.Y+(area.Height-Height)/2);
        if(settings->GetMode())SetFullscreen(true);
        Invalidate();
    }
    void GameForm::OpenMenu(int page)
    {
        menuPage=page;menuSelection=0;leftPressed=rightPressed=jumpPressed=false;
        attackPressed=chargePressed=spinPressed=dodgePressed=false;
        simulationTime=0;clock->Restart();Invalidate();
    }
    void GameForm::StartNewGame()
    {
        battle->SetDifficulty(settings->GetDifficulty());
        hasSession=battle->Load("data/mystheaven.txt");
        if(!hasSession){MessageBox::Show("Cannot load game data");OpenMenu(0);return;}
        endingShown=false;ResetPosition();OpenMenu(-1);SaveSession(false);ShowStory(1);
    }
    void GameForm::MenuAction(int direction)
    {
        if(menuPage==1){if(menuSelection<7){settings->Cycle(menuSelection,direction);Invalidate();}else{ApplySettings();if(!settings->Save("data/settings.txt"))MessageBox::Show("Cannot save settings");OpenMenu(returnPage);}return;}
        if(menuPage==3){OpenMenu(returnPage);return;}
        if(menuPage==0){
            if(menuSelection==0){if(!hasSession||MessageBox::Show("Start a new game and replace the saved progress?","MystHeaven",MessageBoxButtons::YesNo)==System::Windows::Forms::DialogResult::Yes)StartNewGame();}
            else if(menuSelection==1 && hasSession){OpenMenu(-1);if(battle->IsFinished())ShowStory(5);}
            else if(menuSelection==2||menuSelection==3){returnPage=0;OpenMenu(menuSelection==2?1:3);}
            else if(menuSelection==4)Close();
        }else if(menuPage==2){
            if(menuSelection==0)OpenMenu(-1);
            else if(menuSelection==1||menuSelection==2){returnPage=2;OpenMenu(menuSelection==1?1:3);}
            else if(menuSelection==3){SaveSession(false);OpenMenu(0);}
            else if(menuSelection==4){SaveSession(false);Close();}
            else if(menuSelection==5)SaveSession(true);
        }
    }
    void GameForm::DrawFps(Graphics^ graphics)
    {
        if(settings->ShowsFps())graphics->DrawString(String::Format("{0} FPS",measuredFps),SystemFonts::DefaultFont,Brushes::LightGreen,900.0f,90.0f);
    }
    void GameForm::DrawInventory(Graphics^ graphics)
    {
        const Inventory& inventory = battle->GetInventory();
        array<String^>^ rows = gcnew array<String^>(inventory.GetCount());
        char text[LINE_SIZE];
        for (int i=0; i<rows->Length; ++i)
        {
            inventory.Describe(i,text,LINE_SIZE);
            rows[i] = gcnew String(text);
        }
        GameHud::DrawInventory(graphics, rows, inventorySelection);
    }
    void GameForm::DrawWorldObjects(Graphics^ g)
    {
        int level=battle->GetLevelNumber();float feet=movement->GetY()+movement->GetHeight();float center=movement->GetX()+20;
        for(int i=0;i<WorldMap::GapCount(level);++i){float x=camera->ToScreenX(WorldMap::GapX(level,i));g->FillRectangle(Brushes::Black,x,500.0f,WorldMap::GapWidth(),100.0f);g->DrawLine(Pens::DarkRed,x,500.0f,x,600.0f);}
        for(int i=0;i<WorldMap::PlatformCount(level);++i){float x=camera->ToScreenX(WorldMap::PlatformX(level,i)),y=WorldMap::PlatformY(i);g->FillRectangle(Brushes::DarkSlateGray,x,y,WorldMap::PlatformWidth(),14.0f);g->DrawLine(Pens::DarkGoldenrod,x,y,x+WorldMap::PlatformWidth(),y);}
        for(int i=0;i<2;++i){float wx=WorldMap::CheckpointX(level,i),x=camera->ToScreenX(wx);bool active=battle->HasCheckpoint()&&battle->GetCheckpointX()==wx;g->FillRectangle(Brushes::DimGray,x-16,482.0f,32.0f,18.0f);g->FillEllipse(active?Brushes::LightGreen:Brushes::OrangeRed,x-10,450.0f,20.0f,32.0f);g->DrawString(active?"CHECKPOINT ACTIVE":"CHECKPOINT",SystemFonts::DefaultFont,Brushes::Wheat,x-40,435.0f);if(System::Math::Abs(center-wx)<75&&feet>410)g->DrawString("F - Rest",SystemFonts::DefaultFont,Brushes::Wheat,x-30,415.0f);}
        for(int i=0;i<battle->GetLootCount();++i){int kind=battle->GetLootKind(i);if(kind<0)continue;float wx=battle->GetLootX(i),x=camera->ToScreenX(wx);if(x<-50||x>1050)continue;g->FillEllipse(Brushes::DarkGoldenrod,x-14,477.0f,28.0f,20.0f);if(kind==2){g->FillRectangle(Brushes::SaddleBrown,x-20,474.0f,40.0f,26.0f);g->DrawRectangle(Pens::Gold,x-20,474.0f,40.0f,26.0f);g->FillRectangle(Brushes::Gold,x-3,484.0f,6.0f,8.0f);}else if(kind==1){g->FillEllipse(Brushes::Crimson,x-8,477.0f,16.0f,20.0f);g->FillRectangle(Brushes::Wheat,x-3,471.0f,6.0f,8.0f);}else{g->FillRectangle(Brushes::Wheat,x-5,478.0f,10.0f,17.0f);}if(System::Math::Abs(center-wx)<65&&feet>410)g->DrawString(kind==2?"F - Open chest":"F - Pick up",SystemFonts::DefaultFont,Brushes::Wheat,x-35,450.0f);}
        {float nx=Story::NoteX(level),x=camera->ToScreenX(nx);g->FillRectangle(Brushes::Wheat,x-9,480.0f,18.0f,13.0f);g->DrawLine(Pens::SaddleBrown,x-6,484.0f,x+6,484.0f);g->DrawString("LORE",SystemFonts::DefaultFont,Brushes::Wheat,x-15,460.0f);if(System::Math::Abs(center-nx)<75&&feet>410)g->DrawString("F - Read",SystemFonts::DefaultFont,Brushes::Wheat,x-22,440.0f);}
        if(level!=4){float x=camera->ToScreenX(WorldMap::Width(level)-100);g->FillRectangle(Brushes::DarkSlateGray,x-20,390.0f,40.0f,110.0f);g->DrawString(battle->GetAliveCount()==0?"ENTER - NEXT":"EXIT LOCKED",SystemFonts::DefaultFont,Brushes::Wheat,x-100,365.0f);}
    }

}

namespace MystHeaven {
    bool GameForm::SaveSession(bool notify)
    {
        bool ok=hasSession && battle && movement && battle->SaveProgress("data/savegame.txt",movement->GetX());
        if(notify)MessageBox::Show(ok?"Progress saved.":"Cannot save progress. You must be alive.","MystHeaven");
        return ok;
    }
    bool GameForm::RestoreSession()
    {
        Battle* restored=new Battle();float x=100;
        if(!restored->LoadProgress("data/savegame.txt",x)){delete restored;return false;}
        delete battle;battle=restored;hasSession=true;endingShown=battle->IsFinished();
        ResetPosition();*movement=PlayerMovement(x,500,40,60);movement->SetLevel(battle->GetLevelNumber());camera->Follow(movement->GetX(),movement->GetWidth());
        return true;
    }
    void GameForm::ShowStory(int scene)
    {
        storyScene=scene;leftPressed=rightPressed=jumpPressed=false;simulationTime=0;clock->Restart();Invalidate();
    }
    void GameForm::DismissStory()
    {
        bool ending=storyScene==5;storyScene=0;simulationTime=0;clock->Restart();
        if(ending){endingShown=true;OpenMenu(0);}else Invalidate();
    }
    void GameForm::StartVisualAction(int row,float duration){actionRow=row;actionTime=actionDuration=duration;}
    void GameForm::DrawStory(Graphics^ g)
    {
        SolidBrush^ veil=gcnew SolidBrush(Color::FromArgb(235,12,10,16));
        System::Drawing::Font^ title=gcnew System::Drawing::Font("Georgia",30.0f,FontStyle::Bold);
        System::Drawing::Font^ body=gcnew System::Drawing::Font("Georgia",16.0f,FontStyle::Regular);
        StringFormat^ fmt=gcnew StringFormat();fmt->Alignment=StringAlignment::Center;fmt->LineAlignment=StringAlignment::Center;
        try {
            g->FillRectangle(veil,0,0,1000,600);
            g->DrawRectangle(Pens::DarkGoldenrod,75,50,850,500);
            g->DrawString(gcnew String(Story::Title(storyScene)),title,Brushes::Wheat,RectangleF(90,65,820,75),fmt);
            g->DrawLine(Pens::DarkGoldenrod,200,150,800,150);
            g->DrawString(gcnew String(Story::Text(storyScene)),body,Brushes::Wheat,RectangleF(135,165,730,320),fmt);
            g->DrawString(storyScene==5?"ENTER / CLICK - Main menu":"ENTER / CLICK - Continue",SystemFonts::DefaultFont,Brushes::Goldenrod,RectangleF(100,505,800,30),fmt);
        } finally {delete fmt;delete body;delete title;delete veil;}
    }
}
