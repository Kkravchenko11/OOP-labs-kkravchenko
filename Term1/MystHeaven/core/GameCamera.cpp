#include "GameCamera.h"
#include <cstddef>

using namespace std;

GameCamera::GameCamera(float worldWidth, float viewWidth)
    : x(0.0f), worldWidth(worldWidth), viewWidth(viewWidth)
{
}

void GameCamera::Follow(float playerX, float playerWidth)
{
    x = playerX + playerWidth / 2.0f - viewWidth / 2.0f;
    const float limit = worldWidth > viewWidth ? worldWidth - viewWidth : 0.0f;
    if (x < 0.0f)
        x = 0.0f;
    if (x > limit)
        x = limit;
}

float GameCamera::GetX() const
{
    return x;
}
float GameCamera::GetWorldWidth() const
{
    return worldWidth;
}
float GameCamera::ToScreenX(float worldX) const
{
    return worldX - x;
}
