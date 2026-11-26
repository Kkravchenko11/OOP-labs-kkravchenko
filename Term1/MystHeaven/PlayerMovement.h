#pragma once

class PlayerMovement
{
public:
    PlayerMovement(float startX, float groundY, float width, float height);
    void Update(float deltaTime, bool left, bool right, float worldWidth);
    void SetLevel(int level);
    bool HasFallen() const;
    void Jump();
    void Dash(float distance, float worldWidth);
    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;
    float GetGroundY() const;
    bool IsGrounded() const;
private:
    int level;
    float x;
    float y;
    float width;
    float height;
    float groundY;
    float verticalSpeed;
    bool grounded;
};
