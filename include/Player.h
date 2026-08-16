#pragma once
#include "Entity.h"

class Player {
public:
    Entity entity;
    float speed;
    bool invincible;
    float invincibleTimer;

    Player(int screenWidth, int screenHeight);

    void Reset(int screenWidth, int screenHeight);
    void Update(float dt, int screenWidth, int screenHeight);
    void TakeHit();
    void Draw(Texture2D texture);
};
