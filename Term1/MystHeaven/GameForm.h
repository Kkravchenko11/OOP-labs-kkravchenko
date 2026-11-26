#pragma once

#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include "PlayerMovement.h"
#include "GameCamera.h"
#include "PlayerAnimation.h"
#include "Battle.h"
#include "GameSettings.h"
#include "LocationRenderer.h"

namespace MystHeaven
{
    public ref class GameForm : public System::Windows::Forms::Form
    {
    public:
        GameForm();
        ~GameForm();
    protected:
        virtual void OnPaint(System::Windows::Forms::PaintEventArgs^ e) override;
        virtual void OnKeyDown(System::Windows::Forms::KeyEventArgs^ e) override;
        virtual void OnMouseWheel(System::Windows::Forms::MouseEventArgs^ e) override;
        virtual void OnMouseDown(System::Windows::Forms::MouseEventArgs^ e) override;
        virtual void OnKeyUp(System::Windows::Forms::KeyEventArgs^ e) override;
        virtual void OnFormClosing(System::Windows::Forms::FormClosingEventArgs^ e) override;
        virtual void OnDeactivate(System::EventArgs^ e) override;
        !GameForm();
    private:
        int storyScene;
        bool endingShown;
        void ShowStory(int scene);
        void DismissStory();
        void DrawStory(System::Drawing::Graphics^ g);
        bool SaveSession(bool notify);
        bool RestoreSession();
        GameSettings* settings;
        int menuPage, menuSelection, returnPage;
        bool hasSession, escapePressed, menuEnterPressed;
        double frameTime, fpsTime, simulationTime;
        int frameCount, measuredFps;
        System::Diagnostics::Stopwatch^ fpsClock;
        void ApplySettings();
        void OpenMenu(int page);
        void MenuAction(int direction);
        void StartNewGame();
        void DrawFps(System::Drawing::Graphics^ graphics);
        PlayerMovement* movement;
        Battle* battle;
        LocationRenderer^ locationRenderer;
        bool attackPressed;
        bool inventoryOpen, inventoryPressed, healPressed;
        int inventorySelection;
        int wheelRemainder;
        void ScrollInventory(int direction);
        void DrawInventory(System::Drawing::Graphics^ graphics);
        bool spinPressed, dodgePressed;
        float visualTime;
        float actionTime, actionDuration, deathVisual, jumpVisual, endingDelay;
        int actionRow;
        void StartVisualAction(int row,float duration);
        bool chargePressed;
        GameCamera* camera;
        PlayerAnimation* animation;
        System::Windows::Forms::Timer^ gameTimer;
        System::Diagnostics::Stopwatch^ clock;
        bool fullscreen;
        bool fullscreenPressed;
        System::Drawing::Rectangle windowBounds;
        void SetFullscreen(bool enabled);
        void ResetPosition();
        void DrawWorldObjects(System::Drawing::Graphics^ g);
        bool interactPressed;
        float interactionNotice;
        bool nextPressed;
        bool restartPressed;
        bool leftPressed;
        bool rightPressed;
        bool jumpPressed;
        void OnGameTick(System::Object^ sender, System::EventArgs^ e);
    };
}
