#include "raylib.h"
#include "raymath.h"
#include "Entity.h"
#include "GameState.h"
#include "Level.h"
#include "Player.h"
#include "Enemy.h"
#include <vector>
#include <cstdlib>
#include <cmath>

using namespace std;

const int screenWidth = 800;
const int screenHeight = 450;
const int pointsPerLevel = 3;
const int startingLives = 2;

float RandomFloat(float min, float max)
{
    return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min)));
}

void SpawnCollectible(Entity& collectible)
{
    collectible.position = { RandomFloat(50, screenWidth - 50), RandomFloat(50, screenHeight - 50) };
    collectible.radius = 10.0f;
}

void SpawnEnemies(vector<Enemy>& enemies, int count, Vector2 avoidPos)
{
    enemies.clear();
    for (int i = 0; i < count; i++)
    {
        Enemy e;
        e.SpawnAwayFrom(avoidPos, 120.0f, screenWidth, screenHeight, 80.0f, 150.0f);
        enemies.push_back(e);
    }
}

void DrawTextBold(const char* text, int x, int y, int fontSize, Color color)
{
    DrawText(text, x + 1, y, fontSize, color);
    DrawText(text, x, y, fontSize, color);
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Dodge & Collect");
    InitAudioDevice();
    SetTargetFPS(60);

    // Virtual screen: we always draw the game at a fixed 800x450 resolution
    // into this texture, then scale the whole texture to fill the real window.
    RenderTexture2D target = LoadRenderTexture(screenWidth, screenHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    Texture2D playerTexture = LoadTexture("assets/player.png");
    Texture2D enemyTexture = LoadTexture("assets/enemy.png");
    Texture2D collectibleTexture = LoadTexture("assets/collectible.png");

    Sound collectSound = LoadSound("assets/collect.wav");
    Sound hitSound = LoadSound("assets/hit.wav");
    Sound levelCompleteSound = LoadSound("assets/level_complete.wav");
    Sound gameOverSound = LoadSound("assets/game_over.wav");
    Sound winSound = LoadSound("assets/win.wav");

    Music bgMusic = LoadMusicStream("assets/bg_music.wav");
    bgMusic.looping = true;
    SetMusicVolume(bgMusic, 0.4f);
    PlayMusicStream(bgMusic);

    Player player(screenWidth, screenHeight);

    int level = 1;
    vector<Enemy> enemies;
    SpawnEnemies(enemies, 3 + level, player.entity.position);

    Entity collectible;
    SpawnCollectible(collectible);

    vector<Rectangle> obstacles = GetLevelObstacles(level);

    int score = 0;
    int levelScore = 0;
    int lives = startingLives;
    bool won = false;
    GameState state = MENU;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        UpdateMusicStream(bgMusic);

        if (IsKeyPressed(KEY_TAB))
        {
            ToggleFullscreen();
        }

        if (state == MENU)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                player.Reset(screenWidth, screenHeight);
                score = 0;
                levelScore = 0;
                lives = startingLives;
                level = 1;
                obstacles = GetLevelObstacles(level);
                SpawnEnemies(enemies, 3 + level, player.entity.position);
                SpawnCollectible(collectible);
                state = PLAYING;
            }
        }
        else if (state == PLAYING)
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                state = PAUSED;
            }
            else
            {
                Vector2 oldPos = player.entity.position;
                player.Update(dt, screenWidth, screenHeight);

                bool blocked = false;
                for (auto& rect : obstacles)
                {
                    if (CircleRectCollision(player.entity.position, player.entity.radius, rect)) { blocked = true; break; }
                }
                if (blocked) player.entity.position = oldPos;

                for (auto& e : enemies)
                {
                    e.Update(dt, screenWidth, screenHeight);
                }

                if (!player.invincible)
                {
                    for (auto& e : enemies)
                    {
                        float dist = Vector2Distance(player.entity.position, e.entity.position);
                        if (dist < player.entity.radius + e.entity.radius)
                        {
                            PlaySound(hitSound);
                            lives--;
                            if (lives <= 0)
                            {
                                won = false;
                                PlaySound(gameOverSound);
                                state = RESULTS;
                            }
                            else
                            {
                                player.TakeHit();
                                player.entity.position = { screenWidth / 2.0f, screenHeight / 2.0f };
                            }
                            break;
                        }
                    }
                }

                if (state == PLAYING)
                {
                    float dist = Vector2Distance(player.entity.position, collectible.position);
                    if (dist < player.entity.radius + collectible.radius)
                    {
                        PlaySound(collectSound);
                        score++;
                        levelScore++;

                        if (levelScore >= pointsPerLevel)
                        {
                            if (level >= maxLevel)
                            {
                                won = true;
                                PlaySound(winSound);
                                state = RESULTS;
                            }
                            else
                            {
                                PlaySound(levelCompleteSound);
                                state = LEVEL_COMPLETE;
                            }
                        }
                        else
                        {
                            SpawnCollectible(collectible);
                        }
                    }
                }
            }
        }
        else if (state == PAUSED)
        {
            if (IsKeyPressed(KEY_ESCAPE)) state = PLAYING;
            if (IsKeyPressed(KEY_M)) state = MENU;
        }
        else if (state == LEVEL_COMPLETE)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                level++;
                levelScore = 0;
                obstacles = GetLevelObstacles(level);
                SpawnEnemies(enemies, 3 + level, player.entity.position);
                SpawnCollectible(collectible);
                state = PLAYING;
            }
        }
        else if (state == RESULTS)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                state = MENU;
            }
        }

        // --- Draw the entire game to the fixed-size virtual screen ---
        BeginTextureMode(target);

            if (state == MENU)
            {
                ClearBackground(RAYWHITE);
                DrawTextBold("DODGE & COLLECT", screenWidth / 2 - 180, screenHeight / 2 - 90, 38, DARKGRAY);
                DrawTextBold("Move with WASD / Arrow Keys", screenWidth / 2 - 150, screenHeight / 2 - 25, 20, GRAY);
                DrawTextBold("Collect 3 gold stars to advance each level!", screenWidth / 2 - 205, screenHeight / 2 + 5, 18, GRAY);
                DrawTextBold("You have 2 lives - dodge the red enemies!", screenWidth / 2 - 190, screenHeight / 2 + 30, 18, GRAY);
                DrawTextBold("Press ENTER to start", screenWidth / 2 - 120, screenHeight / 2 + 70, 22, MAROON);
                DrawTextBold("TAB - toggle fullscreen", screenWidth / 2 - 105, screenHeight / 2 + 100, 14, LIGHTGRAY);
            }
            else if (state == RESULTS)
            {
                ClearBackground(Color{ 30, 30, 40, 255 });
                if (won)
                {
                    DrawTextBold("YOU WIN!", screenWidth / 2 - 105, screenHeight / 2 - 100, 48, GOLD);
                }
                else
                {
                    DrawTextBold("GAME OVER", screenWidth / 2 - 130, screenHeight / 2 - 100, 48, RED);
                }
                DrawTextBold(TextFormat("Final Score: %i", score), screenWidth / 2 - 100, screenHeight / 2 - 25, 26, RAYWHITE);
                DrawTextBold(TextFormat("Level Reached: %i / %i", level, maxLevel), screenWidth / 2 - 115, screenHeight / 2 + 10, 24, RAYWHITE);
                DrawTextBold("Press ENTER to return to menu", screenWidth / 2 - 170, screenHeight / 2 + 55, 20, GRAY);
            }
            else
            {
                ClearBackground(levelBackgrounds[level - 1]);

                for (auto& rect : obstacles)
                {
                    DrawRectangleRec(rect, DARKGRAY);
                }

                {
                    float diameter = collectible.radius * 2.0f;
                    Rectangle source = { 0, 0, (float)collectibleTexture.width, (float)collectibleTexture.height };
                    Rectangle dest = { collectible.position.x, collectible.position.y, diameter, diameter };
                    Vector2 origin = { diameter / 2.0f, diameter / 2.0f };
                    DrawTexturePro(collectibleTexture, source, dest, origin, 0.0f, WHITE);
                }

                for (auto& e : enemies)
                {
                    e.Draw(enemyTexture);
                }

                player.Draw(playerTexture);

                DrawTextBold(TextFormat("Score: %i", score), 10, 10, 24, DARKGRAY);
                DrawTextBold(TextFormat("Level: %i / %i", level, maxLevel), 10, 38, 24, DARKGRAY);
                DrawTextBold(TextFormat("Level progress: %i / %i", levelScore, pointsPerLevel), 10, 66, 18, DARKGRAY);
                DrawTextBold(TextFormat("Lives: %i", lives), 10, 90, 24, MAROON);
                DrawTextBold("ESC = Pause | TAB = Fullscreen", screenWidth - 260, 10, 16, GRAY);

                if (state == PAUSED)
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, Color{ 0, 0, 0, 150 });
                    DrawTextBold("PAUSED", screenWidth / 2 - 80, screenHeight / 2 - 65, 36, RAYWHITE);
                    DrawTextBold("ESC to resume", screenWidth / 2 - 90, screenHeight / 2 + 5, 20, RAYWHITE);
                    DrawTextBold("M for main menu", screenWidth / 2 - 100, screenHeight / 2 + 32, 20, RAYWHITE);
                }
                else if (state == LEVEL_COMPLETE)
                {
                    DrawRectangle(0, 0, screenWidth, screenHeight, Color{ 0, 0, 0, 150 });
                    DrawTextBold(TextFormat("LEVEL %i COMPLETE!", level), screenWidth / 2 - 155, screenHeight / 2 - 65, 32, GOLD);
                    DrawTextBold(TextFormat("Score so far: %i", score), screenWidth / 2 - 100, screenHeight / 2 - 10, 22, RAYWHITE);
                    DrawTextBold("Press ENTER for next level", screenWidth / 2 - 160, screenHeight / 2 + 30, 20, RAYWHITE);
                }
            }

        EndTextureMode();

        // --- Scale the virtual screen to fill the real window, preserving aspect ratio ---
        float scale = fminf((float)GetScreenWidth() / screenWidth, (float)GetScreenHeight() / screenHeight);

        BeginDrawing();
            ClearBackground(BLACK);

            Rectangle sourceRec = { 0.0f, 0.0f, (float)target.texture.width, -(float)target.texture.height };
            Rectangle destRec = {
                (GetScreenWidth() - (screenWidth * scale)) * 0.5f,
                (GetScreenHeight() - (screenHeight * scale)) * 0.5f,
                screenWidth * scale,
                screenHeight * scale
            };
            DrawTexturePro(target.texture, sourceRec, destRec, (Vector2){ 0, 0 }, 0.0f, WHITE);

        EndDrawing();
    }

    UnloadRenderTexture(target);

    UnloadTexture(playerTexture);
    UnloadTexture(enemyTexture);
    UnloadTexture(collectibleTexture);

    UnloadSound(collectSound);
    UnloadSound(hitSound);
    UnloadSound(levelCompleteSound);
    UnloadSound(gameOverSound);
    UnloadSound(winSound);

    UnloadMusicStream(bgMusic);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}