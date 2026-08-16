#include "Player.h"
#include <cmath>

const float invincibleDuration = 1.5f;

Player::Player(int screenWidth, int screenHeight)
{
    speed = 250.0f;
    invincible = false;
    invincibleTimer = 0.0f;
    Reset(screenWidth, screenHeight);
}

void Player::Reset(int screenWidth, int screenHeight)
{
    entity.position = { screenWidth / 2.0f, screenHeight / 2.0f };
    entity.velocity = { 0, 0 };
    entity.radius = 15.0f;
    invincible = false;
    invincibleTimer = 0.0f;
}

void Player::Update(float dt, int screenWidth, int screenHeight)
{
    Vector2 move = { 0, 0 };
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) move.y -= 1;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) move.y += 1;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) move.x -= 1;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) move.x += 1;

    float len = sqrtf(move.x * move.x + move.y * move.y);
    if (len > 0)
    {
        move.x /= len;
        move.y /= len;
    }

    entity.position.x += move.x * speed * dt;
    entity.position.y += move.y * speed * dt;

    if (entity.position.x < entity.radius) entity.position.x = entity.radius;
    if (entity.position.x > screenWidth - entity.radius) entity.position.x = screenWidth - entity.radius;
    if (entity.position.y < entity.radius) entity.position.y = entity.radius;
    if (entity.position.y > screenHeight - entity.radius) entity.position.y = screenHeight - entity.radius;

    if (invincible)
    {
        invincibleTimer -= dt;
        if (invincibleTimer <= 0.0f)
        {
            invincible = false;
            invincibleTimer = 0.0f;
        }
    }
}

void Player::TakeHit()
{
    invincible = true;
    invincibleTimer = invincibleDuration;
}

void Player::Draw(Texture2D texture)
{
    bool shouldDraw = true;
    if (invincible)
    {
        int blinkPhase = (int)(invincibleTimer * 10) % 2;
        shouldDraw = (blinkPhase == 0);
    }

    if (shouldDraw)
    {
        float diameter = entity.radius * 2.0f;
        Rectangle source = { 0, 0, (float)texture.width, (float)texture.height };
        Rectangle dest = { entity.position.x, entity.position.y, diameter, diameter };
        Vector2 origin = { diameter / 2.0f, diameter / 2.0f };
        DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
    }
}
