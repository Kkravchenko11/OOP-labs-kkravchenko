#pragma once

enum AnimationState { ANIM_IDLE, ANIM_RUN, ANIM_JUMP };

class PlayerAnimation
{
public:
    PlayerAnimation();
    void Update(float deltaTime, bool moving, bool grounded, int direction);
    AnimationState GetState() const;
    int GetFrame() const;
    bool IsFacingRight() const;
private:
    AnimationState state;
    int frame;
    float elapsed;
    bool facingRight;
};
