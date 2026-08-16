#pragma once
#include "Entity.h"

class Enemy {
public:
    Entity entity;

    void SpawnAwayFrom(Vector2 avoidPosition, float minDistance, int screenWidth, int screenHeight, float speedMin, float speedMax);
    void Update(float dt, int screenWidth, int screenHeight);
    void Draw(Texture2D texture);
};
