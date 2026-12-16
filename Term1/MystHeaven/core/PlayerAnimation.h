#ifndef MYSTHEAVEN_PLAYERANIMATION_H_INCLUDED
#define MYSTHEAVEN_PLAYERANIMATION_H_INCLUDED
#include <cstddef>

using namespace std;

enum AnimationState
{
    ANIM_IDLE,
    ANIM_RUN,
    ANIM_JUMP
};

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

#endif
