#include "PlayerMovement.h"
#include "WorldMap.h"
#include <cmath>

using namespace std;

namespace
{
const float MOVE_SPEED = 260.0f;
const float JUMP_SPEED = 520.0f;
const float GRAVITY = 1200.0f;
} // namespace

PlayerMovement::PlayerMovement(float startX, float groundY, float width, float height)
    : level(1), x(startX), y(groundY - height), width(width), height(height), groundY(groundY),
      supportY(groundY), verticalSpeed(0.0f), grounded(true)
{
}

void PlayerMovement::Update(float deltaTime, bool left, bool right, float worldWidth)
{
    if (!std::isfinite(deltaTime) || deltaTime <= 0.0f || !std::isfinite(worldWidth))
        return;
    if (deltaTime > 0.05f)
        deltaTime = 0.05f;
    if (airDashTime > 0)
    {
        float dt = deltaTime < airDashTime ? deltaTime : airDashTime;
        Dash((airDashRight ? 1 : -1) * 720.0f * dt, worldWidth);
        airDashTime -= dt;
        verticalSpeed = 0;
        return;
    }
    if (left)
        x -= MOVE_SPEED * deltaTime;
    if (right)
        x += MOVE_SPEED * deltaTime;

    float rightLimit = worldWidth - width;
    if (rightLimit < 0.0f)
        rightLimit = 0.0f;
    if (x < 0.0f)
        x = 0.0f;
    if (x > rightLimit)
        x = rightLimit;

    if (grounded)
    {
        float feet = y + height;
        bool supported = false;
        if (feet >= groundY - 0.1f && !WorldMap::IsGap(level, x + width / 2))
            supported = true;
        for (int i = 0; i < WorldMap::PlatformCount(level); ++i)
            if (feet >= WorldMap::PlatformY(i) - 0.1f && feet <= WorldMap::PlatformY(i) + 0.1f &&
                x + width > WorldMap::PlatformX(level, i) &&
                x < WorldMap::PlatformX(level, i) + WorldMap::PlatformWidth(level, i))
                supported = true;
        if (!supported)
            grounded = false;
    }
    if (!grounded)
    {
        float oldFeet = y + height;
        verticalSpeed += GRAVITY * deltaTime;
        y += verticalSpeed * deltaTime;
        float landing = 10000;
        if (verticalSpeed >= 0)
        {
            if (oldFeet <= groundY + 0.05f && y + height >= groundY &&
                !WorldMap::IsGap(level, x + width / 2))
                landing = groundY;
            for (int i = 0; i < WorldMap::PlatformCount(level); ++i)
            {
                float top = WorldMap::PlatformY(i), left = WorldMap::PlatformX(level, i);
                if (oldFeet <= top + 0.05f && y + height >= top && x + width > left &&
                    x < left + WorldMap::PlatformWidth(level, i) && top < landing)
                    landing = top;
            }
        }
        if (landing < 10000)
        {
            y = landing - height;
            supportY = landing;
            verticalSpeed = 0.0f;
            grounded = true;
            airJumpUsed = airDashUsed = false;
            airDashTime = 0;
        }
    }
}

void PlayerMovement::Jump()
{
    if (grounded)
    {
        verticalSpeed = -JUMP_SPEED;
        grounded = false;
    }
}

float PlayerMovement::GetX() const
{
    return x;
}
float PlayerMovement::GetY() const
{
    return y;
}
float PlayerMovement::GetWidth() const
{
    return width;
}
float PlayerMovement::GetHeight() const
{
    return height;
}
float PlayerMovement::GetGroundY() const
{
    return groundY;
}
bool PlayerMovement::IsGrounded() const
{
    return grounded;
}

void PlayerMovement::Dash(float distance, float worldWidth)
{
    if (!std::isfinite(distance) || !std::isfinite(worldWidth))
        return;
    x += distance;
    float limit = worldWidth - width;
    if (limit < 0)
        limit = 0;
    if (x < 0)
        x = 0;
    if (x > limit)
        x = limit;
}

void PlayerMovement::SetLevel(int value)
{
    level = value;
}
bool PlayerMovement::HasFallen() const
{
    return y > 650;
}

bool PlayerMovement::AirJump()
{
    if (grounded || airJumpUsed || IsAirDashing())
        return false;
    airJumpUsed = true;
    verticalSpeed = -520;
    return true;
}
bool PlayerMovement::StartAirDash(bool right)
{
    if (grounded || airDashUsed)
        return false;
    airDashUsed = true;
    airDashRight = right;
    airDashTime = 0.20f;
    verticalSpeed = 0;
    return true;
}
bool PlayerMovement::IsAirDashing() const
{
    return airDashTime > 0;
}
bool PlayerMovement::CanAirJump() const
{
    return grounded || !airJumpUsed;
}
bool PlayerMovement::CanAirDash() const
{
    return grounded || !airDashUsed;
}
float PlayerMovement::GetAirDashProgress() const
{
    return 1 - airDashTime / 0.20f;
}
