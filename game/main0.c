//note: CONSISTS SWEARING
//LIBS
#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

//width and height
#define WIDTH 800
#define HEIGHT 600

//main loop
int main() {
    //logic
    srand(time(0));
    InitWindow(WIDTH, HEIGHT, "Click Game");
    SetTargetFPS(60);

    InitAudioDevice();

    Sound background = LoadSound("back.mp3");
    Sound amazing = LoadSound("azing.mp3");
    Sound dumbass = LoadSound("dumbass.mp3");
    Sound hellno = LoadSound("hellno.mp3");
    Sound swear = LoadSound("swear.mp3");
    Sound wtf = LoadSound("wtf.mp3");
    SetSoundVolume(background, 0.3f);
    PlaySound(background);

    Texture2D player = LoadTexture("shooter.png");
    Texture2D enemy = LoadTexture("enemy.png");
    Texture2D background_wallpaper = LoadTexture("background.png");

    Vector2 player_pos = {400, 250};
    Vector2 enemy_pos = {rand() % 750, rand() % 550};

    bool enemy_alive = true;
    int score = 0;
    int prev_score = 0;    
    float enemyTimer = 0.0f;  

    while (!WindowShouldClose()) {
        float delta = GetFrameTime(); 
        enemyTimer += delta;

        Vector2 mousePos = GetMousePosition();

        if (!IsSoundPlaying(background)) PlaySound(background);

        if (enemy_alive && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Rectangle enemyRect = {enemy_pos.x, enemy_pos.y, enemy.width * 0.09f, enemy.height * 0.09f};
            if (CheckCollisionPointRec(mousePos, enemyRect)) {
                enemy_alive = false;
                enemyTimer = 0.0f;
                score += 1; 
            }
        }

        if (!enemy_alive || enemyTimer >= 0.75f) {
            enemy_pos.x = rand() % 750;
            enemy_pos.y = rand() % 550;
            enemy_alive = true;
            enemyTimer = 0.0f;
        }

        if (score / 10 > prev_score / 10) {
            int rand_song = rand() % 5;
            if (rand_song == 0) {
                PlaySound(amazing);
            }
            else if (rand_song == 1) {
                PlaySound(dumbass);
            }
            else if (rand_song == 2) {
                PlaySound(hellno);
            }
            else if (rand_song == 3) {
                PlaySound(swear);
            }
            else { 
                PlaySound(wtf);
            }
        }
        prev_score = score; 

        BeginDrawing();
        DrawTexture(background_wallpaper, 0, 0, WHITE);
        DrawTextureEx(player, player_pos, 0.0f, 0.09f, WHITE);
        DrawText(TextFormat("Score: %d", score), 10, 20, 24, WHITE);
        if (enemy_alive)
            DrawTextureEx(enemy, enemy_pos, 0.0f, 0.09f, WHITE);
        EndDrawing();
    }

    UnloadSound(background);
    UnloadSound(amazing);
    UnloadSound(dumbass);
    UnloadSound(hellno);
    UnloadSound(swear);
    UnloadSound(wtf);
    UnloadTexture(player);
    UnloadTexture(enemy);
    UnloadTexture(background_wallpaper);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}