#pragma once
#include "raylib.h"
#include <vector>

const int maxLevel = 3;

extern Color levelBackgrounds[maxLevel];

std::vector<Rectangle> GetLevelObstacles(int level);
bool CircleRectCollision(Vector2 center, float radius, Rectangle rect);
