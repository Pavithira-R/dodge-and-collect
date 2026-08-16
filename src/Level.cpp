#include "Level.h"
#include <cmath>

Color levelBackgrounds[maxLevel] = {
    RAYWHITE,
    Color{ 220, 235, 255, 255 },
    Color{ 255, 235, 220, 255 }
};

std::vector<Rectangle> GetLevelObstacles(int level)
{
    std::vector<Rectangle> obstacles;
    if (level == 2)
    {
        obstacles.push_back({ 200, 0, 20, 300 });
        obstacles.push_back({ 500, 150, 20, 300 });
    }
    else if (level == 3)
    {
        obstacles.push_back({ 150, 100, 200, 20 });
        obstacles.push_back({ 450, 300, 200, 20 });
        obstacles.push_back({ 350, 150, 20, 200 });
    }
    return obstacles;
}

bool CircleRectCollision(Vector2 center, float radius, Rectangle rect)
{
    float closestX = fmaxf(rect.x, fminf(center.x, rect.x + rect.width));
    float closestY = fmaxf(rect.y, fminf(center.y, rect.y + rect.height));
    float dx = center.x - closestX;
    float dy = center.y - closestY;
    return (dx * dx + dy * dy) < (radius * radius);
}