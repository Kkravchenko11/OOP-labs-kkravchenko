#include "PlayerAnimation.h"
#include <cstddef>

using namespace std;

PlayerAnimation::PlayerAnimation() : state(ANIM_IDLE), frame(0), elapsed(0.0f), facingRight(true)
{
}

void PlayerAnimation::Update(float deltaTime, bool moving, bool grounded, int direction)
{
    if (direction != 0)
        facingRight = direction > 0;
    AnimationState next = !grounded ? ANIM_JUMP : (moving ? ANIM_RUN : ANIM_IDLE);
    if (next != state)
    {
        state = next;
        frame = 0;
        elapsed = 0.0f;
    }
    if (deltaTime <= 0.0f || state == ANIM_JUMP)
        return;
    if (deltaTime > 0.05f)
        deltaTime = 0.05f;
    const float interval = state == ANIM_RUN ? 0.10f : 0.45f;
    const int frameCount = state == ANIM_RUN ? 4 : 2;
    elapsed += deltaTime;
    while (elapsed >= interval)
    {
        elapsed -= interval;
        ++frame;
        if (frame >= frameCount)
            frame = 0;
    }
}

AnimationState PlayerAnimation::GetState() const
{
    return state;
}
int PlayerAnimation::GetFrame() const
{
    return frame;
}
bool PlayerAnimation::IsFacingRight() const
{
    return facingRight;
}
