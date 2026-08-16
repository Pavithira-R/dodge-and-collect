#include "Enemy.h"
#include "raymath.h"
#include <cstdlib>
#include <cmath>

static float RandomFloat(float min, float max)
{
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
}

void Enemy::SpawnAwayFrom(Vector2 avoidPosition, float minDistance, int screenWidth, int screenHeight, float speedMin, float speedMax)
{
    entity.radius = 12.0f;

    do {
        entity.position = { RandomFloat(0, (float)screenWidth), RandomFloat(0, (float)screenHeight) };
    } while (Vector2Distance(entity.position, avoidPosition) < minDistance);

    float angle = RandomFloat(0, 2 * PI);
    float speed = RandomFloat(speedMin, speedMax);
    entity.velocity = { cosf(angle) * speed, sinf(angle) * speed };
}

void Enemy::Update(float dt, int screenWidth, int screenHeight)
{
    entity.position.x += entity.velocity.x * dt;
    entity.position.y += entity.velocity.y * dt;

    if (entity.position.x < entity.radius || entity.position.x > screenWidth - entity.radius) entity.velocity.x *= -1;
    if (entity.position.y < entity.radius || entity.position.y > screenHeight - entity.radius) entity.velocity.y *= -1;
}

void Enemy::Draw(Texture2D texture)
{
    float diameter = entity.radius * 2.0f;
    Rectangle source = { 0, 0, (float)texture.width, (float)texture.height };
    Rectangle dest = { entity.position.x, entity.position.y, diameter, diameter };
    Vector2 origin = { diameter / 2.0f, diameter / 2.0f };
    DrawTexturePro(texture, source, dest, origin, 0.0f, WHITE);
}
