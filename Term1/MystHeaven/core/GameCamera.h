#ifndef MYSTHEAVEN_GAMECAMERA_H_INCLUDED
#define MYSTHEAVEN_GAMECAMERA_H_INCLUDED
#include <cstddef>

using namespace std;

class GameCamera
{
  public:
    GameCamera(float worldWidth, float viewWidth);
    void Follow(float playerX, float playerWidth);
    float GetX() const;
    float GetWorldWidth() const;
    float ToScreenX(float worldX) const;

  private:
    float x;
    float worldWidth;
    float viewWidth;
};

#endif
