#include "raylib.h"
#include "player.h"
#include "weapon.h"
#include "enemy.h"
#include "world.h"
#include <vector>

int main() {
  const int screenWidth = 1280;
  const int screenHeight = 720;

  InitWindow(screenWidth, screenHeight, "FPS Game - Raylib");
  SetTargetFPS(60);

  Player player;
  Weapon weapon;
  World world;

  std::vector<Enemy> enemies;
  for (int i = 0; i < 5; i++) {
    enemies.push_back(Enemy({
      static_cast<float>(GetRandomValue(-10, 10)),
      0.0f,
      static_cast<float>(GetRandomValue(-10, 10))
    }));
  }
  int score = 0;
  int health = 100;
  bool gameOver = false;
  float gameTime = 0.0f;
  while (!WindowShouldClose()) {
    float deltaTime = GetFrameTime();
    gameTime += deltaTime;
    if (!gameOver) {
      player.Update(deltaTime);
      weapon.Update(deltaTime);
      if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        weapon.Shoot(player.camera);
        for (auto& enemy : enemies) {
          if (enemy.IsAlive() && weapon.CheckHit(enemy.position, player.camera)) {
            enemy.TakeDamage(25);
            score += 10;

            if (!enemy.IsAlive()) {
              score += 50;

            }
          }
        }
        if (IsKeyPressed(KEY_R)) {
          weapon.Reload();
        }
        for (auto& enemy : enemies) {
          if (enemy.IsAlive()) {
            enemy.Update(player.camera.position, deltaTime);
            if (enemy.CanAttack(player.camera.position)) {
              health -= 5;
              if (health <= 0) gameOver = true;
            }
          }
        }
      }
      BeginDrawing();
      ClearBackground((Color){30, 30, 40, 255});
      BeginMode3D(player.camera);
      world.Draw();
      for (const auto& enemy : enemies) {
        enemy.Draw();
      }
      weapon.Draw(player.camera);
      for (const auto& bullet : weapon.bullets) {
        if (bullet.active) {
          DrawSphere(bullet.position, 0.1f, YELLOW);
        }
      }
      EndMode3D();
      DrawCircle(screenWidth/2, screenHeight/2, 4, RED);
      DrawLine(screenWidth/2 - 10, screenHeight/2, screenWidth/2 + 10, screenHeight/2, RED);
      DrawLine(screenWidth/2, screenHeight/2 - 10, screenWidth/2, screenHeight/2 + 10, RED);
      DrawRectangle(20, 20, 200, 25, DARKGRAY);
      DrawRectangle(20, 20, health * 2, 25, RED);
      DrawText(TextFormat("HEALTH: %d", health), 25, 22, 20, WHITE);
      DrawRectangle(20, 55, 150, 25, DARKGRAY);
      DrawText(TextFormat("AMMO: %d/%d", weapon.ammo, weapon.maxAmmo), 25, 57, 20, YELLOW);
      DrawText(TextFormat("SCORE: %d", score), screenWidth - 200, 20, 30, YELLOW);
      DrawText(TextFormat("TIME: %.1f", gameTime), screenWidth - 200, 60, 20, WHITE);
      int enemiesAlive = 0;
      for (const auto& enemy : enemies) {
        if (enemy.IsAlive()) enemiesAlive++;
      }
      DrawText(TextFormat("Enemies alive: %d", enemiesAlive), 10, 90, 20, GREEN);
      DrawText("WASD: Move | MOUSE: Look | LMB: Shoot | R: Reload", 
               10, screenHeight - 50, 20, LIGHTGRAY);
      DrawText("SPACE: Jump | SHIFT: Sprint | ESC: Exit", 
               10, screenHeight - 25, 20, LIGHTGRAY);
      if (gameOver) {
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.7f));
        DrawText("GAME OVER", screenWidth/2 - MeasureText("GAME OVER", 60)/2, 
                 screenHeight/2 - 60, 60, RED);
        DrawText(TextFormat("Final Score: %d", score), 
                 screenWidth/2 - MeasureText(TextFormat("Final Score: %d", score), 30)/2, 
                 screenHeight/2 + 20, 30, YELLOW);
        DrawText("Press R to restart or ESC to exit", 
                 screenWidth/2 - MeasureText("Press R to restart or ESC to exit", 25)/2, 
                 screenHeight/2 + 80, 25, WHITE);

        if (IsKeyPressed(KEY_R)) {
          health = 100;
          score = 0;
          gameTime = 0;
          gameOver = false;
          player.Reset();
          for (auto& enemy : enemies) enemy.Reset();
        }
      }
      DrawFPS(10, screenHeight - 80);
      EndDrawing();
    }
    CloseWindow();
    return 0;
  }
