#include "world.h"
#include "raymath.h"
#include <iostream>

World::World() {
  GenerateDefaultWalls();
  GenerateRandomWalls(10);
}

void World::Draw() {
  DrawPlane({0, 0, 0}, {50, 50}, LIGHTGRAY);
  DrawGrid(50, 1.0f);
  for (const auto& wall : walls) {
    DrawCube(wall.position, wall.size.x, wall.size.y, wall.size.z, wall.color);
    DrawCubeWires(wall.position, wall.size.x, wall.size.y, wall.size.z, BLACK);
  }
  DrawCube({-5, 1, -5}, 2, 2, 2, BLUE);
  DrawCube({8, 1, 3}, 1, 3, 1, GREEN);
  DrawCube({-3, 0.5f, 6}, 3, 1, 2, PURPLE);
}

void World::GenerateDefaultWalls() {
  walls.push_back({{10, 2, 0}, {1, 4, 20}, GRAY});
  walls.push_back({{-10, 2, 0}, {1, 4, 20}, GRAY});
  walls.push_back({{0, 2, 10}, {20, 4, 1}, GRAY});
  walls.push_back({{0, 2, -10}, {20, 4, 1}, GRAY});
}

void World::GenerateRandomWalls(int count) {
  for (int i = 0; i < count; i++) {
    Wall wall;
    wall.position = {
      (float)GetRandomValue(-8, 8),
      1.0f,
      (float)GetRandomValue(-8, 8)
    };
    wall.size = {
      (float)GetRandomValue(1, 3),
      (float)GetRandomValue(1, 4),
      (float)GetRandomValue(1, 3)
    };
    wall.color = (Color){
      GetRandomValue(100, 200),
      GetRandomValue(100, 200),
      GetRandomValue(100, 200),
      255
    };

    walls.push_back(wall);
  }
}
bool World::CheckCollision(Vector3 position, float radius) const {
  for (const auto& wall : walls) {
    Vector3 wallMin = {
      wall.position.x - wall.size.x/2,
      wall.position.y - wall.size.y/2,
      wall.position.z - wall.size.z/2
    };
    Vector3 wallMax = {
      wall.position.x + wall.size.x/2,
      wall.position.y + wall.size.y/2,
      wall.position.z + wall.size.z/2
    };
    float closestX = fmax(wallMin.x, fmin(position.x, wallMax.x));
    float closestY = fmax(wallMin.y, fmin(position.y, wallMax.y));
    float closestZ = fmax(wallMin.z, fmin(position.z, wallMax.z));
    float distance = sqrt(
      (closestX - position.x) * (closestX - position.x) +
      (closestY - position.y) * (closestY - position.y) +
      (closestZ - position.z) * (closestZ - position.z)
    );
    if (distance < radius) {
      return true;
    }
  }
  return false;
}
